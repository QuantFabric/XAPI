# nanoapi2.0 Agent 开发指南

## 边界

本文件指导 Agent 基于 nanoapi2.0 开发客户程序。

只修改客户拥有的代码。`include/` 中的公开头文件和 `linux.x64/` 中的发布库属于 SDK 发布工件，不得修改。

## 依据

发生冲突时，按以下顺序判断：

1. `include/` 下的公开头文件
2. `nanoapi_guide.md`
3. `example/`（`01_connect_and_query.cpp`、`02_order_and_cancel.cpp`、`03_recovery.cpp`、`04_strategy.cpp`）仅说明基本用法，不补充契约；生产程序须按 `nanoapi_guide.md` 补齐风控与恢复接入

头文件与 `nanoapi_guide.md` 冲突时，以头文件为准，并指出冲突。

不得依据旧版 `nanoapi`、内部实现细节或自行猜测修改 nanoapi2.0 的公开契约。

使用公开常量和结构体，不重复声明 ABI 类型，不硬编码协议枚举值或错误号。

## 调用原则

- 生命周期、查询、报撤单和重连以 `nanoapi_guide.md` 为准；改变虚表或结构体 ABI 时须使用同一发布包的头文件与 `hsnanoapi.so` 重编客户端，使用 `ReleaseNanoApi` 销毁对象。
- 首启在 `OnInitReady()` 读取合约、席位、日初持仓（`GetPrePosition()`）、交易日和会话号，依次接收恢复委托、成交及失败应答；`OnReady()` 通知开始或恢复交易，不在 `Start` 返回后重复启动交易。
- 断线后停发新请求并保留本地状态；SDK 同日重连自动补齐委托、成交并保持 `OrderRef` 水位，收到 `OnReady()` 恢复交易（裸协议仅在该回调按值复制最新凭据）。收到 `HS_ET_NeedRestart` 后须停单并在非回调线程重建实例。
- 回调中不得抛异常、阻塞或调用 `Stop`、`ReleaseNanoApi`、`QryFund`、`QryPosition`、`QryOrder`、`QryTrade`。
- 静态读取接口（`GetInstrumentInfo*`、`GetSeatInfo`、`GetPrePosition`、`GetTradingDay`、`GetSessionID`）自 `OnInitReady()` 开放，同日重连快照不变，会话失效或停机关闭新读取，已返回静态指针有效至 `ReleaseNanoApi()`；动态查询结果由客户调用 `Release()`。
- 同步返回 `0` 仅表示请求已发出，终态以异步回报为准；账号、密码、`BindSessionID`、AppID 和认证码只通过 `NanoLogin` 传入，`SessionID` 为柜台分配的交易会话号。
- `NanoOrder::OrderSysID` 与 `NanoTrade::TradeID` 为 `long long`（`0` 表示无可用编号，不作唯一标识），不得按字符串读写；UDP 裸协议撤单报文中的 `OrderSysID` 仍为 ASCII 字符串。
- `QryOrder` / `QryTrade` 返回账户全量数据且柜台允许同账号跨会话撤单；1–12 私有流恢复和自建持仓仅适用于独占账户且不换绑会话，多会话共用须用 13–24 全量流，按 `GetSessionID()` 过滤，零号补单不得盲目自动撤单。
- 冷启不恢复历史非零 `ErrorID`、撤拒事件及在途未确认单；`NanoOrder::TradeVolume` 已含累计成交，不得与回放成交重复叠加；多笔零号补单（`SessionID==0 && OrderRef==0`）不得仅按 `(SessionID, OrderRef)` 覆盖；撤拒次数、废单与信息量等风控统计须客户本地持久化。
- 恢复前提是柜台 `900014=0` 且异常时断开 TCP；空账户重启等极端场景存在检测盲区。

## 安全

- 未经用户明确批准，不连接真实柜台，不发送真实委托，不执行故障、容量或破坏性测试。
- 公开接口无法表达需求时，报告缺失的契约，不得通过修改头文件、二进制或猜测内部行为绕过。
