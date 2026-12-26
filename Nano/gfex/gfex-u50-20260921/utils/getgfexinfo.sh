#!/bin/bash

# 获取当前小时
HOUR=$(date +"%H")

# # 根据时间决定文件名
# if [ $HOUR -ge 16 ]
# then
#     TODAY=$(date +".gfex_%Y%m%d_pm.bin")
# else
#     TODAY=$(date +".gfex_%Y%m%d_am.bin")
# fi
TODAY=$(date +".gfex_contract_index_%Y%m%d_am")

if [ -f /tmp/$TODAY ]
then
    exit 0
fi

# download from internet
scp -o ConnectTimeout=10 -i /root/.ssh/id_rsa -P 19900 wf@119.3.128.227:/tmp/$TODAY /tmp/
#scp -o ConnectTimeout=10 -i /root/.ssh/id_rsa -P 22 root@10.188.198.20:/tmp/$TODAY /tmp/

if [ ! -f /tmp/$TODAY ]
then
    # failed to download init data from internet. download from local server.
    if [ ! -f /usr/bin/ftp ]
    then
        echo "failed to download init data from internet. trying to download from local server."
        echo "please run cmd 'yum install ftp -y' first"
        exit -1
    fi
    ftp -v -n 172.220.11.182 <<EOF
    user initdownloader hwqh2020
    binary
    lcd /tmp/
    prompt
    mget $TODAY
    bye
EOF
fi
