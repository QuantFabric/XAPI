对应文件说明：
1),读取配置文件
	config_file.h
	config_file.cpp
2),配置文件
	hsfastdemo.conf
3),makefile
	编译：make  
	清理：make clean
4),公用函数
	public.h
	public.cpp
	os_common.h
5),运行脚本
	run.sh
6),打印信息
	showheldp.h
7),交易流程函数
   trade.cpp
   trade_assist.cpp
   trade.h
8),主函数
	main.cpp
9),nanotradeapi配置文件
	HsApiConfig.ini : 在执行程序的工作目录生效

使用流程：
1)，使用make clean & make编译生成对应的可执行程序
2)，通过修改hsfastdemo.conf调整登录，报单参数
3)，运行run.sh
4), 运行成功后，输入100查询对应的指令帮助信息,输入对应的指令进行测试
5)，内部编码格式使用GB2312