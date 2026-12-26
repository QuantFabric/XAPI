# Nano 极速 API（nanoapi2.0）使用指南

| 文档项 | 说明 |
| --- | --- |
| **适用版本** | `APIV2.3.0`（对应发布包 `nanoapi_2.3.0`，沿用现网 V14 协议） |
| **运行平台** | Linux x64（推荐 CentOS 7.9、GCC 4.8.5+、C++11） |
| **配套头文件** | `HSNanoApi.h`、`HSNanoStruct.h`、`HSNanoDataType.h`、`HSNanoError.h` |

> **读者注意**：本文档以 Nano 极速 API（nanoapi2.0）实际发布包及公开头文件为准；后续版本如有设计或接口调整，以对应交付包及配套技术手册为准。

> **本版重要变更与 ABI 升级说明（V2.3.0）**：
> - 新增 `HSNanoSpi::OnInitReady()` 与 `HSNanoApi::GetPrePosition()`，完善盘中重启与断线恢复能力。
> - 将 `NanoTrade::TradeID`（`NanoTradeID`）改为有符号 64 位整数（`long long`）。
> - 上述变更影响了 C++ 虚表与结构体 ABI，**客户必须使用同一发布包内的头文件和 `hsnanoapi.so` 重新编译客户端**，切勿跨版本混用。

---

## 目录

