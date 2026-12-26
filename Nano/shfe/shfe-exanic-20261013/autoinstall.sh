#!/bin/bash

if [[ -z "${1}" ]];then
    echo "Usage：${0} exanic0/exanic1" && exit 1
fi

CurrDir=$(pwd)
if [[ ! -d "${CurrDir}/fw" ]] || [[ ! -d "${CurrDir}/driver" ]] || [[ ! -d "${CurrDir}/license" ]] || [[ ! -d "${CurrDir}/utils" ]] || [[ ! -d "${CurrDir}/sample-code" ]];then
	echo "The current directory is empty. Please extract the installation package and redeploy it." && exit 1
fi

NanoDir="/root/nano_exanic_shfe"
if [[ -d "${NanoDir}" ]];then
	mv ${NanoDir} ${NanoDir}_$(date +'%Y%m%d_%H%M%S')
fi
mkdir ${NanoDir}

# install exanic dev driver
if [[ ! -f /usr/local/bin/exanic-config ]] && [[ ! -f /usr/bin/exanic-config ]];then
    cd ${CurrDir}/driver
    tar -xvf exanic-software.tar
    cd exanic-software
    make && make install && modprobe exanic
    if [[ ${?} -ne 0 ]];then
        echo "Failed to install exanic driver. please check the above error info." && exit 1
    fi
fi

# check target dev platform
if [[ -f /usr/local/bin/exanic-config ]];then
    EXANIC_DIR=/usr/local/bin
elif [[ -f /usr/bin/exanic-config ]];then
    EXANIC_DIR=/usr/bin
else
    echo "cannot find exanic firmware update utils." && exit 1
fi
export PATH=${PATH}:${EXANIC_DIR}

# update fpga firmware
cd ${CurrDir}/fw
PLATFORM=$($EXANIC_DIR/exanic-config ${1} | grep type | awk '{print $4}')
if [[ "$PLATFORM" == "X10" ]];then
    ${EXANIC_DIR}/exanic-fwupdate -d ${1} *x10*.fw.gz -r
elif [[ "$PLATFORM" == "X25" ]];then
    ${EXANIC_DIR}/exanic-fwupdate -d ${1} *x25*.fw.gz -r
else
	echo "shfe cannot support ${PLATFORM}." && exit 1
fi
${EXANIC_DIR}/exanic-fwupdate -d ${1} -r

cd ${CurrDir}
mv license sample-code utils Readme.txt ${NanoDir}

# generate SHM key
for key in {a..f}
do
    touch /etc/key_"$key"
done

if [[ $? -ne 0 ]];then
    echo "Failed to install shm key" && exit 1
fi

#license
cd ${NanoDir}/license
cat <<EOF > license.sh
#!/bin/bash
${NanoDir}/license/exanic-fpga-controller -d ${1} -k ${NanoDir}/license/exanic-fpga-controller.key
EOF
chmod +x exanic-fpga-controller license.sh

cd ${NanoDir}/utils
cat <<EOF > initnic.sh
#!/bin/bash
${EXANIC_DIR}/exanic-config ${1}:0 up
${EXANIC_DIR}/exanic-config ${1}:1 up
${EXANIC_DIR}/exanic-config ${1}:0 promisc on
${EXANIC_DIR}/exanic-config ${1}:1 promisc on
${EXANIC_DIR}/exanic-config ${1}:0 bypass-only on
${EXANIC_DIR}/exanic-config ${1}:1 bypass-only on
${EXANIC_DIR}/exanic-config ${1}:0 speed 10000
${EXANIC_DIR}/exanic-config ${1}:1 speed 10000
EOF
chmod +x initnic.sh

cat <<EOF > cron
#nano ${NanoDir} $(date)
@reboot ${NanoDir}/utils/initnic.sh
* * * * 1-6 ${NanoDir}/license/license.sh
# uncomment the following lines if use shm.v2 API
#30 8,20 * * 1-5 ${NanoDir}/utils/sync/shfe_recv.v2.sh
#0 16 * * 1-5 pkill shfe_recv
#0 4 * * 2-6 pkill shfe_recv
EOF

nano_dir="$(echo "${NanoDir}" | sed 's/\//\\\//g')"
pattern="${nano_dir}|shfe_recv|shm\.v2"
matched_lines=$(crontab -l 2>/dev/null | grep -E "$pattern")
if [[ ! -z "$matched_lines" ]]; then
    echo "We'll going to delete the following lines of cron:"
    echo "-----------------------------------------------------------------------------------------"
    echo "$matched_lines"
    echo "-----------------------------------------------------------------------------------------"

    max_attempts=3
    attempt=1
    delete_flag=0
    while [ $attempt -le $max_attempts ]; do
    read -p "Please make sure it can be deleted, y/N? " answer
    case $answer in
        [Yy]*)
            crontab -l | grep -Ev "${pattern}" | crontab -
            echo "Cron jobs removed successfully."
            delete_flag=1
            break
            ;;
        [Nn]*)
            echo -e "\033[0;31m Operation canceled. \033[0m"
            break
            ;;
        *)
            if [ $attempt -eq ${max_attempts} ]; then
                echo -e "\033[0;31m Maximum attempts reached. Exiting without delete. \033[0m"
                break;
            else
                echo "Invalid input. Please answer with 'y' or 'n'. You have $((max_attempts - attempt)) attempt(s) remaining."
                ((attempt++))
            fi
            ;;
    esac
    done
    if [[ 0 -eq ${delete_flag} ]]; then
        echo -e "\033[0;31m Please manually delete and check your scheduled tasks to avoid duplicate scheduled tasks causing conflicts during board reset and failure to recognize devices. \033[0m"
    fi
fi

serverName="crond"
cronDir="/var/spool/cron/root"
source /etc/os-release
if [[ "ubuntu" == ${ID} ]];then
	serverName="cron"
	cronDir="/var/spool/cron/crontabs/root"
	lsb_release -a
fi

if [[ -f ${cronDir} ]];then
	cat cron >> ${cronDir}
else
	crontab cron
fi

cd ${CurrDir}
rm -rf fw driver

chown root:root ${NanoDir} -R
${NanoDir}/utils/initnic.sh
systemctl enable ${serverName}
systemctl restart ${serverName}
echo "${serverName} service is $(systemctl is-enabled ${serverName})"

echo "please tell luis the following info."
echo $(exanic-config ${1} | grep "MAC address:" | awk '{print $3}' | head -1)
echo $(ip a | grep inet | awk '{print $2}')
