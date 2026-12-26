1.sample-code 参考实例代码，投资者可参考此部分代码开发
2.fw：U50板卡rbf固件
3.utils：
    reg: 寄存器相关 
	./nano_state   			    			--获取寄存器信息
    ./hs-capture -i 1 -H 4 -N -w dma1.pcap 	--抓取DMA通道1数据包，并保存到dma1.pcap中
	./pio_ctrl				      			--读写寄存器
4.sample-code/demo：
	config_0.ini 			      			--配置文件
 

[Change Log]:
该版本为 中金2.0版本 FPGA U50 板卡16通道订阅本地版，涵盖以下几点：

1. 支持中金全量合约2.0数据FPGA解码并上送
2. 支持4路MAC随意接线
3. 支持A路和B路去重择优，如两路同时丢包，则上送丢包事件显示丢包信息
4. 支持16路DMA输出，支持DMA0-DMA15通道输出
5. 支持合约订阅，支持全量订阅:all，粗略订阅如IO，以及精确订阅合约
6. 根据当天日期生成当日bin文件, 例如：2025年8月1日 在目录/tmp/ 下 生成文件 .20250801_V2.bin 里面包含当日信息
7. 初始化完成后支持软件重启

注意：
1. 初次使用时，先烧写rbf文件，再运行./autoinstall cffex进行部署
2. 若demo文件夹下不存在api文件，可在该文件路径下直接运行 make 命令生成api文件
3. 部署后可使用 crontab -l 命令查看当前服务器的定时任务，该版本一共3行
4. 默认解码输出为5个DMA通道，如果需要增加通道，


本次版本信息如下:
软件版本（Soft Version）: 1.1.1.2		
固件版本日期（Ver Compile Date）: 20261111	
固件版本（Ver Compile Version）：04000202

     
MD5：
a281282a3b8e8f532e4938eeaab21ff4  shell_top_xilinx_u50_mem_eth_dyn_cffex_261111.rbf
fd8c65554ede521aff2ca566f0b27a13  libcffex_nano_u50.so