- [1. 快速入门](#1-快速入门)
- [2. 基本概念](#2-基本概念)
- [3. 生命周期与异常恢复](#3-生命周期与异常恢复)
- [4. 静态信息查询](#4-静态信息查询)
- [5. 资金](#5-资金)
- [6. 持仓与保证金](#6-持仓与保证金)
- [7. 交易](#7-交易)
- [8. 裸协议（EFVI UDP 自组包）](#8-裸协议efvi-udp-自组包)
- [9. 风控与生产运维实践](#9-风控与生产运维实践)
- [10. 附录](#10-附录)

---

# 1. 快速入门

本章介绍 nanoapi2.0 SDK 发布包内容，并演示从最小配置、编译链接到跑通入门示例的最短路径。详细配置参数、高可用部署及生产调优请参阅第 3 章和第 9 章。

## 1.1. SDK 发布包结构

```text
nanoapi_2.3.0/
├── nanoapi_guide.md              # 本使用指南
├── AGENTS.md                     # AI Coding Agent 开发约束说明（辅助开发使用）
├── include/                      # 公开 C++ 头文件
│   ├── HSNanoApi.h               # 主接口：HSNanoApi / HSNanoSpi 及导出函数（已包含 HSNanoError.h）
│   ├── HSNanoStruct.h            # 公开请求、应答、回报与快照结构体
│   ├── HSNanoDataType.h          # 基础类型别名与业务字典常量
│   └── HSNanoError.h             # API 本地与 Nano 柜台错误号常量
├── linux.x64/
│   └── hsnanoapi.so              # API 动态库（Linux x64）
└── example/                      # 独立单文件入门示例
    ├── README.md                 # 示例说明与新手报错速查
    ├── HSNanoConfig.ini          # 示例配置文件
    ├── account.env               # 示例账号与合约环境变量
    ├── Makefile                  # 编译脚本
    ├── run.sh                    # 启动脚本（已自动设置 LD_LIBRARY_PATH 与 /sbin）
    ├── 01_connect_and_query.cpp  # 登录与查询
    ├── 02_order_and_cancel.cpp   # 真实报单与撤单
    ├── 03_recovery.cpp           # 自动重连与实例重建
    └── 04_strategy.cpp           # 单合约策略骨架
```

### 1.1.1. 入门示例路线图

| 课程 | 源码文件 | 学习目标 | 运行行为 |
| --- | --- | --- | --- |
| 第 1 课 | `example/01_connect_and_query.cpp` | 登录，读取合约和席位，查询资金、持仓、委托和成交 | 只读，查询后退出 |
| 第 2 课 | `example/02_order_and_cancel.cpp` | 首次就绪后以跌停价买开，按会话号和报单引用匹配回报，已报或部成时撤余量 | **真实发单，可能成交** |
| 第 3 课 | `example/03_recovery.cpp` | 恢复委托表和累计成交量，区分自动重连与实例重建 | 只读常驻 |
| 第 4 课 | `example/04_strategy.cpp` | 在单合约策略中整合查询、行情、报撤单和恢复 | 默认不报单，就绪后对所有已报回报尝试撤单 |

## 1.2. 编译与链接

推荐运行环境：Linux x64、CentOS 7.9、GCC 4.8.5+（C++11）、`make`、`pthread`。

集成客户自有策略程序时：

- **头文件包含**：`#include "HSNanoApi.h"`（该头文件已自动包含 `HSNanoStruct.h`、`HSNanoDataType.h` 和 `HSNanoError.h`）。
- **编译选项**：`-std=c++11 -I include`
- **链接选项**：`-L linux.x64 -l:hsnanoapi.so -lpthread`
- **运行环境**：将 `linux.x64` 加入 `LD_LIBRARY_PATH`（或链接时指定 `-Wl,-rpath,<库目录>`）；使用 Solarflare EFVI 网卡时确保 `PATH` 包含 `/sbin`。

## 1.3. 最小配置与运行示例

### 第 1 步：填写配置

1. 编辑 `example/HSNanoConfig.ini`，填写柜台 IP 和端口（其余保持默认即可跑通）：

```ini
# 最小入门配置（扁平 Key=Value 格式，不可添加 [Section]）
NanoServerIP=127.0.0.1
NanoServerPort=8000
TCPBusyMode=0
TCPTradingCPUID=-1
JKZXRealPublicKey=1
Path=./log
Level=1
```

2. 编辑 `example/account.env`，填写期货公司或测试环境提供的 `ACCOUNT_ID`、`PASSWORD`、`BIND_SESSION_ID`（`1–24`）、`APP_ID`、`AUTH_CODE` 及当前交易日有效合约 `INSTRUMENT_ID`（区分大小写，如 `cu2608`）。

### 第 2 步：编译与运行

```bash
cd example
make clean all

./run.sh 01    # 登录和查询
./run.sh 02    # 会发单，请仅在模拟环境运行
./run.sh 03    # 观察恢复，Ctrl+C 退出
./run.sh 04    # 仅用独立模拟账户，就绪后会尝试撤单，Ctrl+C 退出
```

> **提示**：若 `Start` 返回非 `0`，请先查阅 [10.4 分类错误码表](#104-错误号与分类错误码表) 或 `example/README.md` 报错速查表定位原因（如 FENS 地址不可达、密码/认证码错误、会话被占用等）。生产程序须以 `OnReady()` 为交易就绪通知，并按 [3.3 节](#33-异常重连与重启恢复) 完成异常恢复与风控接入。

---

# 2. 基本概念

本章说明 nanoapi2.0 的通信架构、接口分层、线程模型、并发与指针生命周期契约以及版本规则。

## 2.1. 架构与通信通道

nanoapi2.0 面向恒生 Nano 极速期货柜台，采用**控制/查询/回报与高速报撤单分流**的双路径架构：

```mermaid
flowchart LR
    subgraph Client["客户策略进程"]
        Biz["策略业务线程<br/>(调用 SubmitOrder / CancelOrder / Qry*)"]
        Cb["TCPWorkThread 回调线程<br/>(触发 HSNanoSpi 回调)"]
        Rt["FutuRuntime 线程<br/>(心跳 / 重连 / 日志)"]
    end

    subgraph Server["Nano 柜台"]
        FENS["FENS 寻址服务<br/>(NanoServerIP:Port)"]
        TradeTCP["交易前置 TCP 通道<br/>(认证/登录/查询/回报)"]
        TradeUDP["极速报撤单入口<br/>(FPGA / UDP 端口)"]
    end

    Biz -- "1. Start() 首次寻址" --> FENS
    FENS -. "返回业务前置地址" .-> Biz
    Biz -- "2. 认证/登录/同步查询(Qry*)" --> TradeTCP
    TradeTCP -- "3. 静态快照 & 实时回报主推" --> Cb
    Biz -- "4. 报单/撤单<br/>(优先 EFVI，回退 UDP)" --> TradeUDP
```

核心通道特征如下：

1. **寻址（FENS）**：`Start()` 首次启动时连接 `HSNanoConfig.ini` 指定的 `NanoServerIP:NanoServerPort` 解析业务前置地址；运行期同日网络闪断自动重连时直接重连原交易地址，不重走 FENS。
2. **TCP 通道（控制、查询与回报）**：承载认证登录、静态数据加载、运行期同步查询（`QryFund` / `QryPosition` / `QryOrder` / `QryTrade`）、交易所状态及报单/成交回报主推。
3. **高速上行通道（报单与撤单）**：`SubmitOrder()` 和 `CancelOrder()` 在调用线程直接组包发送。具备 Solarflare 网卡并配置 EFVI 参数时优先使用原生 **EFVI** 发送；否则自动通过标准 **UDP Socket** 发往柜台极速报单端口。开通裸协议权限的客户也可获取凭据后自行组装 EFVI UDP 报文（见 [第 8 章](#8-裸协议efvi-udp-自组包)）。
4. **本地静态快照 vs 远程同步查询**：
   - `GetInstrumentInfo*`、`GetSeatInfo`、`GetPrePosition` 在 `Start()` 时一次性加载到本地内存快照，盘中零网络开销。
   - `QryFund`、`QryPosition`、`QryOrder`、`QryTrade` 为**向柜台发起的远程同步分页查询**，存在网络往返与柜台处理耗时，**严禁在低延迟交易热路径中高频调用**。
5. **行情说明**：nanoapi2.0 为纯交易接口，**不内置行情订阅与行情回调**，生产环境请另行接入交易所组播行情或经纪商行情源。

## 2.2. 接口分层

nanoapi2.0 采用经典的 **API + SPI** 回调模型：

- **`HSNanoApi`**：交易与查询接口，客户通过 `NewNanoApi()` 获取实例并发起控制、查询与报撤单调用。
- **`HSNanoSpi`**：事件回调接口，客户继承并覆写虚函数，接收就绪通知、运行期异常事件、委托/成交主推、柜台拒单及交易所状态变化。

## 2.3. API 线程模型与回调约束

`Start()` 成功返回后，SDK 内部运行两类后台线程；报单和撤单（含 EFVI/UDP 组包）直接在客户调用线程同步执行，不经过额外发送队列线程。

| 线程名称 | 数量 | 主要职责 | 绑核与轮询配置 |
| --- | --- | --- | --- |
| `TCPWorkThread` | 每个 `HSNanoApi` 实例 1 条 | 维护 TCP 通道、接收应答与回报，并执行全部 `HSNanoSpi` 回调 | `TCPBusyMode`、`TCPTradingCPUID` |
| `FutuRuntime` | 进程内唯一（多实例共用） | 心跳定时、断线重连调度、异步日志落盘 | 内部管理 |

> **警告（SPI 回调线程严格禁令）**：
> 以下全部回调均在 `TCPWorkThread` 中串行触发：`OnInitReady`、`OnReady`、`OnEvent`、`OnRtnOrder`、`OnRtnTrade`、`OnRspFailedSubmitOrder`、`OnRspFailedCancelOrder`、`OnRtnExchangeStatus`。
> 1. **严禁长时间阻塞**：会直接延迟后续回报处理并可能导致心跳超时断线；重计算或落盘逻辑应投递到策略自有业务线程。
> 2. **严禁抛出 C++ 异常**：SDK 不捕获 SPI 抛出的异常，抛异常会导致进程中止。
> 3. **严禁调用 `QryFund`、`QryPosition`、`QryOrder`、`QryTrade`、`Stop`、`ReleaseNanoApi`**：
>    - 在回调线程误调用四个 `Qry*` 接口会立即返回错误结果集（`ErrorID() == ERROR_STOP_IN_CALLBACK`），不影响其他业务线程的在途查询。
>    - 在回调线程误调用 `Stop()` 或 `ReleaseNanoApi()` 会返回 `ERROR_STOP_IN_CALLBACK`（`4`），实例保持原状不释放，须在非回调线程重新调用。

## 2.4. 线程安全、可重入与指针生命周期总览

为便于多线程策略安全集成，下表汇总全部公开接口与数据的并发及内存契约：

| 类别 | 接口 / 对象 | 多线程并发调用 | 回调线程可重入 | 指针 / 对象生命周期 |
| --- | --- | --- | --- | --- |
| **报撤单** | `SubmitOrder` / `CancelOrder` | 支持（通过原子状态门控保护，与断线/停机互斥排空）；单实例高频并发建议由单发送线程串行以减少网卡/锁竞争 | **允许**（如在 `OnRtnOrder` 中触发撤单） | 入参仅在调用期间读取，API 不持有入参指针 |
| **取号** | `GetNextOrderRef` | **线程安全**（原子单调递增，保证不返回重复号） | **允许** | 返回值（`NanoRef`） |
| **只读标识** | `GetTradingDay` / `GetSessionID` | **线程安全** | **允许** | 返回值（`int`），自 `OnInitReady()` 起可读，停机或会话失效后返回 `0` |
| **静态快照** | `GetInstrumentInfoByID` / `GetInstrumentInfo` / `GetSeatInfo` / `GetPrePosition` | **线程安全** | **允许** | **指针稳定**：API 内部托管只读快照，自 `OnInitReady()` 起可读，同日重连不变，已取得指针有效至 `ReleaseNanoApi()`；`Release()` 为安全空操作 |
| **裸协议凭据** | `GetRawProtocolInfo` | **禁止业务线程持有引用并发读取** | **仅限在 `OnReady()` 回调内按值复制** | 返回 SDK 内部引用，须在 `OnReady()` 中立即按值拷贝，断线时作废旧副本 |
| **远程同步查询** | `QryFund` / `QryPosition` / `QryOrder` / `QryTrade` | **线程安全**（同类查询内部加锁串行排队） | **严禁**（返回 `ERROR_STOP_IN_CALLBACK`） | **调用方持有**：每个非空结果（含错误结果）均须调用一次 `Release()`，释放后其元素指针立即失效 |
| **生命周期** | `Start` / `Stop` / `ReleaseNanoApi` | 须由业务主线程有序管理，勿并发 `Start`/`Release` | `Stop`/`ReleaseNanoApi` **严禁**在回调线程调用 | `ReleaseNanoApi` 后须置空指针，不得自行 `delete` |
| **SPI 回调参数** | `OnRtnOrder` / `OnRtnTrade` / `OnRspFailed*` / `OnRtnExchangeStatus` 入参指针 | 单实例内由 `TCPWorkThread` 串行回调 | — | **临时栈对象指针**：仅在当次回调执行期间有效，**回调返回后立即失效**，留存数据必须按值深拷贝 |

## 2.5. 版本规则与 ABI 兼容性

nanoapi2.0 采用三段式发布版本号 `a.b.c`，运行时可调用 `GetNanoApiVersion()` 获取（可在创建 API 前调用，返回静态字符串指针，调用方不得释放）：

- **`a`（协议主版本号）**：改变表示底层协议或核心架构存在不兼容变更。
- **`b`（功能版本号）**：新增公开接口、字段或能力时递增。
- **`c`（补丁版本号）**：缺陷修复与性能优化时递增。

`GetNanoApiVersion()` 返回字符串格式为 `APIV2.3.0 <编译日期> <编译时间>`（例如 `APIV2.3.0 Dec 23 2026 10:49:00`）。集成与升级时请始终使用同一发布包内的头文件与 `hsnanoapi.so`，并在程序启动日志中核对版本前缀。

---

# 3. 生命周期与异常恢复

API 对象由三个 C 导出函数管理。完整生命周期顺序为：

`GetNanoApiVersion()`（可选）→ `NewNanoApi()` → `Start()` → 报撤单 / 查询 / 回报 → `Stop()` → `ReleaseNanoApi()`

```cpp
extern "C"
{
    // 获取 API 版本号；可在创建 API 前调用，返回指针由内部持有，不应释放。
    NANO_API_EXPORT const char *GetNanoApiVersion();

    // 创建交易接口实例；configFileName 为 nullptr 时读取工作目录 HSNanoConfig.ini。
    NANO_API_EXPORT HSNanoApi *NewNanoApi(const char *configFileName = nullptr);

    // 销毁实例；传入 nullptr 返回 0，禁止在 SPI 回调线程调用。
    // 返回 ERROR_STOP_IN_CALLBACK 时对象未销毁，须在非回调线程重新释放。
    NANO_API_EXPORT int ReleaseNanoApi(HSNanoApi *api);
}
```

## 3.1. 创建与配置

### 3.1.1. 创建 API（`NewNanoApi`）

```cpp
#include "HSNanoApi.h"

class MySpi : public HSNanoSpi { /* 覆写所需回调 */ };

HSNanoApi *api = NewNanoApi("./HSNanoConfig.ini");
if (api == nullptr)
{
    // 通信资源初始化失败、内存分配失败，或同进程存活实例数超过上限 16
}
```

创建阶段契约：

- `NewNanoApi` 仅加载公共配置文件（`HSNanoConfig.ini`）；账号、密码、`BindSessionID`、`AppID` 和 `AuthCode` 均在调用 `Start()` 时通过 `NanoLogin` 传入。
- **配置错误延迟上报**：若配置文件打不开、存在非法配置（未知键、带名称的 `[Section]`、非法取值）或忙等模式下 `TCPTradingCPUID` 候选核耗尽，`NewNanoApi()` 仍返回非空对象，并在后续调用 `Start()` 时返回 `ERROR_CONFIG_LOAD`（`1`）。
- **返回 `nullptr` 的场景**：通信资源初始化失败、内存分配失败，或单进程同时存活的实例数超过上限 **16**（超限时 `stderr` 输出 `errorId=24`，对应 `ERROR_COMM_RESOURCE_INIT`）。
- 同一配置文件可被多个 `HSNanoApi` 实例共用，每个实例向 `Start()` 传入各自的 `NanoLogin`。

### 3.1.2. 配置文件详解（`HSNanoConfig.ini`）

配置文件采用**无章节的扁平 `Key=Value` 格式**，`#` 开头为注释，所有参数名均以大写字母开头。

> **严格校验规则**：
> - 出现未知配置键、带名称的 `[Section]` 或不符合格式与值域的值，都会导致 `Start()` 返回 `ERROR_CONFIG_LOAD`（`1`）。
> - `NanoServerPort` 和 `EFVILocalPort` 可留空或填 `0–65535`；`NanoServerPort` 留空或为 `0` 时，`Start()` 返回 `ERROR_SERVER_ADDRESS_INVALID`（`2`）。
> - `TCPBusyMode` 和 `JKZXRealPublicKey` 接受 `0`、`1`、`true`、`false`（大小写不限）。

#### 连接、线程与报单通道参数

| 配置项 | 默认值 | 说明 |
| --- | --- | --- |
| `NanoServerIP` | 空 | Nano 柜台 FENS 服务器 IPv4 地址（**必填**） |
| `NanoServerPort` | `0` | Nano 柜台 FENS 服务器端口，范围 `1–65535`（**必填**） |
| `TCPBusyMode` | `0` | TCP 回报线程监听模式：`0` 使用 `epoll`（低 CPU 占用）；`1` 关闭 `epoll` 忙等轮询（低时延，生产强烈建议配合 `TCPTradingCPUID` 绑核） |
| `TCPTradingCPUID` | `-1` | `TCPWorkThread` 绑核设置：`-1` 不绑核；单个非负整数（如 `4`）绑定指定核；逗号分隔的互不重复非负整数列表（如 `4,5,6,7`）按顺序为同进程多实例分配候选核 |
| `EFVINetworkCardName` | 空 | 支持 EFVI 的网卡名（通常为 Solarflare 网卡，如 `ens192`）。网卡探测依赖 `ethtool`，运行环境（尤其是 `systemd` 或非登录 shell）须确保 `PATH` 包含 `/sbin` |
| `EFVINetworkIP` | 空 | EFVI 网卡对应的本机 IPv4 地址 |
| `EFVILocalPort` | `0` | EFVI 本地发送端口（`0–65535`），需确保无端口冲突 |
| `JKZXRealPublicKey` | `1` | 看穿式监管监控中心公钥：`0` 测试/仿真公钥；`1` 生产正式公钥 |

**多实例候选核分配规则**：配置候选核列表时，`NewNanoApi()` 按顺序为每个实例分配同进程首个空闲核，`ReleaseNanoApi()` 释放归还。当候选核耗尽时：
- `TCPBusyMode=1`（忙等模式）：`Start()` 返回 `ERROR_CONFIG_LOAD`（`1`）。
- `TCPBusyMode=0`（epoll 模式）：记录 `WARN` 日志并自动退回不绑核。
- 省略 `TCPTradingCPUID` 或设为 `-1` 时，两种模式均允许不绑核。

**EFVI 与 OpenOnload 共存部署提示**：同一进程可使用原生 EFVI 发送报撤单，同时使用 Solarflare OpenOnload 加速 TCP 回报。部署时须分别规划网卡端口、`EFVILocalPort` 和 VI（Virtual Interface）资源，避免 Onload 的 UDP socket 或硬件过滤规则与 EFVI 流量冲突；共用物理端口时，须提前确认网卡与驱动可为两条路径分配足够的 VI。

#### 日志参数

| 配置项 | 默认值 | 说明 |
| --- | --- | --- |
| `Path` | `./log` | 日志输出目录；留空时默认 `./log` |
| `Level` | `1` | 统一日志级别：`0` DEBUG / `1` INFO / `2` WARN / `3` ERROR / `4` 关闭（不创建日志文件）。非法值导致 `Start()` 返回 `ERROR_CONFIG_LOAD`（`1`） |

- **命名与分级**：日志写入 `nanoapi_YYYYMMDD_HHMMSS.log`（如 `nanoapi_20261117_164704.log`）。`DEBUG` 记录每笔交易、查询请求/应答及回报明细；`INFO` 记录启动、连接、登录、重连及看穿式采集等关键事件；`WARN`/`ERROR` 记录异常。**生产低延迟环境建议设为 `1`（INFO）、`2`（WARN）或 `4`（关闭），切勿开启 `0`（DEBUG）**。
- **自动切分**：单文件达到 **50 MiB** 后，下一条写入前自动切至 `nanoapi_YYYYMMDD_HHMMSS_001.log`（编号递增），不截断单行日志；切换失败时输出 `stderr` 并继续写旧文件，后续重试。
- **多实例共用**：进程内多个 API 实例共用首个实例的日志配置与文件，日志中通过内部保存的 API 对象地址字段区分来源实例（该地址仅作文本标识）。

#### 配置模板（可直接复制修改）

**模板 A：开发/仿真环境（epoll 节能 + 测试公钥 + INFO 日志）**

```ini
NanoServerIP=10.0.0.10
NanoServerPort=8000
TCPBusyMode=0
TCPTradingCPUID=-1
EFVINetworkCardName=
EFVINetworkIP=
EFVILocalPort=0
JKZXRealPublicKey=0
Path=./log
Level=1
```

**模板 B：生产低延迟环境（EFVI 报单 + 忙等绑核 + 正式公钥 + WARN 日志）**

```ini
NanoServerIP=192.168.10.20
NanoServerPort=8000
TCPBusyMode=1
TCPTradingCPUID=4,5,6,7
EFVINetworkCardName=ens192
EFVINetworkIP=192.168.10.101
EFVILocalPort=23001
JKZXRealPublicKey=1
Path=./log
Level=2
```

### 3.1.3. 会话绑定与多连接（`BindSessionID`）

Nano 柜台单资金账号最多支持 24 个会话绑定槽位（`BindSessionID` 合法范围 **`1–24`**），分为两类流订阅模式：

| `BindSessionID` 范围 | 流模式 | 回报接收范围 | 典型适用场景 |
| --- | --- | --- | --- |
| `1–12` | **私有流** | 仅接收当前会话的报单/成交主推 | 单个策略独占账号且当日不换绑会话；多策略隔离各自私有回报 |
| `13–24` | **账户全量流** | 接收该资金账号下**所有会话**的报单/成交主推 | 统一风控、全账户持仓汇总、跨连接状态监控或全账户恢复实例 |

> **关键区分**：
> - `BindSessionID` 是客户登录时指定的流订阅槽位（`1–24`）；同一账号下已被在线连接占用的 `BindSessionID` 再次登录会失败（`ErrorID=1237`）。
> - `GetSessionID()` 以及报单/成交/错误回报中的 `SessionID` 均为**柜台分配的真实交易会话号**，与 `BindSessionID` 无关。回报匹配和按会话撤单必须使用 `GetSessionID()` / 回报中的 `SessionID`。
> - 多进程共用同一资金账号时，普通交易策略应固定使用私有流（`1–12`），并对 `QryOrder` / `QryTrade`（两者始终返回账户全量数据）按 `GetSessionID()` 过滤，避免误撤其他进程的挂单。
> - 单进程最多同时存活 **16** 个 `HSNanoApi` 实例。

---

## 3.2. 启动与认证

### 3.2.1. 启动接口（`Start`）

```cpp
virtual int Start(HSNanoSpi *spi, const NanoLogin *login) = 0;
```

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| `spi` | `HSNanoSpi*` | 客户实现的回调派生类指针；传 `nullptr` 返回 `ERROR_START_PARAM`（`3`） |
| `login` | `const NanoLogin*` | 登录参数结构体指针，不得为空；API 内部按值复制，不持有该指针 |

`NanoLogin` 字段要求（字符数组均须**非空且以 `\0` 结尾**，占满数组无结尾 `\0` 或越界均返回 `ERROR_START_PARAM=3`）：

| 字段名 | 类型 | 长度 / 取值约束 | 说明 |
| --- | --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 非空，最长 18 字节 | 资金账号 |
| `Password` | `NanoPassword`（`char[16]`） | 非空，最长 15 字节 | 交易密码 |
| `BindSessionID` | `int` | `1–24` | 绑定会话槽位（见 [3.1.3](#313-会话绑定与多连接bindsessionid)） |
| `AppID` | `NanoAppID`（`char[32]`） | 非空，最长 31 字节 | 看穿式监管客户端标识 |
| `AuthCode` | `NanoAuthCode`（`char[128]`） | 非空，最长 127 字节 | 看穿式监管授权码 |

**`Start()` 同步执行与重试契约**：

- **返回 `0`（启动成功）**：已完成 FENS 寻址、建连、看穿式认证、登录、静态数据快照加载、当日委托与成交恢复及交易通道就绪。**`OnInitReady()` 与首次 `OnReady()` 均已在 `Start()` 返回前回调完成**；随后柜台推送交易所状态 `OnRtnExchangeStatus`。客户应以 `OnReady()` 作为开启交易的统一入口，不要在 `Start()` 返回 `0` 后重复启动交易逻辑。
- **启动期不发 `OnEvent`**：连接、认证与加载进度不通过 `OnEvent` 通知。
- **返回非 `0`（启动失败）**：失败期间严禁调用任何交易或查询接口。
  - 若返回 `ERROR_CONFIG_LOAD`（`1`）：因配置文件仅在 `NewNanoApi()` 时加载一次，同一实例重试 `Start()` 仍返回 `1`，必须先 `ReleaseNanoApi()`，修正配置后再重新 `NewNanoApi()`。
  - 若返回其他启动错误码（如 `2`、`3`、`14`、`15`、`18`、`33` 等）：SDK 自动回滚后，可在同一实例上使用新的完整 `NanoLogin` 再次调用 `Start()`（重新完整建连和认证）。
- **重复调用与停机后再启**：已成功启动或恢复中的实例再次 `Start()` 返回 `ERROR_START_DUPLICATED`（`13`）；调用过 `Stop()` 后再次 `Start()` 返回 `ERROR_INSTANCE_STOPPED`（`12`），须销毁并重新 `NewNanoApi()`。

### 3.2.2. 穿透式监管（看穿式采集）与登录排查

根据监管要求，客户端接入时必须同时满足两项校验：

1. **客户端授权凭证**：`NanoLogin` 中传入经期货公司审批录入的 `AppID` 与 `AuthCode`（不与具体资金账号强绑定，代表接入终端系统身份）。
2. **终端主机信息采集**：SDK 在 `Start()` 登录阶段自动采集本机操作系统、IP、MAC、硬盘/CPU/BIOS 等终端标识，并用监控中心公钥加密上报至柜台。

| 常见登录失败错误号 | 常量名 | 典型原因与排查步骤 |
| --- | --- | --- |
| `14` / `15` | `ERROR_FENS_COMM_FAILED` / `ERROR_REQUEST_TIMEOUT` | FENS 地址不可达或握手超时；检查 `NanoServerIP`/`NanoServerPort`、路由及防火墙 |
| `17` / `1058` | `ERROR_VERSION_MISMATCH` / `ERROR_BANKEXCH_BUSINESS_UNKNOWN` | 客户端与柜台协议版本不兼容；核对 `GetNanoApiVersion()` 与柜台支持版本 |
| `18` / `1231` / `1235` / `1236` | 认证或授权失败 | 检查 `AppID` / `AuthCode` 是否与期货公司录入一致，及 `JKZXRealPublicKey`（测试 `0` / 正式 `1`）是否匹配环境 |
| `19` / `20` | `ERROR_EFVI_NOT_PERMITTED` / `ERROR_FPGA_CHANNEL_INIT` | 账号未开通 EFVI/极速通道权限，或 EFVI 网卡名/IP/端口/驱动异常（检查 `PATH` 是否含 `/sbin`） |
| `32` | `ERROR_SYSINFO_COLLECT_FAILED` | 本机终端信息采集失败；核对运行账号对网卡/硬盘/系统设备的读取权限，并查看 INFO 日志中的采集记录 |
| `33` / `1000` / `1204` | 登录被拒 / 密码错误 / 无此账号 | 核对 `AccountID` 与 `Password` 是否正确、账号状态是否正常 |
| `1237` | `ERROR_SESSION_ASSIGN` | `BindSessionID` 已被其他在线连接占用，或会话号不在 `1–24`；更换空闲槽位 |

### 3.2.3. 就绪通知与运行期事件

```cpp
virtual void OnInitReady() {}
virtual void OnReady() {}
virtual void OnEvent(int eventType) {}
```

- **`OnInitReady()`**：仅在**首启或重建实例后触发一次**。表示静态快照已发布，此时可读取合约（`GetInstrumentInfo*`）、席位（`GetSeatInfo`）、日初昨仓（`GetPrePosition`）、交易日（`GetTradingDay`）和交易会话号（`GetSessionID`）。**此时禁止报撤单与 `Qry*` 动态查询**。
- **`OnReady()`**：在首次启动完成以及每次同日断线自动恢复完成后触发，表示当日委托与成交已交付完毕，可以开始或恢复交易。推荐在此回调内刷新 `GetSessionID()`、`GetNextOrderRef()` 及裸协议凭据副本。
- **`OnEvent(int eventType)`**：交易通道异常事件通知：

| 事件常量 | 值 | 含义与客户动作 |
| --- | --- | --- |
| `HS_ET_TradeDisConnect` | `1` | 交易连接断开，交易能力已中断，SDK 进入自动重连恢复；客户应立即停单并停用旧裸协议凭据，**保留**本地表与在途单 |
| `HS_ET_NeedRestart` | `2` | 原会话已失效（柜台重启或跨交易日），SDK 已停止交易及自动重连；客户须在**非回调线程**销毁并重建实例（或重启进程） |

### 3.2.4. 实例状态机与完整时序

#### API 实例生命周期状态机

```mermaid
stateDiagram-v2
    [*] --> Created: NewNanoApi()
    Created --> Starting: Start()
    Starting --> Created: 启动失败回滚(非配置错误可重试)
    Starting --> Ready: OnInitReady -> 回放委托/成交 -> OnReady (Start返回0)
    Ready --> Recovering: 断线 -> OnEvent(HS_ET_TradeDisConnect)
    Recovering --> Ready: 同日重连成功 -> 补推流水 -> OnReady
    Recovering --> NeedRestart: 会话失效 -> OnEvent(HS_ET_NeedRestart)
    Ready --> Stopped: Stop()
    Recovering --> Stopped: Stop()
    NeedRestart --> Stopped: 业务线程 Stop()
    Created --> Stopped: Stop()
    Stopped --> [*]: ReleaseNanoApi()
```

#### 启动、运行与断线恢复时序图

```mermaid
sequenceDiagram
    participant App as 策略程序
    participant API as HSNanoApi
    participant Counter as Nano 柜台
    participant Spi as HSNanoSpi

    App->>API: NewNanoApi(config)
    App->>API: Start(spi, login)
    API->>Counter: 经 FENS 寻址 -> TCP 认证 + 登录 + 静态加载
    API->>Counter: 拉取当日委托与成交基线
    API-->>Spi: OnInitReady()（读取静态快照与日初昨仓）
    API-->>Spi: OnRtnOrder -> OnRtnTrade -> 失败应答
    API-->>Spi: OnReady()（首次交易就绪）
    API-->>App: Start() 返回 0
    Counter-->>Spi: OnRtnExchangeStatus()（交易所状态主推）

    Note over App,Spi: 运行期：报撤单、远程查询、实时回报

    Counter-->>Spi: 断线 -> OnEvent(HS_ET_TradeDisConnect)
    API->>Counter: 自动重连（间隔 3 秒，不重走 FENS）并校验会话锚点
    alt 同日恢复成功
        API-->>Spi: 补推 OnRtnOrder -> 增量 OnRtnTrade -> 失败应答
        API-->>Spi: OnReady()（恢复交易就绪）
        Counter-->>Spi: OnRtnExchangeStatus()（重推交易所状态）
    else 柜台重启或跨日（会话失效）
        API-->>Spi: OnEvent(HS_ET_NeedRestart)
        Note over App: 切回业务线程 Stop -> ReleaseNanoApi -> NewNanoApi -> Start
    end
```

---

## 3.3. 异常重连与重启恢复

本节说明客户端在**盘中冷启**、**网络闪断**及**柜台重启/跨日**等异常下的表现与推荐接入口径。

> **柜台运维前提**：恢复功能的正常运行要求期货公司/柜台运维侧关闭动态回报过滤开关（`900014=0`），且在日切及交易核心重启时主动断开已有 TCP 连接。

### 3.3.1. 常见异常与客户端处理

| 场景 | SDK 表现 | 客户端应执行动作 |
| --- | --- | --- |
| **客户端进程重启（盘中冷启）** | `Start()` 成功后，依次回调 `OnInitReady` → 当日委托（`OnRtnOrder`）→ 当日成交（`OnRtnTrade`）→ 失败应答 → `OnReady` | 在 `OnInitReady` 中清空本地状态并用 `GetPrePosition()` 加载日初昨仓；在随后回调中重建当日委托与持仓；收到 `OnReady` 后刷新会话号与 `OrderRef` 再开单 |
| **网络闪断（同日自动重连成功）** | 断线时回调一次 `OnEvent(HS_ET_TradeDisConnect)`，SDK 每隔 3 秒自动重连原交易地址（不重走 FENS）；成功后补推委托与增量成交，再回调 `OnReady` 并重推交易所状态 | 收到 `HS_ET_TradeDisConnect` 立即停单、停用旧裸协议凭据，**保留**本地委托、持仓和未确认在途单；用补推回报更新状态并核对在途单；收到 `OnReady` 后刷新 `OrderRef` 与裸协议凭据副本再恢复发单 |
| **柜台重启 / 跨日** | SDK 识别原会话无法延续，停止自动重连并回调一次 `OnEvent(HS_ET_NeedRestart)` | 切回业务线程执行 `Stop → ReleaseNanoApi → 清理本地状态 → NewNanoApi → Start`（严禁在 SPI 回调线程调用 `Stop`/`ReleaseNanoApi`）；重建成功前禁止交易 |
| **持续断网或柜台前置地址变更** | SDK 持续重试，不再重复触发 `HS_ET_TradeDisConnect`（单轮恢复超过 30 秒自动断开重试） | 保持停单。因自动重连沿用原交易地址，若超时未恢复或已知柜台切换前置，由业务线程按策略重建实例重新经 FENS 寻址 |

### 3.3.2. 断线期间的接口表现

从收到 `HS_ET_TradeDisConnect` 到下次 `OnReady()` 之前：

- **交易与查询**：断线瞬间已在途的 `Qry*` 同步查询立即返回 `ERROR_NOT_CONNECTED`（`27`）；断线期间新发起的 `SubmitOrder`、`CancelOrder` 和 `Qry*` 均被拒绝并返回 `ERROR_ACCOUNT_NOT_LOGGED_IN`（`23`）。
- **取号与裸协议**：`GetNextOrderRef()` 返回 `0`，`GetRawProtocolInfo()` 返回全零对象，均须等下次 `OnReady()` 后重新获取。
- **静态快照**：合约、席位、日初持仓等只读快照在同日重连期间仍可读；收到 `HS_ET_NeedRestart` 后新读入口关闭，须重建实例后再读取。

### 3.3.3. 恢复后如何正确重建委托、持仓与在途单

SDK 会自动合并去重恢复期间的补推与实时回报，并在 `OnReady()` 之前交付完成。客户按以下口径维护本地表，即可避免漏单与重复叠仓：

1. **委托表合并**：
   - 普通委托按 **`(SessionID, OrderRef)`** 幂等覆盖更新。
   - 盘中柜台重启产生的零号补单（`SessionID == 0 && OrderRef == 0`）**必须按 `(ExchangeID, OrderSysID)` 区分**，切勿仅按 `(SessionID, OrderRef)` 覆盖。
2. **持仓重建（严防重复叠仓）**：
   - `NanoOrder::TradeVolume` 是单笔委托的累计成交量，**不要再与 `OnRtnTrade::TradeVolume` 重复相加**。
   - 推荐以 `OnInitReady()` 读取的 `GetPrePosition()` 作为昨仓基准，统一按 `OnRtnTrade` 累加当日持仓（SDK 已对成交跨重连去重）；需要核对时可在 `OnReady()` 后于非回调线程低频调用 `QryPosition()`。
3. **断线前在途单核对**：
   - `SubmitOrder()` / `CancelOrder()` 返回 `0` 后随即断线，报文可能未送达柜台，也可能已被柜台受理。
   - 重连收到 `OnReady()` 后，若断线前发出的 `(SessionID, OrderRef)` 未出现在补推委托或失败应答中，说明柜台未确认该笔报单，应将其标记为未落单并释放本地冻结；在途撤单以原委托最新 `OrderStatus` 为准。
4. **`OrderRef` 水位延续**：
   - 同日重连不会回退 `OrderRef`。建议采用“二选一”取号方式：要么每笔单统一调用 `GetNextOrderRef()`；要么在 `OnReady()` 取一次基准后全程自主递增（SDK 在 `SubmitOrder` 时会自动追踪客户已用过的 `OrderRef` 水位）。

### 3.3.4. 恢复范围与注意事项

- **自动恢复范围**：当前交易日账号可见的普通期货（含单腿及套利合约）委托与成交，以及日初昨仓手数。
- **不自动恢复、须客户自行维护的项目**：
  - **风控计数与冷启错误记录**：历史撤拒次数、废单次数、信息量等风控计数，以及冷启前的历史非零 `ErrorID`、撤拒事件和未落单的在途单，须由客户端本地持久化。
  - **特殊业务**：昨仓成本、昨结算价、逐笔盈亏、期权行权、组合/拆组合、管理员调仓及 TAS 成交不在恢复范围内。
- **流模式选择**：单策略独占账号且当日不换绑会话时可用私有流（`1–12`）；多进程/多会话共用账号时，负责全账户恢复或统一风控的实例应使用全量流（`13–24`）。
- **空账户柜台重启盲区提示**：若断线前账号当日无任何报单与成交，柜台重启后可能不会触发 `HS_ET_NeedRestart`；涉及关键运维切换时请结合外部监控告警主动重启策略。

### 3.3.5. 客户端恢复接入骨架

```cpp
class RecoverySpi : public HSNanoSpi
{
public:
    HSNanoApi *api{nullptr};
    std::atomic<bool> tradable{false};
    std::atomic<bool> needRestart{false};
    int sessionId{0};
    NanoRef nextOrderRef{0}; // 若采用“自主递增”方式使用；若每次调 GetNextOrderRef() 则无需维护

    void OnInitReady() override
    {
        // 仅首启或重建实例后触发一次：清空本地状态并加载昨仓基准
        ResetLocalTables();
        ResultSet<NanoPrePosition> *pre = api->GetPrePosition();
        if (pre != nullptr && pre->ErrorID() == 0)
            InitYdPositions(pre);
    }

    void OnRtnOrder(const NanoOrder *order) override
    {
        if (order == nullptr) return;
        // 回调指针仅在本次回调内有效，按值拷贝入表；
        // 普通单按 (SessionID, OrderRef) 覆盖更新；零号补单按 (ExchangeID, OrderSysID) 区分
        UpsertOrder(*order);
    }

    void OnRtnTrade(const NanoTrade *trade) override
    {
        if (trade == nullptr) return;
        // SDK 已跨重连去重，直接按成交明细更新成交表和持仓
        ApplyTradeToPosition(*trade);
    }

    void OnEvent(int eventType) override
    {
        tradable.store(false);
        InvalidateRawProtocolCopy();
        if (eventType == HS_ET_NeedRestart)
        {
            // 严禁在回调线程调用 Stop / ReleaseNanoApi，通知业务线程重建
            needRestart.store(true);
            NotifyBizThreadToRebuild();
        }
    }

    void OnReady() override
    {
        // 首启及每次同日重连完成后触发
        sessionId = api->GetSessionID();
        NanoRef ref = api->GetNextOrderRef();
        if (ref > nextOrderRef) nextOrderRef = ref;
        RefreshRawProtocolCopy(api->GetRawProtocolInfo()); // 裸协议用户须在此按值复制
        ReconcileUnconfirmedOrders();                      // 核对断线前未确认的在途单
        tradable.store(true);
    }
};

// 业务主线程检测到 needRestart == true 后执行重建：
// api->Stop();
// if (ReleaseNanoApi(api) != ERROR_STOP_IN_CALLBACK) api = nullptr;
// ResetLocalTables();
// api = NewNanoApi("./HSNanoConfig.ini");
// api->Start(&spi, &login);
```

---

## 3.4. 停止与销毁

```cpp
virtual int Stop() = 0;
```

```cpp
// 退出前须确保所有业务线程已停止调用该实例接口
api->Stop();
const int err = ReleaseNanoApi(api);
if (err != ERROR_STOP_IN_CALLBACK)
    api = nullptr;
```

| 接口 | 行为与约束 |
| --- | --- |
| `Stop()` | 支持重复调用，已停止时返回 `0`。在 SPI 回调线程调用返回 `ERROR_STOP_IN_CALLBACK`（`4`）且实例保持原状。其他非 `0` 返回值表示停止过程出错（内部资源可能部分停止）。**停止后的实例不可再次 `Start()`**，须释放后重建。 |
| `ReleaseNanoApi(api)` | 传入 `nullptr` 返回 `0`。禁止在 SPI 回调线程调用；若误调用返回 `ERROR_STOP_IN_CALLBACK`（`4`），实例未销毁，须保留指针并在非回调线程重新释放。其余返回值均表示非空实例已销毁，应立即将指针置为 `nullptr`。切勿自行 `delete`。 |

---

# 4. 静态信息查询

nanoapi2.0 在 `Start()` 阶段一次性从柜台加载合约、保证金率、手续费率、席位及日初昨仓快照并托管在本地内存。自 `OnInitReady()` 起即可零网络开销读取，同日重连期间快照保持不变，已取得指针保持有效直至 `ReleaseNanoApi()`。

> **释放约定**：本章所有 `Get*()` 接口返回的快照与 `ResultSet` 均由 API 内部托管，调用方无需手动释放（调用 `Release()` 为安全空操作，详见 [10.1](#101-resultset-使用约定)）。

## 4.1. 合约维度静态信息（`NanoInstrumentInfo`）

```cpp
// 按合约代码获取单个合约静态信息；nullptr、空串、未找到或未就绪均返回 nullptr。
virtual const NanoInstrumentInfo *GetInstrumentInfoByID(const char *instrumentID) = 0;

// 获取全部合约静态信息快照。
virtual ResultSet<NanoInstrumentInfo> *GetInstrumentInfo() = 0;
```

`NanoInstrumentInfo` 聚合了合约要素、三类投保保证金率及手续费率：

```cpp
constexpr int MAX_HEDGE_TYPE = 3;

struct NanoInstrumentInfo
{
    const NanoInstrument *Instrument;
    const NanoMargin *Margin[MAX_HEDGE_TYPE]; // [0]投机 [1]套保 [2]套利
    const NanoCommission *Commission;
};
```

> **判空提示**：`Instrument`、`Margin[i]`、`Commission` 子指针均可能缺失，访问前请先判空。

### 4.1.1. `NanoInstrument`（合约信息）

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `ProductID` | `NanoProductID`（`char[5]`） | 品种代码 |
| `ProductType` | `char` | 产品类型（见 [10.3.8](#1038-产品类型)） |
| `MaxMarketOrderVolume` | `int` | 市价单最大报单量 |
| `MinMarketOrderVolume` | `int` | 市价单最小报单量 |
| `MaxLimitOrderVolume` | `int` | 限价单最大报单量 |
| `MinLimitOrderVolume` | `int` | 限价单最小报单量 |
| `VolumeMultiple` | `int` | 合约乘数 |
| `PriceTick` | `double` | 最小变动价位 |
| `UnderlyingInstrID` | `NanoInstrumentID`（`char[23]`） | 期权对应的标的合约代码 |
| `ExercisePrice` | `double` | 期权行权价 |
| `OptionsType` | `char` | 期权类型（见 [10.3.11](#10311-期权类型)；当前期货业务场景预留） |
| `TradingFlag` | `char` | 申报标志（见 [10.3.7](#1037-申报标志)） |
| `MarketDate` | `int` | 上市日（`YYYYMMDD`） |
| `ExpireDate` | `int` | 到期日（`YYYYMMDD`） |
| `BeginExerciseDate` | `int` | 行权开始日期（`YYYYMMDD`） |
| `EndExerciseDate` | `int` | 行权截止日期（`YYYYMMDD`） |
| `BeginDeliveryDate` | `int` | 开始交割日（`YYYYMMDD`） |
| `EndDeliveryDate` | `int` | 结束交割日（`YYYYMMDD`） |
| `CombType` | `char` | 组合类型（见 [10.3.9](#1039-组合类型)） |
| `UpperLimitPrice` | `double` | 涨停板价 |
| `LowerLimitPrice` | `double` | 跌停板价 |

### 4.1.2. `NanoMargin`（保证金信息）

按投保类型挂在 `NanoInstrumentInfo::Margin[3]` 上，`[0]` 投机、`[1]` 套保、`[2]` 套利。

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `UnderlyingInstrID` | `NanoInstrumentID`（`char[23]`） | 期权标的合约代码 |
| `HedgeType` | `char` | 投机/套保/套利类型（见 [10.3.6](#1036-投机套保套利类型)） |
| `LongMarginRatio` | `double` | 多头按金额保证金率（比例小数） |
| `LongMargin` | `double` | 多头按手固定保证金（元/手） |
| `ShortMarginRatio` | `double` | 空头按金额保证金率（比例小数） |
| `ShortMargin` | `double` | 空头按手固定保证金（元/手） |

### 4.1.3. `NanoCommission`（手续费信息）

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `ProductType` | `char` | 产品类型（见 [10.3.8](#1038-产品类型)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `UnderlyingInstrID` | `NanoInstrumentID`（`char[23]`） | 期权标的合约代码 |
| `LongOpenCommissionRatio` | `double` | 多头开仓手续费率（按金额比例） |
| `LongOpenCommission` | `double` | 多头开仓固定手续费（元/手） |
| `LongCloseCommissionRatio` | `double` | 多头平仓/平昨手续费率 |
| `LongCloseCommission` | `double` | 多头平仓/平昨固定手续费 |
| `LongCloseTodayCommissionRatio` | `double` | 多头平今手续费率 |
| `LongCloseTodayCommission` | `double` | 多头平今固定手续费 |
| `ShortOpenCommissionRatio` | `double` | 空头开仓手续费率 |
| `ShortOpenCommission` | `double` | 空头开仓固定手续费 |
| `ShortCloseCommissionRatio` | `double` | 空头平仓/平昨手续费率 |
| `ShortCloseCommission` | `double` | 空头平仓/平昨固定手续费 |
| `ShortCloseTodayCommissionRatio` | `double` | 空头平今手续费率 |
| `ShortCloseTodayCommission` | `double` | 空头平今固定手续费 |
| `ExerciseCommissionRatio` | `double` | 行权手续费率 |
| `ExerciseCommission` | `double` | 行权固定手续费 |

## 4.2. 席位静态信息（`GetSeatInfo`）

```cpp
virtual ResultSet<NanoSeatInfo> *GetSeatInfo() = 0;
```

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `SeatIndex` | `int` | 席位索引，可直接填入 `NanoSubmitOrder` / `NanoCancelOrder`（用法见 [7.5](#75-席位管理与指定席位报撤单)） |
| `SeatID` | `NanoSeatID`（`char[17]`） | 席位号 |
| `FrontAddress` | `NanoAddress`（`char[64]`） | 对应交易所前置地址 |

## 4.3. 日初静态持仓（`GetPrePosition`）

```cpp
virtual ResultSet<NanoPrePosition> *GetPrePosition() = 0;
```

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `Direction` | `int` | 买卖方向（见 [10.3.2](#1032-买卖方向)） |
| `HedgeType` | `char` | 投机/套保/套利类型（见 [10.3.6](#1036-投机套保套利类型)） |
| `YdPositionVolume` | `int` | 上日结转持仓手数（仅返回 `YdPositionVolume > 0` 的记录） |

- 推荐在 `OnInitReady()` 中调用以初始化昨仓基准，再按 `OnRtnTrade` 顺序叠加当日开平仓。
- 无昨仓时返回 `ErrorID() == 0 && Count() == 0` 的空成功结果集；未发布或关闭读取时返回错误结果集。
- 仅用于日初昨仓手数与普通当日持仓数量重建；昨仓成本、昨结算价、逐笔盈亏、期权行权、组合/拆组合、管理员调仓及 TAS 成交不在恢复范围内。

---

# 5. 资金

为便于经纪商配置并保持与主席一致，Nano 柜台直接从 CTP 主席系统日初上场文件（perf 文件）转换加载上日余额、日初持仓、保证金率、手续费率及部分风控参数。

> **分资金说明**：`QryFund()` 返回的资金权益为按期货公司在柜台管理端配置的**分资金比例**折算后的最终结果。管理端资金红冲蓝补不参与分资金比例，CTP 风控出入金参与分资金比例。

## 5.1. 资金查询（`QryFund`）

```cpp
// 远程同步查询资金；无请求参数，须在非回调线程调用。
virtual ResultSet<NanoFund> *QryFund() = 0;
```

```cpp
if (auto *result = api->QryFund())
{
    if (result->ErrorID() == 0)
    {
        for (int i = 0; i < result->Count(); ++i)
        {
            const NanoFund *fund = result->Get(i);
            // 读取资金字段
        }
    }
    result->Release(); // 无论成功或失败，非空结果均须调用 Release()
}
```

### `NanoFund` 字段定义

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `YdBalance` | `double` | 上日余额 |
| `YdPositionMargin` | `double` | 上日持仓保证金 |
| `YdFundEquity` | `double` | 上日资金权益 |
| `FundEquity` | `double` | 当日资金权益 |
| `OptionsMarketValue` | `double` | 期权市值 |
| `Equity` | `double` | 总权益（市值权益） |
| `AvailableBalance` | `double` | 可用资金 |
| `WithdrawBalance` | `double` | 可取资金 |
| `Margin` | `double` | 持仓保证金 |
| `FrozenMargin` | `double` | 冻结保证金 |
| `ExerciseFrozenMargin` | `double` | 行权冻结保证金 |
| `RiskDegree` | `double` | 风险度 |
| `Premium` | `double` | 权利金 |
| `FrozenPremium` | `double` | 冻结权利金 |
| `Commission` | `double` | 手续费 |
| `FrozenCommission` | `double` | 冻结手续费 |
| `CloseProfit` | `double` | 平仓浮动盈亏 |
| `PositionProfit` | `double` | 持仓浮动盈亏 |
| `CloseProfitByDate` | `double` | 平仓盯市盈亏 |
| `PositionProfitByDate` | `double` | 持仓盯市盈亏 |
| `Deposit` | `double` | 当日转入金额（入金） |
| `Withdraw` | `double` | 当日转出金额（出金） |
| `RealRiskDegree` | `double` | 实时风险度 |

## 5.2. 权益计算口径

### 5.2.1. 上日余额

- **上日资金权益** = 昨权益
- **上日持仓保证金** = 昨持仓保证金 + 昨交割保证金
- **上日余额** = 上日资金权益 + 货币质入金额 − 货币质出金额 − 信用额度 − 冻结资金 + 解冻资金 − 上日持仓保证金

其中资金权益、货币质入/质出金额、信用额度、冻结/解冻资金直接取自日初数据源；上日持仓保证金依据持仓明细计算。

### 5.2.2. 当前余额与动静态权益

- **当前余额** = 上日余额 + 入金 − 出金
- **仓单质押资金** = 上日仓单质押资金
- **静态权益** = 当前余额 + 上日持仓保证金 + 仓单质押资金 + 外币质押资金
- **动态权益** = 收取权利金 − 支出权利金 − 成交手续费 + 平仓盯市盈亏 + 持仓盯市盈亏
- **资金权益** = 静态权益 + 动态权益
- **总权益（市值权益）** = 资金权益 + 期权市值

## 5.3. 可用资金与可取资金

### 5.3.1. 可用资金

- **净保证金** = 持仓保证金 + SPBM 保证金 + 冻结保证金 + 行权冻结保证金 − 上日持仓保证金
- **净权利金** = 收取权利金 − 支出权利金 − 冻结权利金
- **净手续费** = 成交手续费 + 冻结手续费
- **盯市盈亏** = 平仓盯市盈亏 + min(持仓盯市盈亏, 0)（持仓亏损扣减，持仓盈利不计入可用）
- **可用资金** = 当前余额 − 净保证金 + 净权利金 − 净手续费 + 盯市盈亏 − 期权动态保证金差额 + 仓单质押资金 + 盘后释放资金 − 差额风险冻结额（盈利换汇）

> 说明：使用人民币交易时，差额风险冻结额（盈利换汇）默认为 `0`。

### 5.3.2. 可取资金

```text
可取资金 = 人民币当前余额 - 人民币冻结资金 + 上日持仓保证金 + 收取权利金
        + min(仓单质押资金 + 外币质押资金 - 持仓动态保证金 - 委托保证金
              - 支出权利金 - 委托权利金 - 成交费用 - 委托费用
              - 平仓盯市亏损 - 持仓盯市亏损 - 仓单质押/保证金配比, 0)
        - 应换汇额度 - 差额风险冻结额度（盈利换汇）
```

> 说明：使用人民币交易时，应换汇额度与差额风险冻结额度（盈利换汇）默认为 `0`。

## 5.4. 手续费计算口径

报单手续费在报单成功后收取，成交手续费在成交时收取：

- **开仓委托手续费** = 开仓手数 × (开仓委托手续费率 × 委托价格 × 合约乘数 + 开仓委托每手固定手续费)
- **平今仓委托手续费** = 平今仓手数 × (平今仓委托手续费率 × 委托价格 × 合约乘数 + 平今仓委托每手固定手续费)
- **平昨仓委托手续费** = 平昨仓手数 × (平昨仓委托手续费率 × 委托价格 × 合约乘数 + 平昨仓委托每手固定手续费)
- **开仓成交手续费** = 开仓手数 × (开仓成交手续费率 × 成交价格 × 合约乘数 + 开仓成交每手固定手续费)
- **平今仓成交手续费** = 平今仓手数 × (平今仓成交手续费率 × 成交价格 × 合约乘数 + 平今仓成交每手固定手续费)
- **平昨仓成交手续费** = 平昨仓手数 × (平昨仓成交手续费率 × 成交价格 × 合约乘数 + 平昨仓成交每手固定手续费)

总手续费为上述各项累计之和：

$$\text{手续费} = \sum \text{开仓委托手续费} + \sum \text{平今仓委托手续费} + \sum \text{平昨仓委托手续费} + \sum \text{开仓成交手续费} + \sum \text{平今仓成交手续费} + \sum \text{平昨仓成交手续费}$$

---

# 6. 持仓与保证金

## 6.1. 持仓结构与交易所平仓差异

不同期货交易所在今昨仓管理上存在差异：

| 交易所 | 今昨仓区分规则 | `SubmitOrder` 平仓指令说明 |
| --- | --- | --- |
| **上期所（SHFE）、能源中心（INE）** | 严格区分今仓与昨仓，具备独立平今/平昨指令 | `HS_OF_Close`（`1`）表示**平昨仓**，`HS_OF_CloseToday`（`2`）表示**平今仓** |
| **大商所（DCE）、郑商所（CZCE）、中金所（CFFEX）、广期所（GFEX）** | 不严格区分今昨仓（仅在平今手续费等局部业务有区分） | 统一使用 `HS_OF_Close`（`1`）平仓；对单腿普通合约传入 `HS_OF_CloseToday`（`2`）时，API 本地自动转换为 `HS_OF_Close`（`1`） |

在 Nano 柜台数据结构中，同一合约、同一方向、同一投保属性合并为**一条 `NanoPosition` 汇总记录**，并通过 `YdPositionVolume`、`PositionVolume`、`TodayPositionVolume` 等字段同时呈现昨仓、总仓与今仓（日初昨仓静态快照见 [4.3](#43-日初静态持仓getpreposition)）。

## 6.2. 持仓查询（`QryPosition`）

```cpp
// 远程同步查询持仓；positionFilter 为 nullptr 时查询全部，须在非回调线程调用。
virtual ResultSet<NanoPosition> *QryPosition(const NanoQryPosition *positionFilter) = 0;
```

### 过滤条件（`NanoQryPosition`）

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)）；`0` 表示查询全部交易所 |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码；空字符串表示不按合约过滤 |

过滤行为规则：
- `positionFilter == nullptr`，或 `ExchangeID == 0` 且 `InstrumentID` 为空：查询账号下全部持仓。
- 仅填 `ExchangeID`：查询该交易所全部持仓；非法 `ExchangeID` 返回 `ERROR_EXCHANGE_INVALID`（`11`）。
- 仅填 `InstrumentID`：API 自动从本地静态快照补全 `ExchangeID`；合约不存在返回 `ERROR_INSTRUMENT_INVALID`（`10`）。
- 两者均有效：返回该合约下不同方向与投保属性的多条汇总持仓。

> **性能提示**：`QryPosition()` 为柜台远程汇总查询，存在一定性能损耗，**交易时段请低频调用**，盘中实时持仓推荐通过 `OnInitReady` + `GetPrePosition()` + `OnRtnTrade` 本地维护。

### 应答结构（`NanoPosition`）

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `Direction` | `int` | 持仓买卖方向（见 [10.3.2](#1032-买卖方向)） |
| `HedgeType` | `char` | 投机/套保/套利类型（见 [10.3.6](#1036-投机套保套利类型)） |
| `YdPositionVolume` | `int` | 上日结转持仓数量（交易日内不变） |
| `PositionVolume` | `int` | 当前总持仓数量 |
| `TodayPositionVolume` | `int` | 今日持仓数量 |
| `AvailablePositionVolume` | `int` | 总可用持仓数量 |
| `TodayAvailablePositionVolume` | `int` | 今日可用持仓数量（不超过 `AvailablePositionVolume`） |
| `PositionMargin` | `double` | 持仓保证金 |
| `Premium` | `double` | 权利金 |
| `Commission` | `double` | 手续费（应答中含成交手续费 + 冻结手续费） |
| `OpenFrozenVolume` | `int` | 开仓冻结数量 |
| `CloseFrozenVolume` | `int` | 平仓冻结数量 |
| `CombVolume` | `int` | 组合持仓数量 |
| `ExerciseFrozenVolume` | `int` | 行权冻结数量 |
| `FrozenMargin` | `double` | 冻结保证金 |
| `ExerciseFrozenMargin` | `double` | 行权冻结保证金 |
| `FrozenPremium` | `double` | 冻结权利金 |
| `FrozenCommission` | `double` | 冻结手续费 |
| `OpenVolume` | `int` | 当日累计开仓量 |
| `CloseVolume` | `int` | 当日累计平仓量 |
| `OpenBalance` | `double` | 开仓金额 |
| `CloseBalance` | `double` | 平仓金额 |
| `OpenCost` | `double` | 开仓成本 |
| `PositionCost` | `double` | 持仓成本 |
| `PositionProfit` | `double` | 持仓盈亏 |
| `CloseProfit` | `double` | 平仓盈亏 |
| `OptionsMarketValue` | `double` | 期权市值（非期权为 `0`） |
| `UnderlyingInstrID` | `NanoInstrumentID`（`char[23]`） | 期权标的合约代码 |
| `TASPositionVolume` | `int` | TAS 持仓数量 |

### 关键应答字段口径解析

- **上日持仓数量（`YdPositionVolume`）**：期初为各明细「上日结转数量 ÷ 合约乘数」之和，盘中不随开平仓变动。
- **持仓数量（`PositionVolume`）**：盘中随开仓成交增加、随平仓成交减少。
- **今日持仓数量（`TodayPositionVolume`）**：期初为 `0`，随开仓成交增加，随平今/平仓成交减少。
- **平仓冻结数量（`CloseFrozenVolume`）** = `PositionVolume - AvailablePositionVolume - ExerciseFrozenVolume`。
- **开仓冻结数量（`OpenFrozenVolume`）** = 开仓挂单冻结手数 + 套利开仓冻结手数。
- **手续费（`Commission`）**：挂单冻结、成交/撤单解冻；应答返回值为 **手续费 + 冻结手续费**。
- **冻结保证金（`FrozenMargin`）** = 单腿冻结保证金 + 组合冻结保证金 + 行权冻结保证金。
- **持仓保证金（`PositionMargin`）**：期货为 **单腿持仓保证金 + 组合保证金**；期权为 **期权持仓保证金 + 组合保证金**。
- **期权市值（`OptionsMarketValue`）** = 市值计算价 × 持仓数量 × 合约乘数；市值计算价依次按 **结算价 > 最新价 > 昨结算价 > 挂牌基准价** 取首个有效值。

## 6.3. 保证金计算与优惠

Nano 柜台按合约、买卖方向、投保类型维度维护保证金。合约级保证金率通过 `NanoMargin`（见 [4.1.2](#412-nanomargin保证金信息)）获取，`QryPosition()` 返回的 `PositionMargin` 为柜台当前维护结果。

### 6.3.1. 期货保证金

- **每手保证金** = 计算价 × 合约乘数 × 保证金率 + 单位数量固定保证金
- **持仓保证金** = 每手保证金 × 持仓数量

多头取买方向保证金率，空头取卖方向保证金率。计算价规则：**昨仓取昨结算价，委托冻结取委托价，当日成交取成交价**。

### 6.3.2. 保证金优惠

保证金优惠仅改变实际占用金额，不改变原始持仓手数：

1. **单向大边保证金**：
   - **实际占用保证金** = `max(买方向保证金 + 买方向冻结保证金, 卖方向保证金 + 卖方向冻结保证金)`
   - 柜台在报单、成交、撤单、平仓时自动重算大边优惠。
   - 等额时的优惠方向：郑商所、上期所、能源中心按买方为大边；中金所按卖方为大边。
2. **组合保证金**：
   - 套利或组合时，柜台释放参与组合的单腿保证金并按组合策略重算。

| 组合类型 | 简化计算方式 |
| --- | --- |
| 期货锁仓、跨期、跨品种 | 大商所/广期所取两腿保证金较大值，账号组合优惠开启时再乘组合系数 `X`（`X` 无效按 `1`）；其他交易所锁仓、跨期取两腿较大值，跨品种取两腿较大值 × 安全保障系数 |

> 说明：上述保证金计算说明以期货为主；期权具体保证金与组合规则以交易所及柜台实际配置为准。

## 6.4. 持仓盈亏与平仓盈亏

### 6.4.1. 持仓盯市盈亏

- **多头** = `(最新价 - 昨结算价) × 昨仓数量 × 合约乘数 + (最新价 × 今仓数量 × 合约乘数 - 今仓持仓成本)`
- **空头** = `(昨结算价 - 最新价) × 昨仓数量 × 合约乘数 + (今仓持仓成本 - 最新价 × 今仓数量 × 合约乘数)`

其中，今仓持仓成本为当日开仓成交形成的成本汇总。

### 6.4.2. 持仓浮动盈亏

- **多头** = `最新价 × 持仓数量 × 合约乘数 - 持仓开仓成本`
- **空头** = `持仓开仓成本 - 最新价 × 持仓数量 × 合约乘数`

### 6.4.3. 平仓盯市盈亏

- **平昨多** = `(平仓价 - 昨结算价) × 平仓数量 × 合约乘数`
- **平昨空** = `(昨结算价 - 平仓价) × 平仓数量 × 合约乘数`
- **平今多** = `(平仓价 - 开仓价) × 平仓数量 × 合约乘数`
- **平今空** = `(开仓价 - 平仓价) × 平仓数量 × 合约乘数`

### 6.4.4. 平仓浮动盈亏

- **平多** = `(平仓价 - 开仓价) × 平仓数量 × 合约乘数`
- **平空** = `(开仓价 - 平仓价) × 平仓数量 × 合约乘数`

---

# 7. 交易

## 7.1. 支持的业务与异步调用约定

### 7.1.1. 支持的业务

| 业务类别 | 说明 |
| --- | --- |
| **普通期货报撤单（单腿与套利合约）** | 支持上期所、能源中心的普通期货单腿合约及套利合约报撤单，通过 `SubmitOrder` / `CancelOrder` 发起；单腿支持开仓/平昨/平今（`OffsetFlag` `0–2`），套利合约支持双腿开平组合（`OffsetFlag` `0–8`）；**投机套保属性固定为投机（`HS_HT_Speculation`）** |
| **裸协议极速报撤单** | 须经纪商授权；通过 `GetRawProtocolInfo()` 获取凭据后自组 EFVI UDP 报文（见 [第 8 章](#8-裸协议efvi-udp-自组包)） |
| **远程同步查询** | `QryFund`、`QryPosition`、`QryOrder`、`QryTrade`（均返回账户全量数据） |

### 7.1.2. 异步调用核心约定

所有交易接口必须在收到 `OnReady()` 后调用，且均为**异步非阻塞**发送：

> **重要调用约定**：
> 1. `SubmitOrder()` / `CancelOrder()` 返回 `0` **仅表示请求报文已发出，不代表报单或撤单成功**。
> 2. 同步返回非 `0` 表示在本地校验或发送阶段即失败，**不会再产生任何异步回调**。
> 3. 柜台拒单通过 `OnRspFailedSubmitOrder` 返回；柜台拒撤通过 `OnRspFailedCancelOrder` 返回；柜台接受撤单时不单独触发应答回调。
> 4. 正常报单状态变更、交易所废单及撤单成功均通过原报单的 `OnRtnOrder` 主推确认；成交通过 `OnRtnTrade` 主推。
> 5. SDK 不提供错误号转文本函数，请对照 [10.4 分类错误码表](#104-错误号与分类错误码表) 与 `HSNanoError.h` 常量定位。

---

## 7.2. 报单（`SubmitOrder`）

### 7.2.1. 报单请求

```cpp
// 提交报单；submit 和 instrumentInfo 不能为空，返回 0 仅表示请求已发出。
virtual int SubmitOrder(const NanoSubmitOrder *submit,
                        const NanoInstrumentInfo *instrumentInfo) = 0;
```

#### `NanoSubmitOrder` 字段定义

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `Direction` | `int` | 买卖方向（见 [10.3.2](#1032-买卖方向)） |
| `OffsetFlag` | `int` | 开平标志（见 [10.3.3](#1033-开平标志)）；上期所/能源所 `1` 为平昨、`2` 为平今，其他交易所单腿传 `2` 自动转 `1` |
| `OrderPrice` | `double` | 报单价格；须为有限数值且满足涨跌停与 `PriceTick` 整数倍 |
| `OrderVolume` | `int` | 报单数量；须大于 `0`，且满足合约 `Min/MaxLimitOrderVolume` 或 `Min/MaxMarketOrderVolume` 及最小量整数倍要求 |
| `OrderCommand` | `int` | 报单指令（见 [10.3.4](#1034-报单指令)）；实际可用指令范围以目标交易所及柜台配置为准 |
| `OrderRef` | `NanoRef`（`long long`） | 报单引用，有效范围 `1..0x1FFFFF`，当前会话内唯一（见 [7.6](#76-运行期标识取号与报单引用规则)） |
| `SeatIndex` | `int` | 席位索引：`0` 轮询选席位，正数指定席位（见 [7.5](#75-席位管理与指定席位报撤单)） |

**本地校验与调用要点**：

- `NanoSubmitOrder` 不包含 `HedgeType` 字段，报单投保属性固定为投机（`HS_HT_Speculation`）。
- 交易前通过 `GetInstrumentInfoByID()` 缓存目标合约的 `NanoInstrumentInfo*` 指针并直接传入 `SubmitOrder()`，避免热路径反复查找。
- 本地校验拦截规则（同步返回非 `0`，不发往柜台）：
  - `submit == nullptr` 或 `instrumentInfo == nullptr` → `ERROR_NULL_REQUEST`（`5`）
  - `instrumentInfo->Instrument == nullptr`、`ExchangeID <= 0` 或 `InstrumentID` 为空 → `ERROR_INSTRUMENT_INVALID`（`10`）
  - 非法 `Direction` → `ERROR_DIRECTION_INVALID`（`6`）；非法 `OffsetFlag` → `ERROR_OFFSET_FLAG_INVALID`（`7`）；非法 `OrderCommand` → `ERROR_ORDER_COMMAND_INVALID`（`8`）
  - `OrderVolume <= 0` → `ERROR_ORDER_VOLUME_INVALID`（`25`）；`SeatIndex < 0` → `ERROR_SEAT_INDEX_INVALID`（`9`）
  - `OrderPrice` 为 `NaN` 或 `±Inf` → `ERROR_PRICE_ERR`（`1119`）；有限价格原样发送，涨跌停与 `PriceTick` 由柜台校验

```cpp
const NanoInstrumentInfo *info = api->GetInstrumentInfoByID("cu2608");
if (info != nullptr && info->Instrument != nullptr)
{
    NanoSubmitOrder req{};
    req.Direction = HS_DC_Buy;
    req.OffsetFlag = HS_OF_Open;
    req.OrderPrice = info->Instrument->LowerLimitPrice;
    req.OrderVolume = 1;
    req.OrderCommand = HS_CT_Limit;
    req.OrderRef = api->GetNextOrderRef();
    req.SeatIndex = 0;

    const int err = api->SubmitOrder(&req, info);
    if (err != SDK_OK)
    {
        // 本地校验或发送失败，不会收到异步回报
    }
}
```

### 7.2.2. 报单回报与状态机（`OnRtnOrder`）

```cpp
virtual void OnRtnOrder(const NanoOrder *order) {}
```

当柜台受理、交易所已报、部分成交、撤单待确认、全部成交、撤单完成或交易所废单时，SDK 通过 `OnRtnOrder` 主动推送最新报单快照。

#### 报单状态机

下图展示主干流转路径（**蓝色矩形**为非终态，**灰色胶囊粗框**为终态）；完整跳态与并发成交转移关系见下表：

```mermaid
flowchart LR
    S1["'1' 待报"]
    S2["'2' 已报"]
    S7["'7' 部成"]
    S3["'3' 已报待撤"]
    S4["'4' 部成待撤"]

    S8(["'8' 已成"])
    S5(["'5' 部撤"])
    S6(["'6' 已撤"])
    S9(["'9' 废单"])

    S1 --> S2
    S1 --> S9

    S2 --> S8
    S2 --> S7
    S2 --> S3

    S7 --> S8
    S7 --> S4

    S4 --> S5
    S3 --> S6

    classDef active fill:#EFF6FF,stroke:#3B82F6,stroke-width:1.5px,color:#1E3A8A
    classDef terminal fill:#F1F5F9,stroke:#475569,stroke-width:2px,color:#0F172A

    class S1,S2,S7,S3,S4 active
    class S8,S5,S6,S9 terminal
```

| 状态 | 阶段 | 常见后续状态 | 说明 / 跳态提示 |
| --- | --- | --- | --- |
| `'1'` 待报 | 柜台接受 | `'2'`、`'9'` | 柜台已受理等待交易所确认；交易所接受转 `'2'`（已报），拒绝转 `'9'`（废单），不会直接跳至其他状态 |
| `'2'` 已报 | 挂单在途 | `'3'`、`'6'`、`'7'`、`'8'` | 交易所已受理，允许撤单；FAK/FOK 或入队即全成时可能跳过 `'3'`/`'7'` 直达终态 |
| `'7'` 部成 | 挂单在途 | `'4'`、`'5'`、`'7'`、`'8'` | 可多次收到 `'7'`（`TradeVolume` 累加），剩余手数允许撤单 |
| `'3'` 已报待撤 | 撤单在途 | `'6'`（成交竞态：`'5'`、`'8'`） | 撤单指令到达交易所前若已成交，可能转为 `'5'` 或 `'8'` |
| `'4'` 部成待撤 | 撤单在途 | `'5'`（成交竞态：`'8'`） | 剩余手数若在撤单生效前全成，直接转为 `'8'` |
| `'8'` 已成 / `'5'` 部撤 / `'6'` 已撤 / `'9'` 废单 | **终态** | 无 | 委托生命周期结束，不再变化 |

> **策略开发注意**：
> - **切勿假设中间状态数量**：策略状态机必须兼容从 `'2'`（已报）跳过 `'3'`/`'4'`（待撤）或 `'7'`（部成）直达终态的场景。
> - **指针生命周期**：`order` 仅在本次回调执行期间有效，需留存时必须按值拷贝。

#### `NanoOrder` 字段定义

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `OrderSysID` | `NanoOrderSysID`（`long long`） | 主场单号（交易所报单编号）；`0` 表示尚无可用单号，不可作唯一标识 |
| `SessionID` | `int` | 柜台分配的交易会话号 |
| `OrderRef` | `NanoRef`（`long long`） | 报单引用 |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `Direction` | `int` | 买卖方向（见 [10.3.2](#1032-买卖方向)） |
| `OffsetFlag` | `int` | 开平标志（见 [10.3.3](#1033-开平标志)） |
| `HedgeType` | `char` | 投机/套保/套利类型（见 [10.3.6](#1036-投机套保套利类型)） |
| `OrderPrice` | `double` | 报单价格 |
| `OrderVolume` | `int` | 原始报单手数 |
| `OrderStatus` | `char` | 报单状态（见 [10.3.5](#1035-报单状态)） |
| `TradeVolume` | `int` | 该笔报单**累计**成交手数（勿与 `OnRtnTrade::TradeVolume` 重复相加） |
| `CancelVolume` | `int` | 撤单手数 |
| `TradePrice` | `double` | 成交价格 |
| `InsertDate` | `int` | 报单日期，整数 `YYYYMMDD`（如 `20261208`） |
| `InsertTime` | `int` | 报单时间，整数 `HHMMSS`（如 09:30:05 记为 `93005`，夜盘 00:05:10 记为 `510`） |
| `ReportTime` | `int` | 申报时间，整数 `HHMMSS`（格式同上） |
| `OrderCommand` | `int` | 报单指令（见 [10.3.4](#1034-报单指令)） |
| `ExchangeAccountID` | `NanoExchangeAccountID`（`char[32]`） | 交易所交易编码 |
| `SeatIndex` | `int` | 席位索引 |
| `ErrorID` | `int` | 错误号；`0` 表示本次主推无错误，非 `0` 表示交易所废单（保留交易所原错误号，可能不在 `HSNanoError.h` 中） |

**委托匹配主键规则**：
- 普通有效会话报单：使用 **`(SessionID, OrderRef)`** 匹配，**切勿仅按 `OrderRef` 匹配跨会话回报**。
- 盘中柜台重启产生的零号补单（`SessionID == 0 && OrderRef == 0`）：使用 **`(ExchangeID, OrderSysID)`** 唯一区分。

### 7.2.3. 柜台报单失败（`OnRspFailedSubmitOrder`）

```cpp
virtual void OnRspFailedSubmitOrder(const NanoOrderError *error) {}
```

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `SessionID` | `int` | 交易会话号 |
| `OrderRef` | `NanoRef`（`long long`） | 原报单引用 |
| `ErrorID` | `int` | 非零柜台错误号（见 [10.4](#104-错误号与分类错误码表)） |

- 仅当柜台拒绝报单时触发，`ErrorID` 恒非 `0`，且**不会同时再触发 `OnRtnOrder`**。

### 7.2.4. 成交回报（`OnRtnTrade`）

```cpp
virtual void OnRtnTrade(const NanoTrade *trade) {}
```

> **次序提示**：`OnRtnTrade` 与对应报单的 `OnRtnOrder` 终态主推可能存在先后差异。客户应通过 `(SessionID, OrderRef)`（零号补单按 `(ExchangeID, OrderSysID)`）关联上下文，不要在收到终态前或未收齐成交前过早销毁本地委托上下文。

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `AccountID` | `NanoAccountID`（`char[19]`） | 资金账号 |
| `TradeID` | `NanoTradeID`（`long long`） | 成交编号；`0` 表示无可用编号，不作唯一标识 |
| `OrderSysID` | `NanoOrderSysID`（`long long`） | 主场单号；`0` 表示无可用单号 |
| `SessionID` | `int` | 交易会话号 |
| `OrderRef` | `NanoRef`（`long long`） | 报单引用 |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码 |
| `Direction` | `int` | 买卖方向（见 [10.3.2](#1032-买卖方向)） |
| `OffsetFlag` | `int` | 开平标志（见 [10.3.3](#1033-开平标志)） |
| `HedgeType` | `char` | 投机/套保/套利类型（见 [10.3.6](#1036-投机套保套利类型)） |
| `TradeVolume` | `int` | 本笔成交手数 |
| `TradePrice` | `double` | 本笔成交价格 |
| `TradeTime` | `int` | 成交时间，整数 `HHMMSS`（如 09:30:05 记为 `93005`，00:05:10 记为 `510`） |
| `CombPositionID` | `NanoCombPositionID`（`char[33]`） | 组合持仓编号 |
| `TradeCommission` | `double` | 成交手续费 |

---

## 7.3. 撤单（`CancelOrder`）

### 7.3.1. 撤单请求

```cpp
// 提交撤单；支持 (SessionID, OrderRef) 或 (ExchangeID, OrderSysID) 两种定位方式。
virtual int CancelOrder(const NanoCancelOrder *cancel) = 0;
```

#### `NanoCancelOrder` 字段定义（两组定位键至少完整填写一组）

| 字段名 | 类型 | 必填条件 | 说明 |
| --- | --- | --- | --- |
| `SessionID` | `int` | 按会话撤单必填（`> 0`） | 回报或 `GetSessionID()` 中的真实交易会话号；按主场单号撤单时可填 `0` |
| `OrderRef` | `NanoRef`（`long long`） | 按会话撤单必填（`> 0`） | 原报单引用；按主场单号撤单时填 `0` |
| `ExchangeID` | `int` | 按主场单号撤单必填（`> 0`） | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `OrderSysID` | `NanoOrderSysID`（`long long`） | 按主场单号撤单必填（`> 0`） | 主场单号 |
| `SeatIndex` | `int` | 可选（默认 `0`） | 席位索引；`0` 由柜台自动选择席位，负值返回 `ERROR_SEAT_INDEX_INVALID`（`9`） |

**校验与策略建议**：
- `cancel == nullptr` 返回 `ERROR_NULL_REQUEST`（`5`）；`SeatIndex < 0` 返回 `ERROR_SEAT_INDEX_INVALID`（`9`）；`OrderRef < 0`、`OrderSysID < 0` 或两组定位键均不完整时返回 `ERROR_IN_PARAM_ERR`（`1001`）。
- **跨会话与零号补单安全提示**：柜台允许同账号跨会话撤单。多进程共用账号时，普通策略应按 `GetSessionID()` 过滤并仅撤本会话 `(SessionID, OrderRef)` 的挂单；零号补单（`SessionID == 0 && OrderRef == 0`）仅支持按 `(ExchangeID, OrderSysID)` 撤单，须交由统一风控口或本地已落盘单号白名单处理，避免盲目自动撤单。
- **撤单超时重试**：撤单成功后通过原报单 `OnRtnOrder` 的 `HS_OS_Canceled`（`'6'`）或 `HS_OS_CanceledWithPartsTraded`（`'5'`）确认。策略不应完全依赖撤单失败回调，建议对发出撤单的委托建立超时监控，超时未收到终态变化时结合状态核对决定是否补撤。

### 7.3.2. 柜台撤单失败（`OnRspFailedCancelOrder`）

```cpp
virtual void OnRspFailedCancelOrder(const NanoCancelOrderError *error) {}
```

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `SessionID` | `int` | 原撤单请求中的会话号（未提供时为 `0`） |
| `OrderRef` | `NanoRef`（`long long`） | 原撤单请求中的报单引用（未提供时为 `0`） |
| `ExchangeID` | `int` | 原撤单请求中的交易所代码（未提供时为 `0`） |
| `OrderSysID` | `NanoOrderSysID`（`long long`） | 原撤单请求中的主场单号（未提供时为 `0`） |
| `ErrorID` | `int` | 非零错误号（常见如 `1131` 找不到原委托、`1138` 当前状态不允许撤单、`2613` 原始订单不存在、`2638` 撤单超次数） |

- 按会话和引用撤单时用 `(SessionID, OrderRef)` 关联；按主场单号撤单时用 `(ExchangeID, OrderSysID)` 关联。柜台接受撤单时不触发本回调。

---

## 7.4. 委托与成交查询（`QryOrder` / `QryTrade`）

```cpp
// 远程同步分页查询；传 nullptr 查询全部，须在非回调线程调用。
virtual ResultSet<NanoOrder> *QryOrder(const NanoQryOrder *orderFilter) = 0;
virtual ResultSet<NanoTrade> *QryTrade(const NanoQryTrade *tradeFilter) = 0;
```

### 过滤条件结构

| 结构体 | 字段名 | 类型 | 说明 |
| --- | --- | --- | --- |
| `NanoQryOrder` | `ExchangeID` | `int` | 交易所代码，`0` 表示不限制 |
| `NanoQryOrder` | `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码，空串表示不限制 |
| `NanoQryOrder` | `OrderSysID` | `NanoOrderSysID`（`long long`） | 正数按主场单号过滤，`0` 不按单号过滤，负数返回 `ERROR_IN_PARAM_ERR`（`1001`） |
| `NanoQryTrade` | `ExchangeID` | `int` | 交易所代码，`0` 表示不限制 |
| `NanoQryTrade` | `InstrumentID` | `NanoInstrumentID`（`char[23]`） | 合约代码，空串表示不限制 |

**查询规则与注意事项**：
- 仅填 `InstrumentID` 时，API 自动补全对应 `ExchangeID`（合约不存在返回 `ERROR_INSTRUMENT_INVALID=10`）；非法 `ExchangeID` 返回 `ERROR_EXCHANGE_INVALID=11`。
- **账户全量口径**：`QryOrder` 与 `QryTrade` **始终返回资金账号全量数据**（不按私有流会话过滤）。`QryOrder` 仅返回原委托最新快照，不含撤单子单及历史撤拒、废单或信息量等风控计数。
- **内存释放**：每个非空结果集（含 `ErrorID() != 0` 的错误结果）使用完毕后均须调用一次 `Release()`，释放后其元素指针立即失效。

```cpp
if (auto *orders = api->QryOrder(nullptr))
{
    if (orders->ErrorID() == 0)
    {
        for (int i = 0; i < orders->Count(); ++i)
        {
            const NanoOrder *o = orders->Get(i);
            // 多会话共用账号时，可按 o->SessionID == api->GetSessionID() 过滤本会话委托
        }
    }
    orders->Release();
}
```

---

## 7.5. 席位管理与指定席位报撤单

Nano 柜台每个交易所可配置多个报盘席位（分别对接不同交易所前置），策略可通过 `GetSeatInfo()` 获取当日可用席位列表（`ExchangeID`、`SeatIndex`、`SeatID`、`FrontAddress`），并在报单/撤单的 `SeatIndex` 字段控制选路方式：

| `SeatIndex` 取值 | 选路模式 | 说明 |
| --- | --- | --- |
| `0` | **全局轮询** | 柜台遍历可用席位自动分配（不区分投资者，全柜台统一轮询） |
| `1` ~ 柜台席位数（有效上界 `255`） | **指定席位** | 指定具体席位申报，建议直接使用 `GetSeatInfo()` 返回的 `SeatIndex`；无效索引由柜台拒单，API 本地仅拒绝 `< 0`（返回 `ERROR_SEAT_INDEX_INVALID=9`） |

> **实战建议**：
> - 裸协议报单还支持通过 `OrderFlag` bit 9 控制“指定席位失败后是否自动切换席位”，裸协议撤单可通过 `ActionFlag` 低 2 位控制自适应/强制指定席位（详见 [8.2](#82-udp-报撤单报文规范)）。
> - 若集中使用单一指定席位触发流控（`ErrorID=2602`），可切换为 `SeatIndex=0` 轮询或分散至多个席位。

---

## 7.6. 运行期标识、取号与报单引用规则

### 运行期只读与取号接口

| 接口 | 返回类型 | 说明 |
| --- | --- | --- |
| `GetTradingDay()` | `int` | 返回不可变快照交易日（`YYYYMMDD`）；自 `OnInitReady()` 起可读，未就绪或停机返回 `0` |
| `GetSessionID()` | `int` | 返回柜台分配的真实交易会话号；自 `OnInitReady()` 起可读，未就绪或停机返回 `0` |
| `GetNextOrderRef()` | `NanoRef` | 线程安全获取当前会话下一个可用正数 `OrderRef` 并自动递增消耗；未就绪或溢出返回 `0`（不得用于报单） |

### `OrderRef` 校验与管理最佳实践

- **有效范围与唯一性**：公开契约范围为 **`1..0x1FFFFF`**，且在**当前会话内唯一**。API 本地不校验上限或判重；非正数、超上限或重复使用由柜台通过 `OnRspFailedSubmitOrder` 拒绝（常见错误号：常规柜台重复/非法 `1255`，FPGA 柜台订单引用错误 `2609`，超出 UDP 会话上限 `2621`，实际以回调 `ErrorID` 为准）。
- **推荐二选一管理方式**（避免混用导致跳号或逻辑混乱）：
  1. **托管取号**：每笔报单直接调用 `api->GetNextOrderRef()`，多线程并发安全且同日重连自动延续水位。
  2. **自主递增**：在每次 `OnReady()` 中调用一次 `api->GetNextOrderRef()` 与本地计数器取较大值对齐，之后由策略自行单调递增（`SubmitOrder` 内部也会记录客户已使用的最大 `OrderRef`，保障重连不回退）。
- **盘中柜台重启特例**：盘中柜台重启后的历史单会统一归入 0 号会话零号补单（`SessionID == 0 && OrderRef == 0`），导致原会话与原 `OrderRef` 关联丢失；重启重建实例后新发报单恢复正常关联。

---

## 7.7. 交易所状态主推（`OnRtnExchangeStatus`）

```cpp
virtual void OnRtnExchangeStatus(const NanoExchangeStatus *exchangeStatus) {}
```

`Start()` 成功后、同日重连成功后以及各交易所交易阶段变化时，柜台主动推送当前交易所状态：

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `ExchangeID` | `int` | 交易所代码（见 [10.3.1](#1031-交易所代码)） |
| `ExchangeStatus` | `char` | 交易所状态（见 [10.3.10](#10310-交易所状态)） |
| `TradingFlag` | `char` | 申报标志（见 [10.3.7](#1037-申报标志)），标识该交易所当前是否允许申报 |

---

# 8. 裸协议（EFVI UDP 自组包）

裸协议面向对极速穿透有定制需求的高频客户，允许策略程序绕过 SDK 封装，直接组装 EFVI UDP 报单与撤单报文发往柜台，回报仍由 `HSNanoApi` 的 TCP 通道接收并回调 `HSNanoSpi`。开通裸协议前须经经纪商审批授权。

## 8.1. 连接凭据（`GetRawProtocolInfo`）

```cpp
// 获取本次登录的裸协议连接凭据；未就绪或无权限时返回全零对象。
virtual const NanoRawProtocolInfo &GetRawProtocolInfo() = 0;
```

| 字段名 | 类型 | 说明 |
| --- | --- | --- |
| `IP` | `NanoAddress`（`char[64]`） | 裸协议目标服务器 IP |
| `Port` | `int` | 裸协议目标服务器 UDP 端口 |
| `TradeToken` | `unsigned long long` | 本次会话认证令牌，须写入裸协议报文 `Token` 字段 |

> **严格并发与生命周期警告**：
> - 未就绪、恢复期、会话失效、停机期或未开通权限时返回全零对象。
> - **仅允许在串行 `OnReady()` 回调中立即按值复制一份本地副本**（如 `NanoRawProtocolInfo localCopy = api->GetRawProtocolInfo();`）。
> - **严禁业务线程保存或并发读取 `GetRawProtocolInfo()` 返回的内部引用**。
> - 收到 `HS_ET_TradeDisConnect` / `HS_ET_NeedRestart` 时必须立即作废旧副本停止发包，待下次 `OnReady()` 刷新后再启用。

## 8.2. UDP 报撤单报文规范

发送自组 UDP 报文时，目标地址为 `GetRawProtocolInfo()` 返回的 `IP:Port`，源端口可任意指定。所有多字节整数字段、IEEE 754 `double` 类型的 `OrderPrice` 及 `Token` 均采用**小端字节序（little-endian）**编码。`ExchangeID` 复用公开字典 `HS_EI_*`（见 [10.3.1](#1031-交易所代码)）。

### 8.2.1. UDP 期货报单报文（57 字节，`#pragma pack(1)`）

| 字段名 | 地址偏移 | 长度（字节） | 类型 | 说明 |
| --- | --- | --- | --- | --- |
| `Ver` | 0 | 1 | `uint8_t` | 协议版本：固定填 `1` |
| `FuncType` | 1 | 1 | `uint8_t` | 功能类型：固定填 `8`（期货裸协议委托） |
| `OrderFlag` | 2 | 2 | `uint16_t` | UDP 报单指令位图，见 [8.2.2](#822-udp-报单指令位图orderflag) |
| `SeatIndex` | 4 | 1 | `uint8_t` | 席位索引（`0` 轮询，正数指定席位） |
| `OrderVolume` | 5 | 4 | `int32_t` | 委托数量 |
| `OrderRef` | 9 | 8 | `int64_t` | 报单引用，有效范围 `1..0x1FFFFF` |
| `InstrumentID` | 17 | 23 | `char[23]` | 合约代码，不足部分填 `'\0'` |
| `ExchangeID` | 40 | 1 | `uint8_t` | 交易所代码（同 `HS_EI_*`） |
| `OrderPrice` | 41 | 8 | `double` | 报单价格（IEEE 754 小端） |
| `Token` | 49 | 8 | `uint64_t` | 认证令牌，取自 `GetRawProtocolInfo().TradeToken` |

### 8.2.2. UDP 报单指令位图（`OrderFlag`）

`OrderFlag` 为 2 字节无符号整数（小端），bit 0 为最低有效位：

| bit 位 | 含义 |
| --- | --- |
| 0 | FAK：`0` 否，`1` 是（注意勿与 bit 1 同时置 `1`，否则报 `ErrorID=2636`） |
| 1 | FOK：`0` 否，`1` 是 |
| 2 | 价格类型：`0` 限价，`1` 市价 |
| 3 | 买卖方向：`0` 买，`1` 卖 |
| 4–5 | 第一腿/单腿开平（`OffsetFlag`）：`0` 开仓，`1` 平仓/平昨，`2` 平今仓 |
| 6–7 | 第二腿开平（`Sec_OffsetFlag`）：`0` 开仓，`1` 平仓/平昨，`2` 平今仓；单腿报单填与 `OffsetFlag` 相同的值 |
| 8 | 大商所 GIS（市价止损/止盈指令标志）：`0` 否，`1` 是 |
| 9 | 指定席位申报失败后的处理：`0` 直接返回报错，`1` 自动切换其他席位继续报单 |
| 10–15 | 保留位，填 `0` |

### 8.2.3. UDP 期货撤单报文（56 字节，`#pragma pack(8)`）

| 字段名 | 地址偏移 | 长度（字节） | 类型 | 说明 |
| --- | --- | --- | --- | --- |
| `Ver` | 0 | 1 | `uint8_t` | 协议版本：固定填 `2` |
| `FuncType` | 1 | 1 | `uint8_t` | 功能类型：固定填 `9`（期货裸协议撤单） |
| `OrderSysID` | 2 | 32 | `char[32]` | 主场单号（**十进制 ASCII 字符串**，不足部分填 `'\0'`；注意与 `NanoOrder::OrderSysID` 的 `long long` 类型区分） |
| `ExchangeID` | 34 | 1 | `uint8_t` | 交易所代码（同 `HS_EI_*`） |
| `SessionID` | 35 | 1 | `uint8_t` | 真实交易会话号（取自 `GetSessionID()` 或回报中的 `SessionID`，与 `BindSessionID` 无关） |
| `SeatIndex` | 36 | 1 | `uint8_t` | 席位索引 |
| `ActionFlag` | 37 | 1 | `uint8_t` | 低 2 位为席位模式：`0` 自适应指定席位撤单，`1` 强制按指定席位撤单；其余位填 `0` |
| `Reserve` | 38 | 2 | `char[2]` | 保留字节，填 `0` |
| `OrderRef` | 40 | 8 | `int64_t` | 按会话和引用撤单填原报单正数 `OrderRef`；按主场单号撤单填 `0` 或 `-1` 表示无效（注：API `CancelOrder` 仅接受 `0`，拒绝负数） |
| `Token` | 48 | 8 | `uint64_t` | 认证令牌，取自 `GetRawProtocolInfo().TradeToken` |

---

# 9. 风控与生产运维实践

Nano 柜台风控分为事前风控（报单入场前拦截，拒绝时通过 `OnRspFailedSubmitOrder` / `OnRspFailedCancelOrder` 返回错误号）和事后风控（按累计阈值触发权限收紧）。

## 9.1. 事前风控

### 9.1.1. 席位流控与账号报单限制

- **席位流控**：按单一交易席位汇总统计所有投资者的报单与撤单笔数（同一报单多次撤单分别计笔），不区分单个投资者。
  - 上期所、能源中心默认速率上限为 **100 笔/秒**（其余交易所流控阈值以交易所规则及柜台配置为准）。
  - 触发报错：`ErrorID=2602`（`ERROR_SESS_TOKEN_USED_UP`）。
  - 处置建议：改为 `SeatIndex=0` 轮询申报、申请增加交易席位或平滑发单速率。
- **账号报单流控与单日总单量上限**：
  - 账号级报单速率超限触发 `ErrorID=1241`（`ERROR_ACCOUNT_FLOWCTRL_LIMIT`）。
  - 单客户单日总报单量或柜台总订单上限超限触发 `ErrorID=1245` / `2620` / `2625`；单 UDP 会话超出引用上限（`0x1FFFFF`）触发 `ErrorID=2621`。

### 9.1.2. 自成交检查

- 当新报单与同交易编码下已挂单的反向限价单价格存在重叠、可能构成自成交时，柜台拦截该报单并返回 `ErrorID=1121`（`ERROR_ORDER_CHECK_SELF_MATCH`）。
- 若策略内部已做完善自成交防范或涉及多策略同账户交易，请提前与期货公司确认账户自成交风控开关配置。

### 9.1.3. 合约权限限制

- 支持按账户、合约、方向控制交易权限：**无限制**、**只可平仓**、**禁止交易**（期货默认允许交易；禁止开仓或禁止交易时通常仍允许撤单）。
- 权限模式由柜台运维侧开关 `900004` 控制：`0` 为 CTP 异构转换模式（按个人 > 模板 > 公司级生效，实时生效、不持久化）；`1` 为 Nano 自定义模式（支持管理端实时调整且持久化）。
- 触发报错：`ErrorID=2617`（账户交易不允许）、`2618`（合约交易不允许）、`2619`（账户无该合约交易权限）、`1117`/`1118`（无合约或产品类别权限）。

### 9.1.4. 最大废单笔数

- 单账户单交易日累计报单废单与撤单废单总次数达到上限后禁止报撤单（下一交易日自动清零；盘中开启开关前的废单不计入）。
- 系统默认全局上限为 `99999`，管理端可按单账户配置（单账户优先于全局），支持盘中实时调高阈值（不清空已累计次数）。
- 触发报错：`ErrorID=2626`（`ERROR_ACCOUNT_INVALID_ORDER_NUM_LIMIT_EXCEEDED`）或 `1238`（`ERROR_OUTOF_ABNORMAL_ORDER_AMOUNT`）。

### 9.1.5. 合约价格与数量合法性

- 柜台依据日初 CTP 上场合约要素校验价格涨跌停范围、最小变动价位（`PriceTick`）整数倍、报单量上下限及最小量整数倍。
- 触发报错：`ErrorID=2622` / `1100`（超涨跌停）、`2623` / `1122`（不满足最小价差）、`2627` / `1112`（报单数量不合法）。

## 9.2. 事后风控：信息量控制

- **统计规则**：单账户单合约按交易日统计报单、撤单、询价信息量（普通委托、待撤、部撤各计 1 笔）。
- **控制行为**：期货按单个合约独立控制；超过阈值后禁止开平仓、仅允许撤单（事后控制可能存在极小幅超出），下一交易日自动清零。
- **配置模式**（由柜台运维侧开关 `900003` 控制）：`0` 为 CTP 上场文件转换模式（不持久化）；`1` 为 Nano 自定义模式（按交易所维度，优先级为指定品种 > 全品种 > 默认保底值 `8000`，做市商支持按品种统计，实时生效且持久化）。
- **触发报错与处置**：`ErrorID=2624`（`ERROR_ORDER_REPORT_INFO_COUNT_LIMIT_EXCEEDED`）；可联系经纪商盘中通过管理端调高上限后继续交易（原有计数不清零）。

## 9.3. 生产部署与运维 Checklist

上线前建议逐项核对：

1. **认证与会话确认**：确认 `JKZXRealPublicKey=1`、`AppID`/`AuthCode` 已录入正式环境，确认 `BindSessionID` 分配无冲突。
2. **日志级别控制**：实盘禁止开启 `Level=0`（DEBUG 会记录每笔报单/回报详情，增加磁盘与延迟开销）；推荐 `Level=1`（INFO）、`2`（WARN）或 `4`（关闭）。
3. **EFVI 与绑核检查**：
   - 使用 Solarflare EFVI 网卡时，确认运行进程的 `PATH` 包含 `/sbin`（`ethtool` 检测依赖），确认 `EFVINetworkCardName`、`EFVINetworkIP`、`EFVILocalPort` 无冲突。
   - 若同时启用 OpenOnload 加速 TCP 回报，提前核对 VI 资源配额与过滤规则。
   - 启用 `TCPBusyMode=1` 时务必配置独立物理核（`TCPTradingCPUID`），避免与策略主线程争抢 CPU。
4. **查询频率控制**：`QryFund`、`QryPosition`、`QryOrder`、`QryTrade` 均为远程柜台查询，盘中仅用于低频对账，严禁放在回调线程或高频行情循环中调用。

---

# 10. 附录

## 10.1. ResultSet 使用约定

`ResultSet<T>` 统一承载同步远程查询与本地静态快照结果：

```cpp
template <class T>
class ResultSet
{
public:
    virtual int ErrorID() const = 0;           // 0 表示成功；非 0 按 10.4 错误码表排查
    virtual int Count() const = 0;             // 结果条数；ErrorID()==0 && Count()==0 表示成功但无数据
    virtual const T *Get(int index) const = 0; // 获取第 index 条记录，越界返回 nullptr
    virtual void Release() = 0;
};
```

- **读取顺序**：先检查 `result != nullptr && result->ErrorID() == 0`，再遍历 `0 .. Count()-1`；失败结果集不要调用 `Get()`。
- **空集非错误**：`ErrorID() == 0 && Count() == 0` 表示查询成功但无匹配记录（如空账户）。
- **两类释放语义**：
  - **动态远程查询**（`QryFund` / `QryPosition` / `QryOrder` / `QryTrade`）：结果归调用方所有，后续查询或 `Stop()` 均不影响已返回结果；**每个非空结果（含错误结果和 `ERROR_MEMORY_ALLOC` 结果）使用完后必须调用一次 `Release()`**，释放后元素指针立即失效。
  - **本地静态快照**（`GetInstrumentInfo` / `GetSeatInfo` / `GetPrePosition`）：由 API 内部托管，`Release()` 为安全空操作，生命周期有效至 `ReleaseNanoApi()`。

## 10.2. 基础数据类型定义

定义于 `include/HSNanoDataType.h`，所有结构体采用 `#pragma pack(push, 8)` 对齐：

| 类型别名 | 底层 C++ 类型 | 有效文本容量 / 语义说明 |
| --- | --- | --- |
| `NanoProductID` | `char[5]` | 品种代码（以 `\0` 结尾，最长 4 字节） |
| `NanoPassword` | `char[16]` | 登录密码（以 `\0` 结尾，最长 15 字节） |
| `NanoSeatID` | `char[17]` | 席位号（以 `\0` 结尾，最长 16 字节） |
| `NanoAccountID` | `char[19]` | 资金账号（以 `\0` 结尾，最长 18 字节） |
| `NanoInstrumentID` | `char[23]` | 合约代码（以 `\0` 结尾，最长 22 字节） |
| `NanoExchangeAccountID` | `char[32]` | 交易所交易编码（最长 31 字节） |
| `NanoAppID` | `char[32]` | 看穿式 AppID（最长 31 字节） |
| `NanoCombPositionID` | `char[33]` | 组合持仓编号（最长 32 字节） |
| `NanoAddress` | `char[64]` | IP/前置地址（最长 63 字节） |
| `NanoAuthCode` | `char[128]` | 看穿式授权码（最长 127 字节） |
| `NanoRef` | `long long` | 报单引用（有效报单范围 `1..0x1FFFFF`） |
| `NanoOrderSysID` | `long long` | 主场单号（按协议十进制字符串解析，忽略首尾空格与前导零；无效/无值返回 `0`） |
| `NanoTradeID` | `long long` | 成交编号（解析规则同 `NanoOrderSysID`；无效/无值返回 `0`） |

---

## 10.3. 枚举字典

### 字典速查表

| 字典 | 取值常量 |
| --- | --- |
| 交易所代码 | `HS_EI_CZCE=1` / `HS_EI_DCE=2` / `HS_EI_SHFE=3` / `HS_EI_CFFEX=4` / `HS_EI_INE=5` / `HS_EI_GFEX=6` |
| 买卖方向 | `HS_DC_Buy=0` / `HS_DC_Sell=1` |
| 开平标志 | **单腿**：`HS_OF_Open=0` / `HS_OF_Close=1` / `HS_OF_CloseToday=2`<br>**套利双腿**：`0–2`（两腿同开平） / `HS_OF_ArbiCloseCloseToday=3` / `HS_OF_ArbiCloseTodayClose=4` / `HS_OF_ArbiOpenCloseToday=5` / `HS_OF_ArbiOpenClose=6` / `HS_OF_ArbiCloseOpen=7` / `HS_OF_ArbiCloseTodayOpen=8` |
| 报单指令 | `HS_CT_Limit=1` / `HS_CT_LimitFOK=2` / `HS_CT_LimitFAK=3` / `HS_CT_Market=6` / `HS_CT_MarketFOK=7` / `HS_CT_MarketFAK=8` |
| 报单状态 | `HS_OS_Accepted='1'` / `HS_OS_Reported='2'` / `HS_OS_ToBeCanceled='3'` / `HS_OS_PartsTradedToBeCancel='4'` / `HS_OS_CanceledWithPartsTraded='5'` / `HS_OS_Canceled='6'` / `HS_OS_PartsTraded='7'` / `HS_OS_Traded='8'` / `HS_OS_Abandoned='9'` |
| 投机/套保/套利 | `HS_HT_Speculation='0'` / `HS_HT_Hedge='1'` / `HS_HT_Arbitrage='2'` |
| 申报标志 | `HS_TF_No='0'`（禁止） / `HS_TF_Yes='1'`（允许） |
| 产品类型 | `HS_PTYPE_Futures='1'` / `HS_PTYPE_OptFutu='2'` / `HS_PTYPE_Combination='3'` / `HS_PTYPE_TAS='8'` |
| 组合类型 | `HS_COMBT_PT='0'` / `HS_COMBT_KQ='1'` / `HS_COMBT_KPZ='2'` |
| 交易所状态 | `HS_EXS_DisConnect='0'` / `HS_EXS_BeforeOpening='1'` / `HS_EXS_AuctionOrder='2'` / `HS_EXS_AuctionBalance='3'` / `HS_EXS_AuctionMatch='4'` / `HS_EXS_Trade='5'` / `HS_EXS_TradePause='6'` / `HS_EXS_TradeClose='7'` / `HS_EXS_Unknown='X'` |
| 期权类型 | `HS_OT_CallOptions='C'` / `HS_OT_PutOptions='P'` |
| 运行期事件 | `HS_ET_TradeDisConnect=1` / `HS_ET_NeedRestart=2` |

### 10.3.1. 交易所代码

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_EI_CZCE` | `1` | 郑州商品交易所 |
| `HS_EI_DCE` | `2` | 大连商品交易所 |
| `HS_EI_SHFE` | `3` | 上海期货交易所 |
| `HS_EI_CFFEX` | `4` | 中国金融期货交易所 |
| `HS_EI_INE` | `5` | 上海国际能源交易中心 |
| `HS_EI_GFEX` | `6` | 广州期货交易所 |

### 10.3.2. 买卖方向

公开 API 统一使用下列数值字典（柜台内部旧字符字典 `'1'` 买 / `'2'` 卖已由 SDK 自动转换）：

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_DC_Buy` | `0` | 买入（持仓表示多头） |
| `HS_DC_Sell` | `1` | 卖出（持仓表示空头） |

### 10.3.3. 开平标志

在 FPGA 极速模式下，柜台将单腿开平与套利双腿开平语义统一编码到 `OffsetFlag` 中，回报和委托查询均使用该字典。

**单腿开平（`0–2`）**：

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_OF_Open` | `0` | 开仓 |
| `HS_OF_Close` | `1` | 平仓（上期所、能源中心表示**平昨仓**） |
| `HS_OF_CloseToday` | `2` | 平今仓（适用于上期所、能源中心；其他交易所普通单腿合约由 API 自动转为 `HS_OF_Close`） |

**套利双腿开平（`0–8`，`0–2` 复用单腿常量表示两腿相同开平）**：

| 常量 | 值 | 第一腿 | 第二腿 |
| --- | --- | --- | --- |
| `HS_OF_Open` | `0` | 开仓 | 开仓 |
| `HS_OF_Close` | `1` | 平仓/平昨 | 平仓/平昨 |
| `HS_OF_CloseToday` | `2` | 平今 | 平今 |
| `HS_OF_ArbiCloseCloseToday` | `3` | 平仓/平昨 | 平今 |
| `HS_OF_ArbiCloseTodayClose` | `4` | 平今 | 平仓/平昨 |
| `HS_OF_ArbiOpenCloseToday` | `5` | 开仓 | 平今 |
| `HS_OF_ArbiOpenClose` | `6` | 开仓 | 平仓/平昨 |
| `HS_OF_ArbiCloseOpen` | `7` | 平仓/平昨 | 开仓 |
| `HS_OF_ArbiCloseTodayOpen` | `8` | 平今 | 开仓 |

### 10.3.4. 报单指令

公开字典保留以下常用指令（各交易所具体支持范围以交易所和柜台规则为准）：

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_CT_Limit` | `1` | 限价单 |
| `HS_CT_LimitFOK` | `2` | 限价 FOK（即时全部成交否则撤销） |
| `HS_CT_LimitFAK` | `3` | 限价 FAK（即时成交剩余撤销） |
| `HS_CT_Market` | `6` | 市价单 |
| `HS_CT_MarketFOK` | `7` | 市价 FOK |
| `HS_CT_MarketFAK` | `8` | 市价 FAK |

### 10.3.5. 报单状态

| 常量 | 值 | 说明 | 是否终态 |
| --- | --- | --- | --- |
| `HS_OS_Accepted` | `'1'` | 待报（柜台接受） | 否 |
| `HS_OS_Reported` | `'2'` | 已报（交易所接受） | 否 |
| `HS_OS_ToBeCanceled` | `'3'` | 已报待撤（柜台接受撤单） | 否 |
| `HS_OS_PartsTradedToBeCancel` | `'4'` | 部成待撤（柜台接受撤单） | 否 |
| `HS_OS_CanceledWithPartsTraded` | `'5'` | 部撤 | **是** |
| `HS_OS_Canceled` | `'6'` | 已撤 | **是** |
| `HS_OS_PartsTraded` | `'7'` | 部成 | 否 |
| `HS_OS_Traded` | `'8'` | 已成 | **是** |
| `HS_OS_Abandoned` | `'9'` | 废单 | **是** |

### 10.3.6. 投机/套保/套利类型

用于查询与回报中的投保属性；`SubmitOrder()` 固定按投机（`'0'`）报单。

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_HT_Speculation` | `'0'` | 投机 |
| `HS_HT_Hedge` | `'1'` | 套保 |
| `HS_HT_Arbitrage` | `'2'` | 套利（仅中金所支持） |

### 10.3.7. 申报标志

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_TF_No` | `'0'` | 禁止申报 |
| `HS_TF_Yes` | `'1'` | 允许申报 |

### 10.3.8. 产品类型

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_PTYPE_Futures` | `'1'` | 期货 |
| `HS_PTYPE_OptFutu` | `'2'` | 期货期权 |
| `HS_PTYPE_Combination` | `'3'` | 组合合约 |
| `HS_PTYPE_TAS` | `'8'` | TAS 合约 |

### 10.3.9. 组合类型

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_COMBT_PT` | `'0'` | 普通 |
| `HS_COMBT_KQ` | `'1'` | 跨期 |
| `HS_COMBT_KPZ` | `'2'` | 跨品种 |

### 10.3.10. 交易所状态

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_EXS_DisConnect` | `'0'` | 连接断开 |
| `HS_EXS_BeforeOpening` | `'1'` | 开盘前 |
| `HS_EXS_AuctionOrder` | `'2'` | 集合竞价申报 |
| `HS_EXS_AuctionBalance` | `'3'` | 集合竞价平衡 |
| `HS_EXS_AuctionMatch` | `'4'` | 集合竞价撮合 |
| `HS_EXS_Trade` | `'5'` | 连续交易 |
| `HS_EXS_TradePause` | `'6'` | 暂停交易 |
| `HS_EXS_TradeClose` | `'7'` | 交易闭市 |
| `HS_EXS_Unknown` | `'X'` | 未知状态 |

### 10.3.11. 期权类型

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_OT_CallOptions` | `'C'` | 看涨期权（认购） |
| `HS_OT_PutOptions` | `'P'` | 看跌期权（认沽） |

### 10.3.12. 运行期事件

| 常量 | 值 | 说明 |
| --- | --- | --- |
| `HS_ET_TradeDisConnect` | `1` | 交易连接断开，交易中断，SDK 自动尝试重连 |
| `HS_ET_NeedRestart` | `2` | 会话失效（跨日或柜台重启），SDK 停止重连，须在非回调线程重建实例或重启进程 |

---

## 10.4. 错误号与分类错误码表

`HSNanoApi.h` 已包含 `HSNanoError.h`。错误号为 `0`（`SDK_OK`）表示成功，非 `0` 表示失败。`1–35` 为 API 本地错误，`1000` 起为柜台/FPGA 业务错误（本地参数校验也复用 `ERROR_IN_PARAM_ERR=1001` 与 `ERROR_PRICE_ERR=1119`）。`OnRtnOrder` 中交易所废单保留交易所原错误号，可能不在下表中。

### 各接口返回位置约定

| 返回位置 | 失败表现与处理 |
| --- | --- |
| `NewNanoApi()` | 通信资源初始化/内存分配失败或超 16 实例上限返回 `nullptr`（超上限时 `stderr` 打印 `errorId=24`）；配置错误延迟至 `Start()` 返回 `1` |
| `Start()` / `Stop()` / `SubmitOrder()` / `CancelOrder()` | 返回值即错误号；报撤单返回 `0` 仅表示已发出 |
| `GetInstrumentInfoByID()` | 未找到或未就绪返回 `nullptr` |
| `GetNextOrderRef()` / `GetTradingDay()` / `GetSessionID()` | 返回 `0` 表示尚无可用数据或未就绪/已停机 |
| `ResultSet::ErrorID()` | `0` 且 `Count() == 0` 表示查询成功但无数据；非 `0` 为错误号 |
| `OnRspFailedSubmitOrder` / `OnRspFailedCancelOrder` | 柜台拒绝应答原样带回非零 `ErrorID` 及原定位键 |

### 10.4.1. API 本地错误码（`1–35`）

| 错误号 | 常量名 | 说明与典型原因 |
| ---: | --- | --- |
| `0` | `SDK_OK` | 成功 |
| `1` | `ERROR_CONFIG_LOAD` | 配置文件打不开、含未知键/带名 `[Section]`/非法取值，或忙等模式候选核耗尽（须释放重建实例） |
| `2` | `ERROR_SERVER_ADDRESS_INVALID` | `NanoServerIP` 非合法 IPv4，或 `NanoServerPort` 不在 `1–65535` |
| `3` | `ERROR_START_PARAM` | `Start` 参数为空、字符字段为空/无结尾 `\0`/超长，或 `BindSessionID` 不在 `1–24` |
| `4` | `ERROR_STOP_IN_CALLBACK` | 在 SPI 回调线程误调用 `Stop()`、`ReleaseNanoApi()` 或 `Qry*()` |
| `5` | `ERROR_NULL_REQUEST` | `SubmitOrder` 或 `CancelOrder` 入参指针为空 |
| `6` | `ERROR_DIRECTION_INVALID` | 报单 `Direction` 非买/卖 |
| `7` | `ERROR_OFFSET_FLAG_INVALID` | 报单 `OffsetFlag` 非法 |
| `8` | `ERROR_ORDER_COMMAND_INVALID` | 报单 `OrderCommand` 非法 |
| `9` | `ERROR_SEAT_INDEX_INVALID` | 报单或撤单 `SeatIndex < 0` |
| `10` | `ERROR_INSTRUMENT_INVALID` | `NanoInstrumentInfo` 无效，或 `Qry*` 按合约补全交易所时找不到该合约 |
| `11` | `ERROR_EXCHANGE_INVALID` | `Qry*` 传入非法 `ExchangeID` |
| `12` | `ERROR_INSTANCE_STOPPED` | `Stop()` 后再次 `Start()`，或与 `Stop()` 并发 |
| `13` | `ERROR_START_DUPLICATED` | 实例已启动或恢复中再次调用 `Start()` |
| `14` | `ERROR_FENS_COMM_FAILED` | FENS 连接/发送/应答失败或返回无效业务地址 |
| `15` | `ERROR_REQUEST_TIMEOUT` | FENS、启动流程或 `Qry*` 同步查询等待超时 |
| `16` | `ERROR_REGISTER_REJECTED` | 账户注册阶段失败 |
| `17` | `ERROR_VERSION_MISMATCH` | 客户端与柜台协议版本不兼容 |
| `18` | `ERROR_LOGIN_AUTH_FAILED` | 接入认证失败（检查 `AppID`/`AuthCode`/`JKZXRealPublicKey`） |
| `19` | `ERROR_EFVI_NOT_PERMITTED` | 账户未开通 EFVI 极速权限 |
| `20` | `ERROR_FPGA_CHANNEL_INIT` | FPGA/EFVI 发送通道初始化失败（检查网卡配置与 `/sbin` 路径） |
| `21` | `ERROR_STATIC_LOAD_FAILED` | 静态数据加载或快照发布失败 |
| `22` | `ERROR_MEMORY_ALLOC` | 内存分配失败 |
| `23` | `ERROR_ACCOUNT_NOT_LOGGED_IN` | 未 `Start` 成功、断线恢复中或已停机状态下调用交易/查询接口 |
| `24` | `ERROR_COMM_RESOURCE_INIT` | 通信资源初始化失败，或同进程实例数超过上限 16 |
| `25` | `ERROR_ORDER_VOLUME_INVALID` | 报单 `OrderVolume <= 0` |
| `26` | `ERROR_QUERY_RESULT_FAILED` | 查询结果行解析后处理失败 |
| `27` | `ERROR_NOT_CONNECTED` | 连接不可用、尚未建连、断线或 `Stop()` 中断在途请求 |
| `28` | `ERROR_BUSINESS_UNSUPPORTED` | 调用不支持的业务（预留） |
| `29` | `ERROR_ACCOUNT_CHANGED` | 登录账户不一致（预留） |
| `30` | `ERROR_FRONT_COMM_FAILED` | 通过连接检查后实际网络发送失败 |
| `31` | `ERROR_PROTOCOL_RESPONSE` | 协议应答解析失败 |
| `32` | `ERROR_SYSINFO_COLLECT_FAILED` | 看穿式终端信息采集失败 |
| `33` | `ERROR_LOGIN_STAGE_REJECTED` | 柜台登录阶段拒绝 |
| `34` | `ERROR_QUERY_ROW_COUNT_MISMATCH` | 分页查询应答行数不一致 |
| `35` | `ERROR_FPGA_SESSION_DELIVERY` | FPGA 会话下发失败 |

### 10.4.2. 高频柜台与 FPGA 业务错误码

完整常量清单请查阅 `include/HSNanoError.h`，下表列出实盘高频遇到的柜台与 FPGA 业务错误：

| 错误号 | 常量名 | 分类 | 说明 |
| ---: | --- | --- | --- |
| `1000` | `ERROR_PSW_ERR` | 登录 | 密码错误 |
| `1001` | `ERROR_IN_PARAM_ERR` | 参数 | 撤单定位键不完整或负数、`QryOrder` 的 `OrderSysID < 0` 等输入参数错误 |
| `1053` | `ERROR_CANUSEFUND_NOTENOUGH` | 资金 | 可用资金不足 |
| `1058` | `ERROR_BANKEXCH_BUSINESS_UNKNOWN` | 协议 | 柜台业务或版本协商拒绝 |
| `1087` | `ERROR_CONTRACTCODE_NOT_EXISTS` | 报单 | 合约不存在 |
| `1100` | `ERROR_OUTOF_PRICE_BOUND` | 报单 | 报单价格超过涨跌停范围 |
| `1107` | `ERROR_NO_ALLOW_TRADE` | 报单 | 当前时段不允许交易 |
| `1111` | `ERROR_ORDERCOMMAND_ERR` | 报单 | 报单指令有误 |
| `1112` | `ERROR_OUTOF_ORDER_AMOUNT` | 报单 | 报单数量超出允许范围 |
| `1117` / `1118` | `ERROR_CODECLASS_RANGE` / `ERROR_NOALLOW_TRADE` | 权限 | 无该合约或产品类别交易权限 |
| `1119` | `ERROR_PRICE_ERR` | 报单 | 价格错误（本地拦截 `NaN`/`±Inf`，或柜台价格校验失败） |
| `1120` | `ERROR_ORDER_TODAYOPEN_LIMITAMOUNT` | 风控 | 当日开仓数量超限 |
| `1121` | `ERROR_ORDER_CHECK_SELF_MATCH` | 风控 | 存在潜在自成交风险 |
| `1122` | `ERROR_CHECK_MINPRICEDIFF_LOST` | 报单 | 不满足最小变动价位（`PriceTick`） |
| `1130` / `1131` | `ERROR_NO_IN_WITHDRAW` / `ERROR_NOT_FOUND_BY_CONFIRM_NO` | 撤单 | 撤单号非法或找不到原委托 |
| `1138` | `ERROR_ORDER_STATUS_FORBID_WITHDRAW` | 撤单 | 原委托当前状态不允许撤单（通常已成或已撤） |
| `1147` | `ERROR_LESS_ENABLE_HOLD` | 持仓 | 可用持仓不足 |
| `1204` | `ERROR_NO_ACCOUNT` | 登录 | 无此资金账号 |
| `1231` / `1235` / `1236` | `ERROR_AUTH_FAILED` / `ERROR_AUTHCODE_*` | 认证 | 接入认证失败或 `AppID`/`AuthCode` 无效 |
| `1237` | `ERROR_SESSION_ASSIGN` | 登录 | `BindSessionID` 已被占用、会话分配失败或不在 `1–24` |
| `1238` | `ERROR_OUTOF_ABNORMAL_ORDER_AMOUNT` | 风控 | 废单次数达到上限 |
| `1241` | `ERROR_ACCOUNT_FLOWCTRL_LIMIT` | 风控 | 账号报单流控限制 |
| `1244` / `1252` / `1253` | `ERROR_NO_AVAILABLE_OFFER` / `ERROR_OFFER_*` | 席位 | 无可用报盘席位或席位发送失败 |
| `1245` | `ERROR_ORDER_OVER_MAX_COUNT` | 风控 | 单客户报单数量超过柜台上限 |
| `1255` | `ERROR_ORDER_REF_INVALID` | 报单 | 委托引用非法、重复或与会话号不匹配 |
| `1257` / `1258` | `ERROR_ORDER_COMMAND_UNSUPPORTED` / `ERROR_EXCHANGE_NOT_SUPPORTED` | 报单 | 交易所/品种不支持该委托指令或交易所路径不支持 |
| `1262` / `1264` / `1266` / `1267` | `ERROR_CANCEL_*` / `ERROR_*_DIFF_WITH_ORI` | 撤单 | 撤单交易所/会话号/引用/主场单号与原委托不一致 |
| `2602` | `ERROR_SESS_TOKEN_USED_UP` | FPGA 风控 | 交易所席位流控触发 |
| `2606` / `2607` | `ERROR_NOT_LOGGED_IN` / `ERROR_TOKEN_ERROR` | FPGA 会话 | 未登录或裸协议 `TradeToken` 错误 |
| `2609` | `ERROR_ORDER_REF_ERROR` | FPGA 报单 | 订单引用非法或重复 |
| `2610` | `ERROR_INSTRUMENT_ID_NOT_HIT` | FPGA 报单 | 合约代码未命中 |
| `2612` | `ERROR_ENTRUST_SHORT_OF_FUND` | FPGA 资金 | 委托可用资金不足 |
| `2613` / `2614` | `ERROR_ACTION_ORIG_ORDER_NOT_EXISTED` / `ERROR_ACTION_CHECK_FAILED` | FPGA 撤单 | 原委托不存在或撤单检查失败 |
| `2615` | `ERROR_SEAT_NOT_LOGIN` | FPGA 席位 | 目标报盘席位未登录 |
| `2616` | `ERROR_ENTRUST_SHORT_OF_POSITION` | FPGA 持仓 | 委托可用持仓不足 |
| `2617` / `2618` / `2619` | `ERROR_*_TRADING_IS_NOT_ALLOWED` | FPGA 权限 | 账户或合约交易权限受限 |
| `2620` / `2621` / `2625` | `ERROR_*_ORDER_LIMIT_EXCEEDED` | FPGA 风控 | 柜台总单量、UDP 会话引用上限（`0x1FFFFF`）或账户订单量超限 |
| `2622` / `2623` / `2627` | `ERROR_ORDER_PRICE_*` / `ERROR_ORDER_QTY_ERROR` | FPGA 校验 | 报单价格超涨跌停、不满足最小价差或数量非法 |
| `2624` | `ERROR_ORDER_REPORT_INFO_COUNT_LIMIT_EXCEEDED` | FPGA 风控 | 合约信息量超限 |
| `2626` | `ERROR_ACCOUNT_INVALID_ORDER_NUM_LIMIT_EXCEEDED` | FPGA 风控 | 当日累计废单次数达到上限 |
| `2629` / `2630` | `ERROR_ASSIGNED_ACTION_SEAT_NOT_AVAILABLE` / `ERROR_ACTION_SEAT_NOT_AVAILABLE` | FPGA 撤单 | 指定或分配的撤单席位不可用 |
| `2634` / `2635` / `2636` | `ERROR_MARKET_ORDER_*` / `ERROR_GIS_*` / `ERROR_FAK_FOK_*` | FPGA 指令 | 市价单/GIS 不允许，或 FAK 与 FOK 位同时置 `1` |
| `2638` | `ERROR_ACTION_EXCEED_TIMES` | FPGA 撤单 | 撤单动作超出允许次数 |
