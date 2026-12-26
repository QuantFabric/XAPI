20261013：
software version: Oct 13 2026 09:45:30 Shfe V2.1.1.13
FPGA version: e3020210, update data: 20260831

sample-code/demo目录下面是两个版本的参考示例程序，投资者参考开发即可。
安装前需要先将上版本安装后的定时任务删除。
【回调版本】
/root/nano_exanic_shfe/sample-code/demo/callback/ ---回调版本示例程序，动态库版本
/root/nano_exanic_shfe/sample-code/demo/callback_a/ ---回调版本示例程序，静态库版本
【共享内存版本】
使用前需要启动一下/root/nano_exanic_shfe/utils/sync/shfe_recv.v2.sh脚本 ---定时任务默认注释，使用共享内存版本放开即可
/root/nano_exanic_shfe/sample-code/demo/shm.v2 ---共享内存版本示例程序

【MD5码】
1、/fw/
91621c0eb89b8ce4b4e2423c051f2eaf  exanic_x10_shfemd_top_260831.fw.gz
f593311f534bc8c64464e7ad1ead1ea3  exanic_x25_shfemd_top_260831.fw.gz

2、/root/nano_exanic_shfe/sample-code/demo/callback_a/
使用静态库版本时需将 libexanic.a 置于该路径下编译生成api
707ec98ee8461e9db40939348aac95e1  libshfe_recv.a
4ddd7a48a2c7eb623be290522704e3a0  Makefile
d3050e177920503725e4412b2c80b556  ApiDemoCallback.c

3、/root/nano_exanic_shfe/sample-code/demo/callback/
f7a209f96fbff875995bbd23d373d862  libshfe_recv.so
1979e18ed5555b6d4c57491a8a3e151e  Makefile
d3050e177920503725e4412b2c80b556  ApiDemoCallback.c

4、/root/nano_exanic_shfe/sample-code/demo/shm.v2/
b26bbfb009e21ae4d872b8acae30065b  ApiDemoShareMem.c
cbd35b91df91ff89b82965d2377a1be3  libshfev2api.a
beeabed6a8d2288b3c28c7da56c0d4a3  Makefile
a014dc90c4409a2431db262d4aec7a2b  api_sharemem

5、/root/nano_exanic_shfe/utils/sync/
14d2d6d44cd06b4605024bd0f2710a03  shfe_recv.v2

6、/root/nano_exanic_shfe/sample-code/interface/
01480cae3ff4e86613edac003de01972  commonheader.h


