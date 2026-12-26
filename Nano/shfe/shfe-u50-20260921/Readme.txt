1 fw：U50板卡固件
MD5：
bf68234be28c01431c5c6d5b3022b91e  shell_top_xilinx_u50_mem_eth_dyn_shfemd_260720.rbf

2 net-sample-code 网络版参考实例代码，投资者可参考此部分代码开发
MD5：
0e8451c95749917ebbb8250c1b356587  libnano_u50_shfe_udp.so
【网络版使用步骤】
说明：网络版行情是复用本地版0通道订阅的行情然后从网口0、1交替发送 
1）sample-code/demo 下运行 ./run.sh
2）net-sample-code/demo 下运行 ./run.sh

3 sample-code 本地版参考实例代码，投资者可参考此部分代码开发
MD5：
e47e1674a1f964dcd996c0f628f29e15  libshfe_u50_threads.a
78db86a5d8614cdd5812464606179729  libshfe_u50_threads.so

4 utils：
    reg: 寄存器读取 
        ./nano_state    --获取寄存器信息
        ./hs-capture -i 0 -N -H 12 -w test.pcap

5【change log】
本次升级内容：
1、历史问题修复，加强版本稳定性
