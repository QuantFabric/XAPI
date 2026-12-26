# NanoAPI 2.0 入门教程

四个示例均可独立编译运行。首次接入建议先运行 01，想改写策略可直接从 04 开始。

| 课程 | 源码文件 | 学习目标 | 运行行为 |
| --- | --- | --- | --- |
| 第 1 课 | `01_connect_and_query.cpp` | 登录，读取合约和席位，查询资金、持仓、委托和成交 | 只读，查询后退出 |
| 第 2 课 | `02_order_and_cancel.cpp` | 首次就绪后以跌停价买开，按会话号和报单引用匹配回报，已报或部成时撤余量 | **真实发单，可能成交** |
| 第 3 课 | `03_recovery.cpp` | 恢复委托表和累计成交量，区分自动重连与实例重建 | 只读常驻 |
| 第 4 课 | `04_strategy.cpp` | 在单合约策略中整合查询、行情、报撤单和恢复 | 默认不报单，就绪后对所有已报回报尝试撤单 |

## 3 步快速跑通

### 第 1 步：填写配置（改 2 个文件，4 课共用）

1. 编辑 `HSNanoConfig.ini`，填写柜台地址：
   - `NanoServerIP`：柜台 IP
   - `NanoServerPort`：柜台端口
   - （其余参数入门阶段保持默认即可）

2. 编辑 `account.env`，填写你的账号与演示合约：
   - `ACCOUNT_ID`：资金账号
   - `PASSWORD`：登录密码
   - `BIND_SESSION_ID`：绑定会话号（`1~12` 只收当前会话回报，`13~24` 收账户全量回报）
   - `APP_ID`、`AUTH_CODE`：看穿式认证信息
   - `INSTRUMENT_ID`：当前交易日有效合约代码（区分大小写，如 `rb2505`、`au2506`、`IF2506`）

### 第 2 步：一键编译

```bash
make
```

### 第 3 步：选择一课运行

```bash
./run.sh 01    # 登录和查询
./run.sh 02    # 会发单，请仅在模拟环境运行
./run.sh 03    # 观察恢复，Ctrl+C 退出
./run.sh 04    # 仅用独立模拟账户，就绪后会尝试撤单，Ctrl+C 退出
```

第 2 课按合约最小限价报单量下单，未设置最小量时用 1 手。跌停价也可能成交。断线或等待 15 秒超时后程序会退出，请核对未确认委托，退出不会自动撤单。

## 第 3 课如何观察恢复

- 首次启动时，`OnInitReady` 读取日初持仓条数。SDK 随后回放委托和成交，`OnReady` 打印恢复结果。
- 同日断线时保留本地数据。重连后用委托回报覆盖原记录，按增量成交累加手数，再次收到 `OnReady`。累计成交量与持仓量含义不同。
- 收到 `HS_ET_NeedRestart` 后，主线程停止并释放旧实例，创建新 API 和 SPI，从空表重新恢复。

## 第 4 课如何改写策略

**请使用只交易目标合约、没有其他合约昨仓的独立模拟账户。** 示例不按合约过滤昨仓和成交。即使未接入行情，就绪后也会对收到的每条已报委托尝试撤单，包括其他策略的委托。

- 首启时读取交易日，以昨仓多减空初始化净仓。委托按第 3 课的规则覆盖更新，成交按买入加、卖出减更新净仓。
- 同日重连保留委托表和净仓。每次回放结束，`OnReady` 刷新会话号并打印交易日、会话号、委托笔数和净仓。回放期间不撤单，恢复完成后不补撤。

- 行情入口为 `OnMarketData`。最新价高于 100 时卖开 1 手，低于 100 时买开 1 手，等于 100 时不报单。每条符合条件的行情都会触发报单，不等待上一笔结束。
- `main` 中的模拟行情默认注释。取消注释后每秒以 99 的价格尝试买开 1 手。请先核对合约的价格范围、最小变动价位和最小报单量。
- 当前会话私有流可能看不到其他会话的成交。净仓不能用来判断可平量。

## 新手最容易踩的 5 个坑

1. **`SubmitOrder() == 0` 不代表下单成功或成交**：只表示报文已发出，最终结果必须看异步回调 `OnRtnOrder`（正常回报/交易所废单）和 `OnRspFailedSubmitOrder`（柜台拒单）。
2. **`Qry*` 返回的 `ResultSet` 必须调用 `Release()`**：包括 `ErrorID() != 0` 的非空结果；静态快照 `GetInstrumentInfo()` / `GetSeatInfo()` / `GetPrePosition()` 则由 API 内部托管，无需释放。
3. **不要在 `OnInitReady` / `OnReady` / `OnEvent` / `OnRtnOrder` 等回调线程里阻塞或调用 `Qry*` / `Stop` / `ReleaseNanoApi`**：SDK 会在重连 `OnReady()` 前自动补齐委托与增量成交，无需手工在回调中查询；收到 `HS_ET_NeedRestart` 后必须交由独立业务线程执行实例重建（详见 `nanoapi_guide.md` 3.3）。
4. **`BindSessionID` 与 `GetSessionID()` 不是同一个值**：前者是你指定的流订阅槽位（`1~24`），后者是柜台分配的真实交易会话号；撤单和回报匹配一律用 `GetSessionID()`。
5. **价格必须符合涨跌停与 `PriceTick` 整数倍**：下单前先从 `GetInstrumentInfoByID()` 读取合约要素。

---

## 首次运行常见报错速查

| ErrorID | 常见原因 | 排查方式 |
| --- | --- | --- |
| `1`（`ERROR_CONFIG_LOAD`） | 配置文件打不开、有未知键或取值非法 | 检查 `HSNanoConfig.ini` 路径、拼写及注释格式 |
| `2`（`ERROR_SERVER_ADDRESS_INVALID`） | `NanoServerIP` 或 `NanoServerPort` 无效 | 检查 `HSNanoConfig.ini` 顶部两行 |
| `3`（`ERROR_START_PARAM`） | 登录字段为空、超长或 `BindSessionID` 不在 `1~24` | 检查 `account.env` 各项是否填写完整 |
| `14` / `15` | 无法连上柜台或 FENS 地址解析失败 | 检查网络连通性及 `NanoServerIP` / `NanoServerPort` |
| `18` / `1236` | 看穿式认证失败 / 授权信息错误 | 检查 `account.env` 的 `APP_ID` 与 `AUTH_CODE` |
| `33` / `1000` / `1204` | 登录失败 / 密码错误 / 账号不存在 | 检查 `account.env` 的 `ACCOUNT_ID` 与 `PASSWORD` |
| `1237` | `BindSessionID` 已被其他连接占用 | 把 `account.env` 的 `BIND_SESSION_ID` 换一个（`1~24`） |
| `2622` / `2623` | 报单价格超涨跌停或不满足最小变动价位 | 核对合约 `LowerLimitPrice` / `UpperLimitPrice` / `PriceTick` |
