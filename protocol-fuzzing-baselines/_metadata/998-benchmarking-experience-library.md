# 协议实现基准化经验库（自动化框架知识版）

本库的主要用途是指导后续自动基准化框架：帮助框架识别协议实现特征，选择构建与运行策略，检查基准结果是否可信，并生成可复核交付物。它不是某一批协议的流水账，也不是可以直接照搬的通用脚本；每条经验都应转化为框架中的检测规则、决策条件、适配器能力或验收门槛。

当前汇总三组不同的实践证据：12 个独立协议交付案例、13 个 ProFuzzBench target 更新案例（上游版本锁定、构建/运行适配和 AFLNet 40 分钟验证），以及按推荐顺序重新基准化的协议实现案例。三组目标和交付边界不同，不能把 ProFuzzBench 更新误记为前 12 个协议包的续项。ProFuzzBench 这批没有执行覆盖率队列回放，经验条目保留这一限制。协议专属的源码锁、适配器、脚本和结果保留在各自目录；经验条目统一维护在本库，不重复放入单个协议 ZIP。新增经验时，先从案例中提炼可复用规则，再保留触发该规则的协议案例与证据。

## 框架如何使用本库

- **先检查，再决策。** 每条规则由“触发条件 → 框架动作 → 通过门槛 → 案例”组成。框架应记录命中了哪条规则、采集了什么证据、采取了什么分支。
- **门槛分级。** 版本/运行目标不一致、协议范围不明确、输入边界解析错误等属于阻断项；ASan 与目标不兼容等情况可按显式配置降级，但必须留下原因和替代观测手段。
- **配置优先于猜测。** 无法从构建系统、运行输出或目标响应中确定策略时，标记为 `needs_review` 并保留诊断材料；不得默认沿用另一个协议的运行、重置或覆盖率策略。
- **历史数字只作案例。** execs、paths、stability 和覆盖率数字帮助估计运行成本、识别异常；它们不是新版本通过基准验收的证明。

## 自动基准化流水线与阶段门槛

| 阶段 | 框架要完成的事 | 进入下一阶段的门槛 |
|---|---|---|
| 1. 范围发现 | 确定协议实现、版本、传输层、协议子版本、目标 handler 与不纳入范围的功能。 | 范围可以写成可检查的配置，例如 TCP 与 UDP 分开、ASCII 与 binary 分开。 |
| 2. 版本解析 | 找到上游稳定发行版，锁定源码/发行归档、子模块、工具链和基础镜像。 | 锁文件版本与实际运行程序的版本断言一致，所有输入都有校验值。 |
| 3. 构建发现 | 从构建系统发现源目录、依赖、可选功能、补丁和产物位置；生成 reference、AFL、coverage 变体。 | 各变体可构建；补丁适用于当前版本；新目录/依赖已纳入构建和覆盖率范围。 |
| 4. 运行与复位 | 选择启动器、权限、网络配置和每条用例后的服务/数据复位方式。 | 连续多轮运行后服务身份、工作目录和协议初始状态符合配置。 |
| 5. 协议适配 | 定义传输、帧切分、状态提取、畸形尾部处理和种子格式。 | 边界输入能被 parser 分类；状态 ID 不冲突；响应可用于状态反馈。 |
| 6. 预检对照 | 做协议 smoke、reference 与插桩版 transcript 对照、重复回放和短时 fuzz。 | 请求、响应、退出状态和端口/进程清理达到配置门槛；所有偏差均有分类。 |
| 7. 正式运行 | 按运行时开销设置时长、单样本超时、内存和资源限制。 | 原始 fuzzer 统计完整落盘；中断、超时和有效运行时长分别记录。 |
| 8. 队列回放与覆盖 | 对 queue、crash、hang 样本独立启动目标回放，生成覆盖报告。 | 样本总数、成功、超时、错误、异常退出及跳过原因可以对账；覆盖率来源与目标版本匹配。 |
| 9. 分类与交付 | 区分自然异常、未复现候选和受控测试探针；打包脚本、锁、报告与校验和。 | 报告结论有对应证据；README 引用的文件存在；包内哈希校验通过。 |

## 可转成框架规则的经验目录

规则 ID 用于配置、日志和后续自动化实现中的稳定引用。规则中的“案例”指向本库记录的协议交付实践；新增 `PFB-*` 规则来自单独的 ProFuzzBench target 更新案例。

| 规则 ID | 触发条件 | 框架动作 | 通过门槛 / 不满足时处理 | 案例 |
|---|---|---|---|---|
| `REL-01` | 解析到开发分支、移动快照或无稳定发行标记 | 优先解析上游稳定发行版；记录 tag、commit、归档哈希和发布日期 | 没有可验证的稳定目标时停止自动判定，转 `needs_review` | Asterisk、Dovecot、Kafka |
| `ID-01` | 锁文件、容器或可执行目标可能来自不同构建 | 在实际运行环境执行版本断言；记录镜像 ID 和目标版本输出 | 锁定版本与运行版本不一致则作废该轮构建和统计 | Kafka |
| `SRC-01` | 版本升级后需要重建 | 重新发现源目录、子模块、依赖、构建选项和可选功能，不沿用旧目录假设 | 新增或缺失目录/依赖未解释前不进入正式 fuzz | NFS-Ganesha、Mosquitto |
| `SRC-02` | 解包 Git 导出或源码归档时需要剥离顶层目录 | 先检查归档内同名路径、符号链接和目标路径碰撞；只有确认无覆盖时才使用 `--strip-components` | 解包目录内路径无覆盖，且清单/哈希校验通过；否则保留顶层目录或重新生成带固定前缀的归档 | BIND 9 |
| `PATCH-01` | 交付包含本地 patch 或启动器改动 | 对当前版本执行补丁应用/差异检查，并审查已被上游修复的 hunk | 不适用的旧改动需移除；禁止强制套用导致基线含糊 | InspIRCd、PostgreSQL |
| `PATCH-02` | 上游源码和补丁行尾格式不同（如 CRLF 与 LF 混用） | 检查目标文件行尾，用保留二进制行尾的补丁模式；以精确上下文做 dry-run | 所有 hunk 应精确命中且无 fuzz；否则先重生成补丁，不以模糊匹配掩盖漂移 | Kea |
| `SCOPE-01` | 实现支持多传输、多协议版本或多种子协议 | 把协议版本和传输拆成显式 profile；每轮报告清楚覆盖范围 | 不得从一个 profile 推断另一个 profile 的结果 | Memcached、FreeRADIUS、Mosquitto |
| `PROTO-PATH-01`（candidate） | 同一服务支持多种协议接入路径，例如 HTTP/1.1 Upgrade、明文直连 preface、TLS ALPN | 为每条计划测试的入口建立独立协议 smoke；记录首字节/协商方式、目标 handler 和解析后的响应协议；按配置警告/源码分支定位其影响路径 | 只有预期入口通过实际协议握手和业务响应后才开始正式轮；其他入口未测时列入 excluded scope，不能从单一路径推断全服务协议能力 | Apache HTTP Server 2.4.71 `mod_http2`：`H2Direct` h2c 有效，prefork `AH10034` 警告不能替代直连路径 smoke |
| `AFL-THREAD-SCOPE-01`（candidate） | fuzzer feedback state 是否能安全地被多线程 target 共用尚未确认 | 检查插桩 runtime 与目标 MPM/线程模型；可选串行化目标时，先核对它是否改变协议范围，并记录每连接并发/请求限制 | 真实协议 smoke 和代表性多请求种子均通过；profile 明确线程/stream 语义及吞吐限制，不把串行基线描述成并发覆盖 | Apache HTTP Server 2.4.71 `prefork`：以单进程目标避开 AFL 进程内 edge-state 并发，报告 per-connection request serialization |
| `IRC-01`（candidate） | IRC daemon 会在 numeric 001 前发 PING，且 IRCv3 CAP 协商尚未结束 | smoke client 对 server PING 回 PONG；完成 CAP LS/END；收到 001 后再发送 JOIN、PRIVMSG、MODE 等注册后命令；对照解析后的 numeric 序列，不逐字节比较动态文本 | reference/AFL/gcov 都收到 001 和预期命令回复；TLS smoke 单独记录，不扩大明文 fuzz 的范围 | UnrealIRCd 6.2.7.1 |
| `FRAME-01` | 协议使用长度字段、流式帧、记录标记或复合帧 | 采用协议帧边界 parser；保留截断/畸形尾部，让目标处理错误输入 | parser 不得静默丢弃尾部或错误长度 body；用边界种子验证 | NFS-Ganesha、PostgreSQL、Memcached、Kafka、MariaDB/MySQL Classic |
| `STATE-01` | 目标有多层状态码或状态反馈 | 分层映射网络/RPC/应用层状态，生成不重叠的状态 ID | 相同 ID 不可代表不同层级或业务状态 | NFS-Ganesha、Asterisk、FreeRADIUS、Kea |
| `MYSQL-AUTH-01`（candidate） | MySQL Classic 服务端先发送 greeting，认证依赖每连接生成的 salt，而 profile 只 fuzz 认证后的 SQL 命令 | 若认证不在 fuzz 范围，用 loopback auth proxy 为每个 testcase 重做上游握手/认证，再原样转发请求字节；单独运行已认证的 SQL smoke，并在 profile 写清楚被排除的握手/认证范围 | 所有 testcase 都到达指定命令层；认证凭据不写入种子；`SELECT 1` smoke 和版本断言均通过 | MariaDB 13.0.2、MySQL Server 26.7.1、TiDB v8.5.8 |
| `MYSQL-STATE-01`（candidate） | auth proxy 消费 server greeting/认证，AFLNet 初始输入从 MySQL 命令包开始 | adapter 在状态序列前提供 AFLNet 需要的合成初始状态 0；随后按 MySQL 响应包映射状态 | parser 单测包含初始状态 0；短预检 IPSM 出现 `0 -> SQL response state`；首次 dry-run 不得因缺失状态 0 退出 | MariaDB 13.0.2、MySQL Server 26.7.1、TiDB v8.5.8 |
| `MYSQL-PRIV-01`（candidate） | fuzz profile 的认证代理使用 root/管理员账户，畸形或变异 SQL 可能执行 SHUTDOWN 等有效管理命令 | 在 profile 声明实际用户和授权范围；若保留管理员命令，将协议触发的 graceful shutdown 与 crash 分开分类，记录 SQL 日志、容器事件和 restart policy；若管理命令不在目标范围，使用最小必要权限的测试用户 | 队列、日志和重启事件能对账；重启后的服务 smoke 通过；不能把合法管理命令导致的退出计为 crash，也不能只凭 `unique_crashes=0` 推断目标从未退出 | TiDB v8.5.8：root fuzz 输入执行 `SHUTDOWN`，TiDB 退出码 0，restart policy 拉起 |
| `CLUSTER-01`（candidate） | 单节点基准部署的数据库仍依赖独立控制面、存储和 SQL 组件 | 按官方自托管部署文档发现组件依赖；分别锁定每个组件版本和镜像 digest；readiness 覆盖依赖健康、目标 SQL 端口和实际服务版本 | 所有组件版本/ digest 有记录；PD/TiKV/TiDB readiness、运行时版本断言和真实 SQL smoke 均通过后才启动 fuzzer | TiDB v8.5.8：PD、TiKV、TiDB |
| `RECOVERY-01`（candidate） | AFLNet cleanup hook 或容器 restart policy 可以重启外部目标，而 `unique_crashes` 不一定能表示这些事件 | 对每次 readiness probe、恢复命令、目标 exit code 和 campaign 前后 restart count 单独留证；区分 hook recovery、目标主动退出和进程 crash；回放后执行应用层 smoke | 生命周期事件与 fuzzer 统计分栏并能对账；恢复后目标 smoke 通过；报告保留 restart baseline 和增量 | TiDB v8.5.8：2 次 recovery-hook restart，1 次 SQL `SHUTDOWN` 后自动重启 |
| `STATE-02`（candidate） | AFLNet 的 `paths_total`、`paths_found` 与队列中带 `+state` 标签的样本数不同 | 分别记录原始 queue 文件数、`+state` 文件数、`paths_found`、`cycles_done` 和 IPSM 节点/边；从队列文件名统计状态标签，不用一个字段推算另一个 | 每个数量可由原始 `fuzzer_stats`、queue 清单或状态图复核；报告字段定义和分母明确 | Ergo IRC、ejabberd XMPP |
| `XMPP-01`（candidate） | XMPP 用客户端 `<stream:stream>` 开启长流，服务端只在收到客户端数据后发送 stream/features；STARTTLS 成功后需重新开启 XML stream | fuzz/replay 先发客户端 stream opener，再解析服务器 stream/features；将明文特性、`<proceed>`、TLS 握手和 TLS 后特性分段验证。显式设置 listener `starttls: true`，不可把 `starttls_required: false` 当作已启用 STARTTLS | reference/AFL/replay 三种运行路径均返回 `<proceed>`，解析后的明文与 TLS 后 feature 标签序列一致；有效和截断 stream 语料可回放，启动后端支持项有真实握手证据 | ejabberd 26.09 |
| `RESET-01` | 多个样本可能共享服务、磁盘或会话状态 | 按目标代价选择新进程、重建数据目录或显式 reset；将策略写入 profile | 多轮同种子应回到相同初始状态，不能让前一输入污染下一输入 | Cyrus、Redis、PostgreSQL、Memcached、Kea |
| `RESET-02`（candidate） | 服务通过相对当前工作目录读取数据库、锁文件或持久状态 | 为每个 testcase 建立独立工作目录，并显式指定数据目录、日志和 PID 路径；每轮后清理整个工作树 | 多次回放同一种子都从相同状态启动；相邻 testcase 之间没有共享文件或锁 | Ergo IRC、ejabberd XMPP |
| `RESET-03`（candidate） | 重型数据库 JVM 冷启动成本显著，且 testcase 状态可被定义为用户数据库/keyspace | 可在隔离临时节点上复用单进程并于每例删除用户 keyspace/数据库；单独清空数据目录只在节点首次启动时执行；在 profile 明确这属于逻辑状态重置而非全进程重置 | 多轮相同输入结果稳定；每例 reset 后做版本/服务 readiness；验收说明列出仍会跨样本保留的进程内缓存、系统表与 compaction 状态，禁止宣称与 fresh-process 等价 | Apache Cassandra 5.0.9、YugabyteDB 2026.1.3.0 |
| `RESET-COST-01`（candidate） | 每 testcase 要重启 JVM/大型服务，且 campaign 周期或 exec 数显著低于短测估值 | 分别测量 target stop、cold start/readiness、协议交换和 reset 总耗时；保持满足隔离语义的 reset 策略，只有证明状态等价后才选择进程复用；报告每秒执行数和 `cycles_done` | 正式轮结束、统计完整；以实际 `fuzzer_stats` 时长和复位日志计算吞吐；若首轮周期未完成，标为 time-bounded initial baseline，不把低样本量当作工具卡死 | Apache ZooKeeper 3.9.7：逐例重启 JVM，30 分钟 397 execs、8 paths、`cycles_done=0` |
| `ENV-01` | 目标依赖端口解析、容器网络或外部服务发现 | 探测容器网络能力，配置仅容器可见的网络/固定服务，避免不必要宿主暴露 | 参考版与插桩版使用等价网络环境并能稳定启动 | NFS-Ganesha |
| `MONGODB-KERNEL-GUARD-01`（candidate） | 官方目标对内核版本设有明确的崩溃/拒绝启动范围 | 在拉取或构建昂贵镜像前读取 host kernel，并按官方平台说明核对；命中不支持范围时保留证据、停止运行并标记 `blocked`，不绕过官方保护 | 只有切换到官方支持的 kernel，重新验证运行时版本和 readiness 后才能开始正式测试 | MongoDB Server 9.0.8 |
| `AFLNET-PERSISTENT-SERVICE-01`（candidate） | AFLNet 网络目标是常驻服务，但每 testcase 需要可终止的受监督 ELF 进程 | 将小型 ELF holder 与协议服务分开；每 testcase 结束后由 cleanup hook 停止服务、清空可变状态并重启，再进行 readiness 检查；profile 区分 AFL target 与真实服务 | 短测证明多次 reset 可重复；campaign 能 clean SIGINT；回放使用相同 reset 边界，并以跑后协议 smoke 和监听器关闭证明生命周期闭合 | MongoDB Server 9.0.8 |
| `PRIV-01` | 目标需要特权、固定账户或 setuid 辅助程序 | 分别配置 smoke/replay 与 fuzz 的启动身份和 launcher；验证 forkserver 不被权限切换截断 | 每种身份都执行真实协议 smoke；故障探针验证有效命中而非仅启动成功 | Dovecot、FreeRADIUS |
| `BUILD-01` | 需要 reference、AFL 与覆盖率目标 | 建立变体矩阵，记录共享与差异构建参数、编译器及产物路径 | 变体目标版本一致；覆盖率目标有对应源码/字节码映射 | Asterisk、Kafka、Mosquitto |
| `BUILD-02` | 插桩编译器会自动定义 fuzz 专用宏或切换目标构建分支 | 从实际编译命令检查注入宏；允许按目标 profile 禁用不兼容宏，同时保留插桩选项 | 目标以预期服务模式编译，并以插桩探针（如 `afl-showmap`）确认覆盖反馈仍可见 | BIND 9 |
| `COV-01` | 覆盖率输入来自编译产物或发行包 | 从构建元数据或发行包清单发现 class/object/source 根目录；允许目录与 JAR 等产物模式 | 覆盖率工具指向本次目标的实际产物，并验证样本回放完成 | Kafka、PostgreSQL、Mosquitto |
| `INST-01` | ASan/JVM agent/gcov 等插桩与目标运行机制冲突 | 识别启动失败或 runtime 冲突；按 profile 明确降级到仍可用的观测方式 | 降级原因、失去的信号和替代信号写入报告，不得静默关闭 | NFS-Ganesha、Dovecot、PostgreSQL、open62541 |
| `COV-04` | 状态反馈、位图或异常计数来自代理、adapter、harness，而非协议目标代码 | 为每项指标记录进程/产物来源和映射对象；把目标代码、协议 adapter、生命周期 harness 的观测分开 | 只有能映射到目标源码/字节码的信号才标为目标覆盖；harness 位图或 crash/hang 为零不得解释成目标无覆盖或无缺陷 | EMQX、Haraka、OpenSMTPD、xrdp、YugabyteDB 2026.1.3.0 |
| `COV-05` | 同一轮同时收集目标插桩位图和协议响应状态图 | 分别记录二者的采集进程、映射方法和分母；无源码行覆盖工具时不要把 AFL 位图百分比写成行/分支覆盖 | 两种反馈都能独立复核；报告不把响应状态数量、bitmap tuples 与源码覆盖混为一个覆盖指标 | NanoMQ |
| `COV-06`（candidate） | 目标二进制/共享库含插桩符号，但短预检或正式 `bitmap_cvg` 为零，或 bitmap 由辅助进程产生 | 对实际服务进程与 AFL target 分别做插桩探测；并列保存短预检和正式 map/stability，不能只依据 `nm` 结果或短测下结论 | 正式 target map 有可复现的非零信号才报告 AFL target-edge feedback；再单独检查 stability 是否达到 profile 门槛。正式 map 为零时标为 `unavailable/unverified`，保留 response-state graph 或语言原生覆盖 | GStreamer RTSP Server、MediaMTX、VerneMQ、TigerVNC、ZLMediaKit |
| `COV-07`（candidate） | Go 原生覆盖依赖进程正常退出落盘，且验证流量会改变服务状态 | 为正式 campaign 与 smoke 使用独立 `GOCOVERDIR` 和新服务进程；优雅退出并回收两个进程后分别检查 `covcounters.*`，再合并 | 两个数据集都来自同一锁定 target/build；合并前分别留存来源，不能把 post-smoke 计数误称为 fuzz-only coverage | MediaMTX、Ergo IRC |
| `COV-09`（candidate） | Go 目标在当前 QEMU/AFLNet 组合下因运行时地址空间布局不能启动 | 将 QEMU 不兼容作为明确的 backend 能力限制；保留响应状态反馈，按目标语言使用原生覆盖构建对队列做独立回放 | 报告写明 QEMU 失败原因、原生覆盖工具与“队列回放覆盖”的采集范围；不把它称为 AFL campaign bitmap | Ergo IRC |
| `COV-08`（candidate） | 目标使用 JS 等需运行时探针的语言，或 daemon 的原生覆盖数据不能从 AFL helper 直接取得 | 按目标运行时选择 V8 coverage、GCOV 等原生采集器；campaign 和 smoke 分开采集，并把 helper 的 bitmap/crash/hang 单列 | 覆盖数据可映射到同一锁定目标版本；报告注明采集区间、文件/函数/行/分支等实际分母；缺失源码行数据时不推算 | Haraka、OpenSMTPD |
| `PLUGIN-01`（candidate） | 配置声明了运行时插件，但单节点/发行版启动方式可能不自动加载它 | readiness 之后查询插件实际状态；必要时通过本地管理接口显式启用，并用真实协议操作验证插件效果 | 配置文本、插件已加载、协议授权行为三项证据一致；不得只因配置含插件名就判定功能启用 | VerneMQ |
| `READY-01` | TCP listener 已接受连接，但应用协议服务仍可能未完成启动 | 用真实协议握手探测 readiness；TCP connect 只作为端口存活信号，协议成功响应作为 fuzz 启动门槛 | 预检收到预期应用层响应，超时保留日志并阻断正式运行；smoke 与正式 launcher 共用同一 readiness 检查 | EMQX、ejabberd XMPP、Apache Cassandra 5.0.9（用 CQL 查询断言 `system.local.release_version`）、YugabyteDB 2026.1.3.0 |
| `TOOLCHAIN-02` | AFLNet 的 LLVM pass 与当前 LLVM/Clang API 不兼容 | 在完整目标构建前做后端兼容性探测；若目标可由 AFL GCC/as 模式构建，则按 profile 切换并记录未使用的后端 | 插桩目标可启动；`afl-showmap` 或等效信号能观察到非空边覆盖，且构建/运行版本断言通过 | BIND 9 |
| `ORACLE-01` | 目标可能因插桩或适配改变协议行为 | 多次运行 reference 与 instrumented 目标，逐响应比较 transcript、退出状态和监听端口清理 | 不用 bitmap stability 替代业务协议等价性 | Asterisk、Cyrus、Dovecot、Kafka、FreeRADIUS |
| `BUDGET-01` | 启动耗时大、单样本可能跨越常规 timeout | 将启动/样本时间、fuzz 有效时长、内存限额分开测量并配置 | 超时 wrapper 退出时先检查 fuzzer_stats 和完成样本，避免误判为失败或完整成功 | Asterisk、Kafka |
| `STARTUP-01` | 网络目标每次执行需要启动或复位较慢的服务进程 | 先测应用层 ready 时间，再校准 AFLNet 启动等待；把等待值、每样本开销和有效 fuzz 时间分别存档 | 预检通过真实协议握手；启动等待不得被记作目标已稳定或提升覆盖的证据 | NanoMQ |
| `STARTUP-ARG-01`（candidate） | 新目标版本或容器镜像的启动参数、可执行文件路径可能与相邻版本不同 | 从实际二进制帮助/usage 核对参数和路径；在 readiness 重试前区分参数解析失败与服务启动慢 | 参数解析错误立即归类为 profile 配置错误；只有目标接受参数、运行版本断言和协议 smoke 通过后才进入 formal fuzz | TiDB v8.5.8：SQL 端口参数为 `-P=4000`，版本命令在 `/tidb-server` |
| `STABILITY-01` | AFLNet 初始种子出现 variable-path 警告或稳定度低于 profile 阈值 | 暂停自动“通过”判定；新进程重复相同种子，检查异步线程/计时器和配置差异；允许人工批准低稳定度探索轮但须标记降级 | stability 达到 profile 阈值才可用于稳定覆盖比较；未达标时保留正式轮证据并标 `unstable`/`needs_review`，不隐去 variable paths | NanoMQ、GStreamer RTSP Server、TigerVNC、ZLMediaKit |
| `STABILITY-02`（candidate） | 运行报告同时含稳定度、variable paths、路径数、位图和 queue cycle | 原样记录 `cycles_done`、`paths_total`、`paths_found`、`variable_paths`、`stability`、`bitmap_cvg` 和 crash/hang；短测与正式轮分开保存 | 不从 100% stability 推断队列已完整遍历，也不把零 bitmap 写成源码覆盖；低于 profile 门槛时标记探索性 | INN、Leafnode、Ergo IRC、UnrealIRCd、ejabberd XMPP |
| `REPLAY-01` | AFLNet 报告 crash/hang 或队列异常 | 在独立的新进程/实例中重放，并记录输出、退出码、进程状态和超时 | 至少按 profile 指定轮数复现才标记确认；否则保留为未确认候选 | NFS-Ganesha、Redis、Mosquitto、Pure-FTPd、Exim、OpenSSL、ZLMediaKit |
| `PROBE-01` | 使用受控 SIGABRT、DEBUG SEGFAULT 或临时 shim 验证检测链路 | 单独构建/标记 probe 数据，验证样本、注入标记和补丁撤回 | probe 统计与自然 fuzz 的 crash/hang 完全分栏 | Dovecot、InspIRCd、PostgreSQL、Redis、Kafka |
| `COV-02` | 需要报告队列样本覆盖 | 逐项回放队列并归档覆盖输出、错误、跳过项、服务端退出状态 | 分母与队列清单一致；覆盖差异与协议/构建差异分开解释 | Asterisk、Cyrus、Dovecot、Redis、Kafka、Mosquitto、UnrealIRCd |
| `REPLAY-02`（candidate） | 畸形协议样本会让目标重置连接或提前关闭 socket | 每个样本分别记录连接成功、响应字节、目标关闭、回放器错误和超时；目标侧关闭不能自动归类为回放失败或确认 crash | 所有队列样本都能对账；关闭样本保留其协议结果，基础设施错误与目标行为分栏 | Leafnode NNTP、MariaDB MySQL Classic、YugabyteDB 2026.1.3.0 |
| `TCP-COMMAND-PACING-01`（candidate） | 上游服务按单次 TCP `recv` 边界分派命令，或粘连多命令时无法稳定解析 | 从源码或最小对照实验确认接收边界；默认每个命令单独发送并等待响应，另将分片/粘连作为显式边界测试 | 正常 transcript 按目标预期顺序到达；不能让客户端粘包行为误判成协议 parser 不支持有效命令 | troglobit/uftpd FTP 2.17 |
| `FTP-DATA-CHANNEL-RESET-01`（candidate） | FTP active/passive data endpoint 在一次 LIST/RETR/STOR 后被服务端消费 | 每次数据传输前重新协商 PORT/EPRT 或 PASV/EPSV，并分别跟踪控制连接、数据连接和文件结果 | 一次性 endpoint 不被误当作可跨传输复用；每个 seed 的数据通道结果有单独记录 | troglobit/uftpd FTP 2.17 |
| `QUEUE-ENCODING-01`（candidate） | 网络 fuzzer 的变异 queue 文件保留原始 seed 后缀，但内容已改为带长度字段的内部格式 | 根据 fuzzer queue contract 与显式来源信息判定输入编码；对原始 seed 和变异 queue 分别做边界解析/round-trip 检查，不能只看扩展名 | 代表性 seed 与变异样本都按正确 framing 进入 replay；解码/发送字节数可核对 | AFLNet FTP 2.17：`.raw` 后缀保留在长度前缀 queue 名中 |
| `REPLAY-FORWARD-MALFORMED-01`（candidate） | 变异样本中的地址/端口字段无法用于回放器建立本地辅助数据通道 | 先记录辅助 endpoint 设置错误，再把原样变异控制输入发给目标；另记目标响应、超时与数据面是否建立 | endpoint 设置失败不会让 queue 项静默消失；目标输入计数、辅助通道错误和目标行为能分别对账 | troglobit/uftpd FTP 2.17 |
| `PERSISTENT-SANITIZER-REPLAY-01`（candidate） | 常驻网络服务在 campaign 中不退出，而 sanitizer（例如 LeakSanitizer）只在进程退出时汇报 | 将 fuzzer 的 crash/hang 计数与独立新进程 queue replay 的退出/sanitizer 结果分开；保留每例退出码和报告，并对 finding 做最小化或来源映射 | campaign 的零 crash 不能覆盖跑后退出时 finding；正式结论分别报告 in-run 计数、replay findings 和复现证据 | troglobit/uftpd FTP 2.17：campaign 0 unique crashes，队列 replay 19 LSan exits |
| `TRIAGE-03`（candidate） | 目标日志记录 decoder exception / `ArrayIndexOutOfBoundsException`，但 AFLNet 进程 crash/hang 与目标服务退出计数为零 | 对触发输入逐例记录响应、EOF/reset/timeout、服务 PID/重启状态和目标日志异常；候选至少在新实例重复回放，并于后续 testcase 或独立 probe 检查服务健康 | 服务进程退出才计进程 crash；单连接异常与服务端异常日志作为独立安全/可靠性 finding。记录异常调用点与可复现语料，不能因 `unique_crashes=0` 将其漏报，也不能把所有异常日志直接算成 crash | Apache Cassandra 5.0.9：18 个 fuzz 日志 decoder exception；3 个保存样本在新实例 3/3 触发 opcode 越界异常，服务仍可用 |
| `KNOWN-FINDING-FILTER-01`（candidate） | native fuzz target 已有可复现的 parser 异常，且评测决定继续探索其他输入 | 保存原样 reproducer 和调用栈；仅按异常类型与精确目标调用点做窄过滤，逐类别计数，其他异常保持 fail-fast；已知异常另行重放 | filter 与已复现 finding 一一对应，formal 报告列出事件计数并明确说明“带已知异常过滤”，不得写成无崩溃；filter 不可覆盖新异常 | Apache Kerby 2.1.2 |
| `PARSER-CONTEXT-RESET-01`（candidate） | parser API 需要调用方提供 session、配置或输出对象，单个字节缓冲区不足以定义 testcase | 从目标 API/源码识别每例所需上下文和释放责任；默认每例建立独立上下文，另以同一输入重复调用验证是否存在跨例状态依赖 | 初始语料与重复回放均无泄漏/状态污染；若复用上下文，须以对照测试证明等价并明确重置逻辑 | Net-SNMP 5.9.5.2：`snmp_parse()` 每例使用新的 `netsnmp_session` 和 `netsnmp_pdu` |
| `FUZZER-CWD-WRITABLE-01`（candidate） | fuzzer 的 fork worker、引擎日志或 crash artifact 以当前工作目录为相对输出位置 | 把工作目录显式设为结果挂载中的专用可写目录；正式轮前用同一运行用户验证目录写入和引擎日志创建 | 预检日志/产物路径可写且正式结果可对账；失败时在目标尚未 fuzz 前阻断，不得把启动失败当成零崩溃通过 | Net-SNMP 5.9.5.2：首轮 `-fork=1` 预检因默认工作目录不可写、无法创建 `fuzz-0.log` 而提前失败 |
| `PROC-01` | 服务端在 accept 后 fork/exec 会话进程，覆盖可能落在 AFL 未监控的子进程 | 探测监听进程与会话进程的关系；选择保留连接会话在监控目标内的适配，仅作用于 fuzz 变体 | 用真实会话确认状态反馈来自处理客户端请求的进程；参考版生命周期保持独立对照 | vsftpd |
| `PROC-02`（candidate） | 目标服务不能直接作为 AFL forkserver target，但仍需逐样本重启 AFL 管理进程 | 可用小型插桩 helper 只承担 AFL forkserver 生命周期，同时让协议服务作为独立进程；把 helper bitmap/crash/hang 与目标响应状态、目标原生覆盖分开记账 | 用真实协议请求证明 AFLNet 流量抵达服务；目标退出/覆盖刷新可独立验证；helper 的零值不得填充目标指标 | MediaMTX、VerneMQ、Haraka、OpenSMTPD、xrdp |
| `LIFECYCLE-02`（candidate） | AFLNet `-K` 要求目标对每个 testcase 结束，但上游示例忽略 SIGINT/SIGTERM | 优先在 harness/示例主循环增加最小、可哈希的信号退出处理，不改变协议库逻辑；精确应用补丁并重建 | 连续多次执行后端口可重绑定、服务退出为正常/预期状态，真实协议 smoke 仍通过 | GStreamer RTSP Server |
| `FRAME-02` | 协议适配器按 CRLF/CR/LF 等分帧，畸形输入可能包含裸分隔符 | 从 AFLNet parser 与服务端读取逻辑读取实际边界；回放器只按协议边界切分，并原样保留裸 CR/LF 字节 | 正常、截断和裸分隔符语料都通过边界测试；回放器与 fuzzer 的消息序列一致 | vsftpd |
| `MODBUS-MBAP-BOUNDARY-01`（candidate） | TCP 协议以 MBAP 长度界定 ADU，单次 `recv` 可能包含半帧、单帧或多个粘连帧 | 按 MBAP 头中的 Protocol ID 与 Length 增量取帧；完整有效 ADU 才可作为 live seed，pipeline、错误长度与截断分别标记；明确 parser 输入是网络 chunk 还是完整 testcase buffer | 单测覆盖空输入、长度边界、多个粘连 ADU 和截断；若服务/harness 会分片读取，再测试分片头/体；固定 seed 在真实服务可重放，合法和负例分栏 | libmodbus 3.2.0；modbus-tk 1.1.5 |
| `EXIT-01` | 目标以正数非零退出，或只有部分队列在某个构建变体上退出 | 将退出码、信号、ASan 诊断、协议回复和 AFL crash 计数分列记录；保留候选并跨变体复放 | 不把所有非零退出自动算 crash，也不因 AFL crash 为零而丢弃异常退出证据 | vsftpd |
| `COV-03` | 覆盖率目标通过 `_exit()`、`_Exit()` 或直接信号结束进程 | 检查目标的终止路径；为 coverage 变体提供只用于覆盖刷新的正常退出路径，并验证 `.gcda` 非空 | 队列回放前后计数文件变化，覆盖报告非空；该适配不进入 reference/AFL 构建 | vsftpd |
| `ASAN-01` | 上游对进程设置较小的 `RLIMIT_AS`，而 ASan 需要大块虚拟地址空间 | 读取进程限制；只在 ASan/fuzz profile 中允许显式覆盖虚拟内存限制 | reference 保留上游行为；instrumented 变体能完成真实 smoke，限制差异写入构建锁 | vsftpd |
| `DEP-01` | 上游构建脚本按单一 `/usr/lib` 路径查找共享库，但发行版采用 multiarch 目录 | 从包清单和文件系统发现实际库路径；用透明兼容链接或构建参数适配，不复制不匹配的运行时库 | reference、AFL 和 coverage 变体均干净链接并通过启动 smoke | vsftpd |
| `DEP-02`（candidate） | 最小基础镜像没有 CA bundle，导致 HTTPS 包索引无法验证；包管理器需要先安装 CA | 优先在首个网络请求前加入可信 CA；若基础镜像无法获得 CA，使用固定快照仓库并保持包管理器的 Release 签名校验；若后续还需要 HTTPS，安装可信 CA 后恢复 HTTPS | 包源和快照时间写入 build lock；不关闭包签名校验，也不设置允许未认证安装 | ejabberd 26.09 |
| `TRIAGE-01` | 输入无响应或正常关闭但未收到协议消息 | 联合判断客户端响应、服务端存活、退出码、信号和 watchdog；对无连接状态的 UDP 服务，在候选输入后发送独立有效健康查询 | 只有进程异常退出或目标无法恢复服务并经重复复放确认时才归为目标异常；单次静默保留为候选 | Redis、Mosquitto、BIND 9、OpenSIPS、Kea |
| `TRIAGE-02`（candidate） | AFLNet 将 TCP 请求列为 hang 候选，但尚未证明服务进程或协议服务失去响应 | 每个候选在全新实例中用官方 replay 工具重放；记录首字节/响应、超时、目标进程状态，并另发有效协议健康请求 | 进程仍存活且健康请求正常时，只能记为单连接无响应/请求级超时候选；只有重复验证进程或服务不可恢复才升级为服务 hang | ZLMediaKit、ejabberd XMPP |
| `TRIAGE-04`（candidate） | AFLNet 报告 no-response/hang，但目标可能返回 HTTP/1 错误等非预期协议响应 | 在全新目标实例重放原样本，保存原始 response bytes、预期协议帧计数、目标输入后存活状态及受控清理退出码 | 将有效的 HTTP/1/错误响应与目标存活、异常退出、服务不可用分开统计；仅当进程异常终止或独立健康探针确认服务不可用时升级为目标 process/service hang | Apache HTTP Server 2.4.71：3 个 AFLNet hang 样本均返回 HTTP/1.1 400、0 个 HTTP/2 response frames，服务仍存活并以退出码 0 清理 |
| `TIMEOUT-02`（candidate） | 协议需要多轮协商/握手，单条样本耗时显著高于简单请求（如 RFB 初始化） | 从完整协议 smoke 校准正式单样本 timeout；把服务 readiness、协议握手时限和 fuzz 样本 timeout 分开配置 | 正式轮有完整有效时长和协议前后 smoke；若 stability 或响应深度不足，标记探索性 profile，不能拿短测吞吐代替正式结果 | TigerVNC |
| `SCOPE-03`（candidate） | profile 的协议握手只覆盖连接协商/安全选择，尚未进入认证、会话或业务层 | 从 adapter、响应状态图和 smoke transcript 明确已覆盖的最后一层与排除项；报告避免用协议名称暗示超出实际范围 | 状态图和真实请求响应共同证明范围；未执行的后续层写入 `excluded_features`，不推断其覆盖或稳定性 | xrdp、ejabberd XMPP |
| `UDP-01` | UDP 候选超过 IPv4 单数据报载荷上限，或 harness 报告 EMSGSIZE | 按传输上限检查候选是否可原样发送；不可发送时记录字节数与错误，不要静默截断后仍称为原候选复放 | 不可发送的候选不得算作已复现或确认 hang；仍可独立记录目标就绪和有效健康探测结果 | OpenSIPS |
| `UDP-02` | UDP 服务提供 raw、普通 UDP、relay 等不同数据路径，或响应返回到固定端口 | 从实际配置/源码判定目标 socket 模式与响应地址；在隔离 profile 中配置有效 relay 地址、源端口和必要 capability，并让状态反馈收到真实响应 | 用真实服务重复验证完整请求/响应 transcript；仅能发出 UDP 数据报而收不到协议回复时不进入正式状态模糊测试 | Kea |
| `WRAP-01` | AFLNet 目标需用 shell launcher 设置运行库路径或执行前置准备 | launcher 最终 `exec` 实际插桩 ELF；只有确认 launcher 链、forkserver 握手和覆盖反馈后，才允许跳过脚本/ELF 预检 | 记录真实服务进程和非空插桩/状态证据；不得把未插桩 wrapper 的启动成功当作目标覆盖 | Kea、NanoMQ |
| `CALIB-01` | 单样本耗时较长或种子较多，AFL 初始化/校准可能占据正式预算 | 分别记录 dry-run/校准耗时、超时跳过种子、实际 fuzz 区间和完整请求时长；短测可使用精简语料，但正式轮仍使用代表性语料 | `start_time`/`last_update` 对账通过，启动与正式变异时间不混报，跳过语料和未完成 cycle 有明确记录 | BIND 9、OpenSIPS、Kea |
| `MAIL-01`（candidate） | 邮件协议语料含多行响应、用户数据或长度标记字面量 | 根据协议状态和字节长度识别命令、响应、正文及字面量；保留截断尾部，避免把正文中类似命令的行当成新请求 | 用 CRLF 边界、点终止符、点填充、`{N}`/`{N+}`、内含 CRLF 的正文和截断字面量做 parser 单测；状态 ID 需可复核 | Courier POP3/IMAP、Cyrus POP3；Dovecot POP3 |
| `MAILBOX-01`（candidate） | 邮箱服务在多个 testcase 间保留认证、消息删除或邮箱选择状态 | 在每个 testcase 前恢复固定邮箱快照或重建 Maildir，并记录 mailbox/user/权限与 reset hook | 同一状态种子重复运行结果一致；`DELE`/`RSET`、读取消息和后续 testcase 互不污染 | Courier POP3/IMAP、Cyrus POP3；Dovecot POP3 |
| `IMAGE-01`（candidate） | 一个服务镜像承载多个协议 profile，或镜像层/BuildKit cache 占用受限磁盘 | 分离 profile、语料和结果目录；所有共享 profile 完成且证据打包校验后再删除镜像的全部标签，并清理构建缓存 | 删除前记录运行镜像 ID；删除后核实无容器/标签残留及磁盘回收量 | Courier POP3 与 IMAP；Cyrus POP3；Dovecot POP3 |
| `COMPOSE-IMAGE-ENV-01`（candidate） | Compose 的 `image:` 来自非默认 `.env` 文件（例如 `images.env`） | 所有 `compose config/build/run` 命令显式传入同一 `--env-file`；保存解析后的服务镜像引用并与 source lock 对照 | resolved image 与锁定 tag/digest 一致后才允许运行；若误生成同项目默认 tag，先枚举容器、tag 和 image ID，再按精确对象清理 | Apache HTTP Server 2.4.71：漏传 `--env-file images.env` 时 Compose 生成 `apache-http2-benchmark-fuzz:latest`，随后与专用 tag 一并精确清理 |
| `LIFECYCLE-03`（candidate） | 长时间 fuzz 由交互工具或会话启动，任务会话可能先于 benchmark 结束 | 让 campaign 在独立容器中运行；记录容器退出状态、wrapper 状态和 fuzzer 实际时长，结束后检查结果文件 | 必须同时有完整 `fuzzer_stats`、预期时长和结束状态；缺少结束状态或时长不足时标 `incomplete`，不得打包成正式轮 | Courier IMAP、Cyrus POP3、Dovecot POP3、UnrealIRCd、ejabberd XMPP |
| `CLEANUP-01`（candidate） | 独立 benchmark 的结果包与 SHA-256 已通过校验，运行容器和专用镜像不再用于其他 profile | 记录容器名、image tag、image ID 和镜像报告大小；只删除该轮精确容器及镜像，保留源码、原始结果和交付包；禁止使用宽泛 prune 清理 | 校验包后再清理；完成后按容器名和 image ID 确认对象已消失，并记录删除结果 | ejabberd XMPP、YugabyteDB 2026.1.3.0、NATS Server 2.15.3 |
| `IMAGE-RETENTION-01`（candidate） | digest-only pull 在本地只显示为 `<none>`，悬空镜像清理可能误删仍计划使用的目标或下一 profile 基础镜像 | 保持 manifest digest 在 source lock；构建/准备期间给相同 image ID 增加有语义的本地保留标签；执行 prune 前按 image ID 与活动 profile 核对；交付后按精确标签删除 | 核对保留标签和 digest 指向同一 image ID；清理后确认已完成协议镜像消失、未完成 profile 镜像仍存在 | YugabyteDB 2026.1.3.0、ZooKeeper 3.9.7：digest-only ZooKeeper pull 被 prune 移除后重新拉取并固定本地标签 |
| `PACK-02`（candidate） | 多协议基准案例需要积累给通用自动化框架的经验 | 每个协议 ZIP 只保存自身可复现实现、构建、验证和结果；将跨协议规则和案例证据归并到单独的共享经验库 | ZIP 和汇总经验库边界清楚；经验库中的每条规则可定位到案例与证据，不复制成每包一份 | 本批邮件协议交付 |
| `DICT-01`（candidate） | AFL 字典需要 CR、LF、NUL 等协议控制字节 | 用 `\xNN` 文本转义表达控制字节；静态拒绝字典中的原始控制字节和 AFL 不支持的 C 风格转义，并由 AFL 预检实际加载字典 | 源文件可跨平台校验；AFL token 数量、目标参数解析、dry-run 和状态图均可验证 | Cyrus POP3；Dovecot POP3；NATS Server 2.15.3 |
| `NATS-CAPABILITY-01`（candidate） | 协议扩展只有在客户端 CONNECT/HELLO 明确声明能力后才可用 | 从协议握手中发现能力协商字段；在有效种子和 smoke client 中显式启用 fuzz 范围所需能力，再发送依赖该能力的命令 | 正式 smoke 应验证协商成功、扩展请求被处理并返回预期响应；不能仅凭服务端版本宣称功能覆盖 | NATS Server 2.15.3：HPUB 需要 `CONNECT` 声明 `headers: true` |
| `AUTH-REALM-01`（candidate） | SASL、passwd-file 或外部认证服务对用户名追加默认 realm/hostname | 从实际认证配置和日志确认 realm；分别验证构建期初始化账户与运行期账户，不假定容器 hostname 恒等于 `localhost` | 有效登录和邮箱读写通过；无效凭据明确拒绝；认证身份与 realm 被记录 | Cyrus POP3 |
| `BUILD-LIFECYCLE-01`（candidate） | 构建阶段启动临时服务以创建种子邮箱或快照 | 把服务启动和快照创建放在隔离的单个构建步骤中；记录服务日志和快照校验值，避免宽泛 `pkill` 操作其他进程 | 生成的用户/邮件目录可复核且可重复；失败日志保留，后续构建阶段不依赖遗留服务 | Cyrus POP3 |
| `PROC-03`（candidate） | AFLNet 网络 target 派生实际处理请求的 daemon/worker | 使用 AFL 插桩 supervisor 启动 daemon 子进程；关闭子进程继承的 forkserver 管道，转发停止信号并用 parent-death signal 清理服务进程组 | 真实协议会话能触达 worker；每 testcase 后端口和进程组清理；状态反馈和 coverage 来源分别核对 | Courier POP3/IMAP；Dovecot POP3 |
| `BUILD-03`（candidate） | 源码归档可能与 Git checkout 具有不同的 Autotools 生成文件 | 先检查归档是否已有 `configure`、`Makefile.in` 和 bootstrap 脚本，再选择直接配置或再生成 | 不能假设发布归档含 `autogen.sh`；配置脚本和源码哈希需写入构建记录 | Dovecot POP3 |
| `BUILD-TARGET-CLOSURE-01`（candidate） | 上游全量构建失败，但 harness 只链接其中少数 parser/library 组件 | 从 harness 符号、调用入口和链接依赖推导最小目标闭包；按依赖顺序构建该闭包，并将代码生成工具的 build-only sanitizer 设置与最终 runtime 设置分开 | 所有直接依赖和被排除组件均有依据；干净构建可链接并运行目标，runtime sanitizer 未被放宽；不得把未经分析的构建错误简单绕过 | Heimdal 7.8.0 |
| `SEED-CROSS-IMPLEMENTATION-01`（candidate） | 当前实现的官方有效语料不足，兼容实现含有明确交给同类 decoder 的协议样本 | 从兼容实现的官方测试或协议 fixture 选取字节级样本；保存来源实现/版本、路径、原始哈希、目标 decoder 期望的消息方向与所有格式转换；只做测试 helper 实际执行的可证明转换 | 目标 harness 消费的最终字节可由来源 fixture 和确定性转换复现；禁止自行补字段后仍标作官方有效种子，禁止把其他实现语料的有效性泛化成目标实现已验证 | Heimdal 7.8.0：Kerby 2.1.2 AS-REQ/TGS-REQ codec tests |
| `PFB-SRC-01` | 刷新 ProFuzzBench 目标上游版本，来源可能是 Git 或发行归档 | Git 固定完整 commit；归档固定 SHA-256；无稳定版时记录快照日期和来源 | 重建前核对源码身份与锁定值；报告版本与目标一致 | 13 个 ProFuzzBench targets |
| `PFB-PATCH-01` | 旧适配补丁遇到新源码版本 | 检查补丁对应的当前源码位置、构建目录和上游已吸收的改动；只保留仍需要的变更 | 所有目标变体在当前源码上干净应用并构建；不得用模糊匹配掩盖漂移 | forked-daapd、DCMTK、Exim、OpenSSL |
| `PFB-TOOLCHAIN-01` | LLVM/AFLNet/StateAFL 版本变化导致编译器或链接选项不同 | 按目标变体保存编译器、插桩后端和链接选项；检查弃用参数与静态 tracer 的 PIE 约束 | 编译成功之外，还需验证目标启动和插桩信号可见 | Live555 |
| `PFB-RUNTIME-01` | 版本升级改变二进制路径、配置键、端口、证书或共享库目录 | 从新版本构建结果生成启动配置，不复用未经验证的旧路径；记录实际服务端口与依赖 | 容器 smoke 检查监听端口、配置/证书可读、实际二进制路径和版本断言 | LightFTP、OpenSSH、Exim、forked-daapd |
| `PFB-VALIDATE-01` | 使用时限包装器或自动日志解析器做长时间运行检查 | 分开记录 fuzzer 实际运行时长、容器退出码、`fuzzer_stats`、队列数和异常计数；临时日志使用唯一文件名 | 只有运行时长与落盘统计都对账后才判定完成；覆盖率回放单独列为验收阶段 | 13 个 ProFuzzBench targets |
| `HARNESS-01` | libFuzzer 目标每次调用会创建线程、服务或保留可变全局状态 | 检查线程间信号是否原子化；每次输入开始时复位全局状态，并在返回前关闭 socket、停止并 join 线程、释放服务对象 | 同一有效种子连续至少 10 次运行；无遗留线程、跨样本状态污染或 sanitizer 报告 | open62541 |
| `LIBFUZZER-01` | 单个测试单元可能因目标初始化、累计资源或状态导致 timeout/OOM | 保存候选；优先独立新进程重放；当 libFuzzer 支持 fork 模式时用单 worker 隔离慢样本，并记录 `ignore_timeouts`、作业数和父进程总时长 | 候选按规定次数复放分类；父进程日志、工期、退出码和候选计数都对账；不得把被忽略的 timeout 隐去 | open62541 |
| `SCOPE-02` | 上游 corpus 来源于多轮协议会话，但 fuzz target 每次只接受一个消息片段或字节流 | 读取 `LLVMFuzzerTestOneInput` 和传输实现，确认每轮是否重建连接/服务、是否读取响应、是否保留会话；按真正执行的单元建立语料 profile | 报告区分完整上游语料、正式使用的代表集、目标实际会话深度，以及 libFuzzer counters 与源码行覆盖 | open62541 |
| `MYSQL-COMQUERY-01`（candidate） | MySQL Classic 的 SQL 请求使用 COM_QUERY 命令字节和三字节长度前缀 | 生成 payload 时只编码 0x03 命令字节与 SQL 原始字节，不额外附加 NUL；用真实服务 smoke 验证封包 | packet 声明长度等于实际 payload 长度；有效 SQL 通过且带尾随 NUL 的差异有 parser/协议测试 | Vitess v24.0.5 |
| `SERVICE-ENDPOINT-01`（candidate） | 单容器或单节点镜像同时启动协议前端、backend 和控制端口 | 从启动参数、服务日志及运行时端口映射建立 endpoint 角色表；把 AFLNet 连到 client-facing frontend | 版本断言和实际协议 smoke 均在指定 frontend 通过；backend/control listener 不得被误当作用户协议入口 | Vitess v24.0.5 |
| `PACK-01` | 生成最终独立协议单元或汇总包 | 验证 README 入口、脚本、锁文件、结果、清单和 SHA-256 覆盖范围 | 引用缺文件、校验失败或证据不全时交付状态不得为 complete | PostgreSQL、全体 |
| `PACK-03`（candidate） | 结果树含多次预检、失败尝试或 UID 映射造成不可读的旧文件 | 用验收清单显式声明本轮接受的输入、构建日志、formal、replay 和 post-smoke 路径；不要递归打包所有历史 `results/` 文件；必需证据不可读时报告阻断并修复权限或使用受控读取路径 | 每个必需项均存在、可读取并进入 ZIP；旧失败目录不覆盖或冒充正式结果；ZIP test、侧车 SHA-256 和包内清单通过 | NATS Server 2.15.3：递归归档触及不可读的旧预检目录，改用显式验收路径后校验通过 |
| `ARTIFACT-ROLE-01`（candidate） | 同一上游仓库分别发布核心库、工具模块和完整可执行发行包，版本号或发布时间不同步 | 按 fuzz 目标要求的可执行入口解析 artifact family；分别记录核心模块和完整工具包的版本/来源，不以最高模块版本代替可运行目标，也不混装不同发布版本 | 从指定完整包启动目标，运行时版本断言与包版本一致；若最新核心模块没有对应可执行包，标记版本差异并转人工复核 | dcm4che：`dcm4che-core` 5.36.0 与完整 `storescp` 二进制工具包 5.35.2 |
| `AFLNET-DIRECTIONAL-PARSER-01`（candidate） | AFLNet 声称支持某协议，但 request framing 与 response-state extraction 实际由不同 parser 路径处理 | 分别审查并锁定请求切帧器和响应状态提取器；需要时只替换不足的响应提取器，沿流边界重组多条协议 PDU | 单测覆盖一条/多条完整 PDU、合并接收和截断尾部；真实协议 smoke 与 queue replay 能解释响应状态；helper bitmap 不冒充目标源码覆盖 | dcm4che 5.35.2 DICOM UL/TCP |
| `AFLNET-ZERO-REGION-01`（candidate） | AFLNet 的通用协议解析器对空输入、只有分隔符的输入或其他边界输入返回零个 message region，后续状态历史更新会直接终止 fuzzer | 对零 region 安全跳过 KL/message-history 更新，但仍把原始输入交给目标；单测覆盖空缓冲区与分隔符-only 缓冲区，并在固定时长 preflight 中确认 fuzzer 继续运行 | 边界输入不会令 AFLNet 提前退出；预检能得到真实 target response/timeout 结果，且这种 parser 修复不被记录为目标 crash | SSDB 1.9.9：空/LF-only region 崩溃路径及修复后的 60 秒 preflight、30 分钟正式轮 |
| `IMAGE-CLEANUP-ALIASES-01`（candidate） | 专用目标镜像同时保留本地 tag、上游 RepoDigest 或多个 registry alias | 删除前枚举 image ID 的所有 RepoTags/RepoDigests 与容器引用；只移除已验收目标的精确别名，删除后复查空间与共享基础镜像 | 目标所有别名和容器均消失、共享 builder 仍存在；删除失败时先解除确认过的别名，不用宽泛 prune 或未经检查的 force | dcm4che 5.35.2：目标基础镜像由本地 benchmark tag 和固定 Eclipse Temurin digest 两个引用共同保留 |
| `CLEANUP-UNTAGGED-01`（candidate） | 已验收镜像/容器清理后仍有同一构建留下的无标签中间镜像或失败容器 | 结合 run/build label、image history 和 container inspect 建立精确归属与引用图；保存删除前证据后按具体 container/image ID 清理，复核系统基础镜像 | 只清理已证明属于当前 profile 的对象；删除后目标 ID 和容器引用为零、共享带标签基础镜像仍在，ZIP/SHA 更新校验通过；不运行全局 prune | Libreswan 5.4.1、Apache Kerby 2.1.2、Mbed TLS 4.2.0 |
| `CMAKE-LANGUAGE-SET-01`（candidate） | CMake target 使用 C 源文件，但顶层 `project()` 还声明 CXX 或其他语言 | 读取顶层 project language 声明并让 CMake configure 验证完整编译器集合；不得只按 fuzz harness 文件后缀配置编译器 | 配置日志中每个声明语言均检测成功，正式编译使用的编译器身份可核对；缺语言时在 fuzz 前标记 build/profile failure | freeDiameter 1.6.0：`libfdproto` 是 C target，但 upstream top-level configure 需要 C 和 C++ 编译器 |
| `PARSER-BUFFER-OWNERSHIP-01`（candidate） | parser API 可能在成功和失败返回时采用不同的输入缓冲区所有权 | 从 API 文档/源码确认每种返回路径的所有权；每 testcase 使用独立缓冲区，并在 success-transfer 与 error-retain 分支分别释放 | ASan/UBSan 对初始与最终语料复放无 double-free、use-after-free 或 leak；如果无法确认所有权，阻断自动生成 harness 并转人工核验 | freeDiameter 1.6.0 `fd_msg_parse_buffer()`：成功时 buffer 交给消息对象，失败时由调用方回收 |
| `BUILD-METADATA-EXPORT-01`（candidate） | 工具链锁、编译器版本或构建清单只写在临时 Docker image 内 | 把版本文件直接写入结果挂载，或在删除 image 前 `docker cp` 到正式结果目录；哈希并纳入单项交付包 | image 清理后仍能从交付物核对实际 compiler/CMake/package lock；锁文件缺失时明确标记 package-lock incomplete，不宣称 bit-for-bit reproducible | freeDiameter 1.6.0：`toolchain-lock.txt` 在临时 image 中生成但未导出，清理后不在交付包 |

| `DTLS-SEED-COMPAT-01`（candidate） | DTLS seed 由不同实现、不同证书类型或不同 cookie 策略生成 | 优先从目标实现的 native client 捕获 ClientHello；分别验证 record framing、真实 handshake、响应状态和 echo；记录 cookie/profile 配置 | 原始种子通过目标协议握手，并在 AFLNet dry-run/state feedback 中可见；仅满足通用 DTLS 结构不能证明目标兼容 | GnuTLS 3.8.13：TinyDTLS ClientHello 被目标以证书类型不支持拒绝 |
| `UDP-LISTENER-PROBE-01`（candidate） | readiness 通过 headerless `ss -lunH` 判定 UDP listener | 按实际命令输出解析字段，local address/port 与 peer address/port 分开；为容器 iproute2 版本做列映射测试 | 使用探针前后对照已知监听/关闭状态；仅匹配 local endpoint，不能匹配 `0.0.0.0:*` peer 列 | GnuTLS 3.8.13 replay：local endpoint 位于 split 后索引 3 |
| `DTLS-REPLAY-WINDOW-01`（candidate） | UDP replay helper 发送一条 DTLS record 后等待响应 | 根据目标预检测量网络/crypto 延迟；首次响应使用有界初始窗口，并在有响应时延长 quiet window；逐样本落盘 response states | 目标原生有效 ClientHello 在 replay 中可观察到响应；窗口参数写入报告，超时与无响应分开分类 | GnuTLS 3.8.13：40 ms 单次 recv timeout 漏掉有效回复；250 ms 初始窗口与 150 ms quiet window 收到 1,397 个响应 datagram |
| `REPLAY-STRUCTURE-TRIAGE-01`（candidate） | fuzz queue 可能含长度损坏、截断或无法切帧的输入 | 在 send 前分类 parse error，保留样本 ID/哈希并单列计数；只对可解析样本启动目标回放，不把 parser rejection 计作目标 crash | 报告同时给出总样本、解析可回放数、结构错误数、目标 readiness/存活和 transport/crash events；任意未分类异常阻断通过 | GnuTLS 3.8.13：574 条中 128 条 record-boundary parse error，446 条有效样本均完成目标回放 |
| `CAMPAIGN-SUPERVISION-01`（candidate） | 长时 fuzz 运行依赖交互式 terminal/session 生命周期 | 将 deadline supervisor、进程组信号收尾、console log 与 `fuzzer_stats` 落盘独立管理；runner 在 UI/terminal 闲置时仍持续存活 | 以 supervisor JSON、进程退出码和 `fuzzer_stats` 时间跨度共同断言达到配置时长；会话中断的 partial run 不计为正式结果 | GnuTLS 3.8.13：首轮 terminal idle 导致约 2 分钟的 partial run，保留并确认不合格；持续保活后正式轮达到 1,800 秒 |
| `GO-FUZZ-CORPUS-01`（candidate） | 目标语言为 Go，采用 `go test -fuzz`，其发现语料写入 Go fuzz cache 而非 AFL/libFuzzer corpus 路径 | 识别并导出 `GOCACHE/fuzz` 中 Go fuzz v1 编码条目；提供能解码并逐个调用同一 parser 的 replay harness；保留初始 corpus 与新增 corpus 来源 | 新建 Go 测试进程和干净容器都能对账并回放最终 corpus；不能只归档初始 seeds 或只保存数量 | go-diameter v4.6.0：26 个初始种子加 104 个新 interesting 条目，正式最终 130/130 回放 |
| `GO-FUZZ-METRICS-01`（candidate） | 报告使用 Go 内建 fuzz engine，而既有模板默认要求 libFuzzer/AFL 的 cov、ft、cycles 或用户指定 PRNG seed | 记录 Go 自身的 elapsed、execs、exec/s、new interesting、worker/并行度与 Go toolchain；明确 Go CLI 的 seed 控制能力和覆盖指标边界 | 不从 corpus novelty 推导源码行覆盖率，不伪造 `cov/ft` 或引擎 seed；正式日志与版本/模块锁可复核 | go-diameter v4.6.0：30 分钟 33,205,127 executions、104 new interesting；未报告 libFuzzer `cov/ft`、ASan/UBSan 或用户可控 seed |
| `FRAME-STREAM-BOUND-01`（candidate） | parser 接收 TCP stream bytes，单个 fuzz input 可能包含多个协议帧或合法帧后的残余字节 | 按协议长度字段循环读帧，设置每 input 最大帧数与单帧最大长度；每次 testcase 用新的 reader/状态，并记录逐帧消费量与剩余字节 | 用单帧、拼接多帧、截断头/AVP、长度偏小/偏大、有效帧后垃圾尾部测试边界；每个输入必须有一致的 consumed/rejected 分类 | go-diameter v4.6.0：每输入最多8帧、单帧长度上限65,535字节；逐个记录 frame 数和是否完整消费 |
| `BASE-IMAGE-DIGEST-01`（candidate） | Dockerfile 基础镜像只写可变 tag，但构建报告要支持复现 | 从实际构建日志记录 tag 解析到的 digest，将该 digest 固定回 Dockerfile，再确认 digest-pinned rebuild 使用同一 image ID | digest-pinned 重建成功且其 image ID 与正式测试镜像一致；否则需重跑或标记交付构建配置与测试镜像不一致 | go-diameter v4.6.0：正式构建解析到 Go 1.26.0 Bookworm digest；固定后重建复用同一镜像 ID |

`PFB-*` 是从同一套 ProFuzzBench 目标集归纳的候选规则，尚未证明可直接跨基准框架通用。框架应先把它们实现为可解释的检查与决策，再用不同仓库和构建系统做回归验证。

## 框架 profile 建议字段

框架可以把每个实现的差异放在配置 profile 中，并让上述规则为 profile 生成检查项。下面是字段模板，不是可直接运行的目标配置：

```yaml
schema_version: 1
profile_id: protocol-implementation-version
scope:
  protocol: required
  transport: [tcp]           # 明确 tcp / udp / unix 等范围
  protocol_versions: []      # 例如 MQTT 3.1.1、MQTT 5.0
  excluded_features: []
implementation:
  name: required
  version: required
  upstream_release: required
source:
  kind: git | archive | binary_release
  revision: required
  sha256_or_sha512: required
  submodules: []
runtime_identity:
  image_digest: required
  version_assertions: []      # 在真实目标内执行的版本断言
build:
  variants: [reference, afl, coverage]
  toolchain: required
  dependencies: []
  enabled_features: []
protocol_adapter:
  framing: required
  state_extractor: required
  malformed_tail_policy: preserve
  seed_manifest: required
lifecycle:
  launcher: required
  run_as: required
  reset_strategy: restart_process | reset_state | recreate_workspace
  network_mode: required
instrumentation:
  afl_backend: required
  coverage_backend: required
  coverage_artifacts: []      # source tree、object dir、JAR 等
  sanitizer_policy: enabled | unsupported_with_reason
validation:
  smoke_cases: required
  transcript_repetitions: 10
  fuzz_seconds: 1800
  per_input_timeout_seconds: required
  replay_repetitions: 10
  expected_outputs: []
artifacts:
  required_files: [lock, report, replay_results, coverage, checksums]
  experience_rule_ids: []
```

字段 `required` 表示应由项目 profile 填入；未知字段必须保留为待人工判定，不应用默认值伪造通过。

## 新经验条目的结构

每个成功基准化案例可以写入一条或多条规则候选，但先把可迁移的触发条件和动作写清楚，再追加原协议证据。建议记录：

```yaml
rule_id: NEW-01
trigger: 何种仓库/构建/运行特征会遇到该问题
observation: 可复核的失败信号或成功信号
cause: 已验证的根因；未确定时标记 hypothesis
framework_action: 自动框架可执行的检测、决策或提示
acceptance_gate: 如何验证动作有效
fallback: 自动化无法判定时的处理
limits: 规则不适用的条件
case: 协议/实现/版本
evidence: 结果文件、命令输出或校验值
```

新增经验只有在案例证据可复核、自动动作可表达、适用范围有边界时，才从 `candidate` 提升为框架规则。规则应通过新的协议案例回归后再标记为 `validated`。

## ProFuzzBench 更新目标案例

这一组只记录 ProFuzzBench 现有目标的上游版本刷新、构建/启动适配和运行验证，不是前述 12 个独立协议交付包。13 个目标各以单 CPU 运行 AFLNet 约 2,400 秒，容器退出码均为 0，未报告 unique crash。该轮跳过了覆盖率队列回放，所以不能据此宣称覆盖率验收完成。源码版本、完整 Git commit 或归档 SHA-256 见 [`UPSTREAM_VERSIONS.md`](../../profuzzbench-updated/subjects/UPSTREAM_VERSIONS.md)，运行和异常复放记录见 [`AFLNET_40MIN_VALIDATION.md`](../../profuzzbench-updated/subjects/AFLNET_40MIN_VALIDATION.md)。

| Target / 版本 | 对自动化框架有用的适配信号 | AFLNet 运行与异常复核 |
|---|---|---|
| forked-daapd 29.3 | 当前依赖链需要 `libprotobuf-c` 开发包和编译器；旧 parser 生成目标已不应由 Automake 重复驱动。框架应从新版本构建错误和上游构建规则更新依赖/目标发现。 | 2,400.035 秒；0 crash、0 hang |
| DCMTK 3.7.1 | 配置路径改用 `OFString` API；AFL/StateAFL 编译器选择要传给构建目录中的 CMake 调用。框架需区分顶层配置参数与子构建参数。 | 2,401.154 秒；0 crash、0 hang |
| dnsmasq 2.93 | 固定 SURF PRNG 状态并从校验过 SHA-256 的发行归档构建；确定性随机化和来源完整性应分别记录。 | 2,400.011 秒；0 crash、0 hang |
| TinyDTLS 上游快照（2026-10-19） | 无新稳定标签时使用上游快照日期和完整 commit；采用当前 Autotools 构建，并登记 SIGUSR1 覆盖率关闭钩子。 | 2,400.040 秒；0 crash、0 hang |
| BFTPD 6.7 | 发行归档下载需校验 SHA-256；框架应将归档校验失败作为构建前置阻断条件。 | 2,400.028 秒；0 crash、0 hang |
| LightFTP 上游 master 快照（2026-10-19） | 构建产物目录迁至 `src/Release`；运行配置从 `fftp.conf` 读取端口，TLS key 路径必须指向随目标提供的证书文件。框架不应假定旧目录和默认配置仍有效。 | 2,401.169 秒；0 crash、0 hang |
| ProFTPD 1.3.9e | 固定上游 commit 后重新构建各变体，版本刷新不应只改锁文件或版本字符串。 | 2,400.013 秒；0 crash、0 hang |
| Pure-FTPd 1.0.54 | 保留 AFLNet 报告的 1 个 unique hang；直接完整回放收到 FTP 响应且服务未持续挂起，故仍标为未确认候选。 | 2,400.012 秒；0 crash、1 hang 候选，复放未确认 |
| Live555 2026-10-24 | LLVM 14 使用 `trace-pc-guard` 插桩并移除不再支持的旧选项；StateAFL 静态 tracer 需要 non-PIE。框架应把编译器版本、插桩方式和 tracer 链接约束做成变体能力矩阵。 | 2,400.019 秒；0 crash、0 hang |
| Kamailio 6.1.5 | 固定上游 release commit；版本断言需与实际构建目标一致，不能仅以 ProFuzzBench 配置名作为来源证明。 | 2,400.072 秒；0 crash、0 hang |
| Exim 4.100.1 | PRNG/message-ID 适配点随源码移动；安装前需处理默认测试配置，当前配置脚本需要 PCRE2 开发文件，并显式选择 OpenSSL TLS 后端。1 个 hang 候选经直接 SMTP 复放未重现为持续挂起。 | 2,401.083 秒；0 crash、1 hang 候选，复放未确认 |
| OpenSSH 10.6p1 | 与 OpenSSL 4.1.0 联编时使用 `lib64` 路径；运行脚本用绝对 `sshd` 路径。框架需从依赖安装前缀生成运行时库和可执行文件路径。 | 2,400.009 秒；0 crash、0 hang |
| OpenSSL 4.1.0 | `.h.in` 头文件需先通过 `make build_all_generated` 生成；确定性随机 helper 要先复制进上游 `fuzz/` 目录再打适配补丁。1 个无 TLS 响应的 hang 候选在单连接服务正常关闭后未复现为进程挂起。 | 2,400.020 秒；0 crash、1 hang 候选，复放未确认 |

这组实践对自动化框架的直接启发是：源码身份、补丁适用性、变体工具链和运行时配置必须作为彼此独立的检查阶段；“构建成功”不能替代版本断言、服务 smoke、插桩信号和异常复放。三条 hang 记录都保留原始计数，直接复放结论另列，不能把“未复现”改写成确认缺陷或删除候选。

## 第一批：12 个独立交付协议案例记录

下方保留具体基准实践与结果，作为上述规则的来源证据。案例中的性能、覆盖率数字只适用于表内记录的版本、环境和协议范围。

## 1. uftpd 2.17（FTP）

- FTP 命令解析器本身无需改写；关键适配是把服务生命周期改为“一条 AFLNet 用例对应一个目标进程”。原版按连接 `fork()`，会让崩溃落在孙进程且父进程状态跨用例残留。去掉 fork 时应保留每会话独立的事件上下文，并一起移除依赖父子进程组的 `setpgid()`，否则服务清理信号可能误杀 AFLNet。
- 种子需使用真实 CRLF，覆盖多命令会话、认证、主动/被动数据通道、文件操作和最小命令；使用字典提升命令词命中率。
- v2.17 30 分钟记录：13,339 execs、221 paths、0 crash/hang。证据来自 `uftpd-results-30m/`。框架经验：协议处理代码不必变更，生命周期适配与协议 parser 要分层。

## 2. Asterisk 23.5.0（SIP/TCP）

- 从 Asterisk 22 系列更新到 23.5.0 时，锁定 Asterisk 源码 commit、PJPROJECT 2.17 和 AFLNet commit，三种构建变体都用同一组固定依赖；仅比对标签不足以复现构建，需把源码归档哈希写入 build lock。
- 用 OPTIONS、REGISTER、带 SDP 的 INVITE/CANCEL 构造完整事务，再加入截断长度和错误正文种子。先用普通版与插桩版各重复 10 次会话，逐响应比较 transcript 和端口复位，再启动长测。
- 状态反馈保留 SIP 的 100/200/487 等实际响应；目标可能很慢，运行耗时和每样本 timeout 要单独记录。短时预检与正式 30 分钟数据分开保存。
- 23.5.0 正式运行 1,800 秒：797 execs、29 paths、29 variable paths、95.43% stability、46.41% bitmap、0 crash/hang。29/29 queue 样本 gcov 回放成功、0 异常退出；PJSIP 核心覆盖 5,570/26,994 行、1,933/22,413 分支、命中 431 个函数。29 组变动路径各复播 10 次（290 次），670 个响应均可比对且端口释放。可复用规则：服务重启型 SIP 目标需用独立进程重复业务对话，不用 AFL 位图稳定度代替 transcript 一致性。

## 3. NFS-Ganesha V9.14（NFSv3/TCP）

- V9.14 构建时固定 ntirpc 子模块 commit 与归档哈希；`AI_ADDRCONFIG` 在只有 loopback 的 `--network none` 环境可能拒绝解析 `127.0.0.1`，应使用仅容器可见的 internal bridge 网络，不要因此开放宿主机端口。
- 采用 FSAL_MEM 与固定 NFS/MOUNT 端口，可避免真实磁盘、rpcbind 和外部服务状态；每条用例运行新服务进程，让内存文件系统随进程清理。
- AFLNet 适配需先按 ONC RPC record marker 切片，再区分 RPC accept/reject 与 NFSv3 status。给层级状态使用不重叠 ID 前缀，避免相同数字状态被合并。因 FSAL 使用 RTLD_DEEPBIND，ASan runtime 不兼容时应保留 LLVM 边覆盖并记录原因。
- V9.14 增加了安装前缀内的默认恢复目录要求；参考版、AFL 版与 gcov 版均需预先创建 `var/lib/nfs/ganesha`，否则服务在首次启动前会失败。容器内网桥也保留在配置中，以满足 `AI_ADDRCONFIG` 的地址解析行为。
- 正式运行 1,800 秒：8,717 execs、97 paths、96 variable paths、84.47% stability、17.29% bitmap、2 crash candidates 和 9 hang candidates。11 个异常候选各以新进程复放 10 次，0 个确认复现；单独的测试故障探针则按预期复现 SIGABRT，不计入自然 fuzz 缺陷。队列覆盖回放 3 轮、每轮 110 个样本均完成；NFSv3/MOUNTv3/FSAL_MEM 范围覆盖 1,161/4,698 行（24.71%）、367/2,825 分支（12.99%），78/353 个函数有覆盖。
- 可复用规则：协议层级状态要做命名空间隔离；容器网络选项和版本新增运行时目录都应纳入验收矩阵；AFL 候选需以独立进程重复复放后再判定为可复现异常。

## 4. Cyrus IMAP 3.12.4（IMAP）

- 30 分钟记录：1,541 execs、76 paths、0 crash/hang；76/76 queue 覆盖回放成功，行覆盖 17.1%、分支覆盖 11.9%。完整验收包括 20 次协议 smoke、9 个种子各 3 轮回放和三轮短 fuzz。
- 认证、邮箱选择和邮箱数据是状态化输入的前置条件；相同 transcript 的逐轮核对与 gcov 计数波动是两种不同稳定性证据，应分别保存。
- 可复用规则：IMAP 语料以同连接内状态转换组织，用户/邮箱目录需在每轮前确定性重建。

## 5. Dovecot 2.4.5（IMAP）

- 将移动的 main snapshot 改为稳定发布标签 2.4.5，并固定 commit、UCD 18.0.0 数据校验值、AFLNet 和 Ubuntu snapshot。版本号应来自稳定标签，不能从 main 分支的版本字符串推断。
- 普通服务回放需要受限启动器和确定的邮箱目录；模糊阶段切换到固定服务账户/root launcher 时要防止权限代理截断 AFL forkserver。Clang 10 ASan 运行时无法启动目标子服务时保留 AFL 插桩并把该限制写入 lock 和报告。
- 正式运行 1,800 秒：1,609 execs、32 paths/variable paths、88.62% stability、16.10% bitmap、0 natural crash/hang。20/20 参考版与 AFL 版协议 smoke 通过，固定 login-mailbox 种子 10 次回放稳定；gcov 回放 32 条队列，IMAP 行覆盖 2,340/22,265（10.51%）、分支 908/8,761（10.36%）、关键函数 105/225。回放含 10 条完整应答、22 条部分结束，其中 5 次标签等待超时，服务端非零退出为 0；需把此限制与覆盖统计一并保留。
- 验收脚本的故障探针容器必须显式以 root 启动，因为其临时 setuid 助手需要 root；否则会在探针实际运行前因 EUID 检查失败。30 秒探针只完成 34 次执行、未命中注入；不能由“进程可启动”推断故障观测链路有效。完整 1,800 秒探针执行 2,111 次，AFLNet 记录 2 个 crash 且均可回放；测试源码补丁在退出前已撤回，注入标记仍只存在于临时测试二进制中。
- 可复用规则：特权服务应把服务控制封装为参数固定的 launcher，并分别验证协议回放身份与 fuzzer 身份；注入探针同时检查注入标记、崩溃样本和补丁撤回状态。

## 6. InspIRCd 4.12.0（IRC）

- 从 4.10.1 更新后，源码 tar 顶层目录变化需要在解包时显式 `--strip-components=1`；旧清理补丁有一段已被新版本上游修复，应只保留仍需要的变更，不要强行套用旧 patch。
- 30 分钟记录：1,687 execs、79 paths、0 crash/hang；79/79 queue 回放成功，覆盖行 14.9%、分支 6.9%。频道会话需覆盖注册、PING/PONG、JOIN/NAMES、TOPIC、PART 等 handler。
- 受控崩溃只能作为观测链路探针，必须与自然 fuzz 的真实 crash 数分列；本轮探针由临时 shim 注入，不属于 InspIRCd 缺陷。
- 可复用规则：版本适配自动化先检查 tar 目录布局和 patch hunk 是否仍适用，再构建；对状态图检查真实协议响应节点。

## 7. PostgreSQL 18.6（PostgreSQL 前后端协议）

- 当前稳定版已固定为官方 REL_18_6 源码归档，哈希必须随 lock 保存。目标消息既有带类型的常规帧，也有 Startup/SSL/GSS/Cancel 等无类型首包；截断尾部保留给目标，而不是丢弃。
- PostgreSQL 后端派生多进程，AFL 插桩应在服务 ready 后清零启动覆盖、停库前保存请求覆盖；每轮重建 PGDATA，并在停止时回收后端，避免初始化噪声和僵尸进程污染结果。
- ASan runtime 与当前后端初始化不兼容时可禁用 ASan，但需保留 AFL 边覆盖、崩溃观测和独立故障探针，报告不能把“未启用 ASan”隐去。
- 正式运行 1,800 秒：921 execs、38 paths、24 variable paths、96.83% stability、28.86% bitmap、0 natural crash/hang。13/13 初始种子重放、10 次稳定会话对照通过；38/38 队列覆盖回放完成，服务器异常退出 0。tcop 覆盖行/分支 651/1,508（43.2%/23.8%），libpq 330/2,172（15.2%/8.1%），命中 7 个关键处理函数。独立探针样本可复现预期 SIGABRT，测试探针与自然 fuzz 数据分列。
- 原包缺失 README、校验清单和构建输入列表引用的 `package.sh`；先补齐可验证验收报告后打包脚本，并把新脚本纳入 SHA-256 校验，再开始重建。
- 可复用规则：多进程服务器应在业务就绪边界重置覆盖，并在故障注入前后区分生产构建与探针构建；自动交付前应执行 README 指定的所有本地入口并核对文件存在性。

## 8. Redis 8.10.3（RESP2/RESP3）

- 从 8.10.1 更新到 8.10.3 后，重新锁定官方归档与 SHA-256，并重新构建普通、AFL/ASan、gcov 三套目标；版本文字替换不能替代重跑统计。
- RESP parser 需覆盖嵌套 aggregate、RESP3 streamed aggregate/bulk、inline 请求、长度边界和 AUTH 状态。每次覆盖回放启动新 Redis 并用临时数据目录，避免数据库状态泄漏。
- 历史 8.10.1 记录的位图 stability 偏低但后两轮业务 response trace、核心命令覆盖一致；记录时应同时保留 AFL 原始波动和独立复放结论，不能只报一个稳定度数字。
- 8.10.3 正式运行 1,800 秒：4,589 execs、206 paths/variable paths、85.06% stability、13.06% bitmap、0 crash/hang。RESP2/RESP3 smoke 与 reference/ASan 对照通过；206/206 队列样本在新 Redis 临时目录上完成三轮覆盖回放，服务端退出 0，三轮文件行/分支均为 9,114/77,070（11.8%）和 3,575/54,343（6.6%），11 个核心命令函数 CSV 完全相同。18 条畸形/截断输入未收到 RESP，应答函数无回放错误，服务端均由 harness 正常关闭；该行为单列而非算作崩溃。
- 异常探针经验：AFLNet `-C` 保存的一个 Redis 8.10.3 变异 SIGSEGV 候选，在 ASan 目标的独立回放中未能于 5 秒内导致进程退出，因此保留候选并标为未复现；不要因为 fuzz 输出目录名叫 `replayable-crashes` 就视为确认缺陷。另用固定有效 AUTH → DEBUG SEGFAULT 种子，临时启用 DEBUG 后独立复现 -11，单独证明检测链路正常。自然 fuzz 的 0 crash/0 hang 与这两项探针证据分栏报告。
- 可复用规则：协议状态重放与原始插桩位图是两个验收指标；RESP 输入即使无应答也要区分“服务端异常退出”与“正常关闭前没有响应”，并用多轮覆盖回放核实函数覆盖稳定性。

## 9. Memcached 1.6.45（ASCII/TCP）

- 目标范围只含 ASCII/TCP，未把 UDP 或 binary protocol 混入同一结果。AFLNet parser 按 CRLF 命令分帧，并按声明字节数保留存储命令 body；错误长度/截断 body 作为原始尾部区域。
- 30 分钟验收记录：1,538 execs、106 paths、0 crash/hang、稳定度 92.61%；十次新进程重放比较完整响应哈希。核心文件 `memcached.c`、`proto_text.c`、`proto_parser.c`、`items.c` 均有行覆盖。
- 可复用规则：范围写清楚到传输与文本/二进制协议；每次请求后的缓存状态需借助独立服务进程重置。

## 10. FreeRADIUS 3.2.10（RADIUS/TCP）

- 30 分钟记录：1,624 execs、44 paths、0 crash/hang；参考版和 AFL 版 10 次 PAP/Accounting transcript 相同，队列 44 项已独立回放。协议状态至少区分 Access-Accept、Access-Reject 和 Accounting-Response。
- 对半径长度字段做帧边界检查，合法认证/拒绝与记账请求均需进入种子集；隔离受控 crash probe 和真实 fuzz 结果。
- 可复用规则：多传输模式要选定并明确，本次 RADIUS/TCP 数据不能推断 UDP 结果；业务状态标签按响应码映射。

## 11. Apache Kafka 4.4.0（二进制协议）

- 先校验实际运行目标，而不是只看工作树的 source-lock：旧 overlay 镜像实际仍是 Kafka 4.2.2，尽管锁文件已更新为 4.4.0；应从运行镜像读取 `build-versions.txt` 并用 Broker `--version` 复核，不匹配时旧统计全部作废。
- 在资源受限 VM 上，使用 Apache 官方 4.4.0 二进制归档作为实际 Broker、官方源码归档作 JaCoCo 源码映射；两份归档均固定 SHA-512，版本、commit、JDK、Scala、AFLNet 和 JVM agent 一并记录。这样跳过慢速 Gradle 冷编译，但仍用真实发行 Broker 测试，不把锁文件版本当作运行版本。
- Kafka 状态反馈来自 JVMTI 中 `KafkaApis` 处理方法命中；JaCoCo 行/分支覆盖单独在干净 Broker 上回放队列。官方发行包没有 Gradle `build/classes`，字节码在 runtime JAR 中；本次发现 `KafkaApis.class` 位于 `kafka_2.13-4.4.0.jar`，JaCoCo 的 `--classfiles` 应读取发行包 `libs/` 下 Kafka JAR，源码行号则从同版本源码归档的 Java/Scala 目录映射。框架需同时支持“构建输出目录”和“已编译发行归档”两类 classfile 来源。
- Kafka 每个 AFL 样本都冷启动一个 JVM；正式 30 分钟运行仅完成 156 次执行、10 条路径，最高 RSS 191 MiB、最慢样本约 17.5 秒。短测到时返回 timeout 状态码时，要先检查 `fuzzer_stats` 是否已完整落盘和有效执行数，不能仅按 wrapper 退出码判失败。正式运行记录 1,800 秒、100% 稳定度、0 自然 crash/hang。
- 10/10 队列输入逐一由新 Broker 回放，错误 0、异常退出 0。`KafkaApis` 覆盖 300/2,507 行（11.97%）、95/1,302 分支（7.3%）；参考和插桩版本的 10 轮客户端 transcript 一致，Kafka 官方 producer/consumer 写读成功。隔离探针另存一条可独立复现的 SIGABRT 样本；它证明异常观察链路有效，不计为 Kafka 漏洞。
- 可复用规则：昂贵 JVM 服务将目标重置/启动成本写入运行参数，分别报告协议 transcript、JVMTI 状态命中和 JaCoCo 行分支；从发行归档构建覆盖率报告时，由包管理清单发现 JAR，不假设源码目录含编译产物；构建、预检和正式 fuzz 的镜像 ID、build version 要逐一比对。

## 12. Mosquitto 2.1.2（MQTT/TCP）

- 2.1.2 新增 `libcommon/` 和 cJSON 依赖；三套变体都要按 libcommon/lib/src 顺序构建。只测 MQTT/TCP 时关闭默认 HTTP API；gcov 汇总要纳入新源目录。
- MQTT 3.1.1 与 5.0 种子覆盖 CONNECT、SUBSCRIBE、PUBLISH、UNSUBSCRIBE、PINGREQ、DISCONNECT、截断和错误长度。30 分钟结果为 5,882 execs、145 paths、0 crash、2 个 hang 候选；两条都在普通版与 ASan 版复放为无响应后关闭连接、broker 仍存活，不能记为目标崩溃。
- 145/145 queue 覆盖回放成功，覆盖行 23.9%、分支 14.1%。可复用规则：版本升级后重新发现 gcov 目录；AFL hang 候选要用独立实例、观察响应/进程状态后分类。

## 第二批：推荐顺序中的后续协议案例

### 1. BIND 9.20.30（DNS/UDP）

- Git 导出包没有可剥离的单一顶层目录，并包含会与剥离后文件冲突的技能目录符号链接。解包自动化应在移除顶层路径前检查归档清单和符号链接目标；本次保留原目录结构后构建成功。
- AFLNet 2.56b 的旧 LLVM pass 依赖已从 LLVM 18 移除的 `PassManagerBuilder` API。改用 `afl-gcc` 汇编插桩模式并通过 `afl-showmap` 观察到 1,943 个 tuples；同时用 `AFL_DONT_OPTIMIZE=1` 避免 `afl-gcc` 自动定义的离线 fuzz 模式宏进入真实 named 服务构建，AFL 插桩仍有效。
- 真实服务 smoke 对 DNS/UDP 与 DNS/TCP 查询均返回有效答复；正式 profile 只 fuzz DNS/UDP，不从 TCP smoke 推断 DNS/TCP fuzz 覆盖。
- 30 分钟正式运行：1,211 execs、34 paths、21 paths found、89.86% stability、24.52% bitmap、0 crash、6 个 hang 候选。AFLNet dry-run 平均每个种子约 1.38 秒并跳过 2 个慢种子，正式轮结束时仍在第一轮队列周期；框架报告需保留这一进度与跳过信息。
- 6 个候选各以新 instrumented `named` 进程复放 3 次。18 次都没有候选输入答复，但 `named` 仍存活且随后有效 DNS 健康查询成功，因此归类为“无响应/超时”，不是已确认 hang。复放脚本和证据在 [`BIND 结果`](../../bind9-benchmark/RESULTS.md) 与 [`triage_hangs.py`](../../bind9-benchmark/triage_hangs.py)。
- 对自动化框架的直接要求：在正式长测前独立探测插桩后端兼容性；把编译器自动宏作为构建 profile 输入；UDP hang 分类需要同时观察目标进程和后续有效请求；统计需区分初始化校准、跳过语料和有效变异阶段。

### 2. OpenSIPS 4.0.3（SIP/UDP）

- 以真实 OpenSIPS UDP 服务作为目标，显式加载 `proto_udp` 与 `sl` 模块，并用真实 SIP `OPTIONS` smoke 验证 200 响应。AFLNet/ASan 构建调整了默认内存分配器配置；运行时需显式指定 `F_PARALLEL_MALLOC`，否则运行配置引用的分配器与编译产物不一致。框架应把构建变体的 allocator 能力与运行参数一起锁定。
- SIP/UDP 语料使用带 `Via: ...;rport` 的请求，让响应回到 AFLNet 的临时源端口。种子是否能收到响应，应在正式轮前用实际服务和状态反馈预检，而非只看文件格式。
- 30 分钟正式运行：820 execs、31 paths、25 paths found、28 variable paths、92.93% stability、7.17% bitmap、0 crash、50 个 hang 候选。初始校准约 1.31 秒/种子，6 个种子有 2 个因超时跳过；30 分钟内未完成首个 queue cycle，吞吐为 0.61 exec/s。框架需将初始化、被跳过语料、有效 fuzz 时间和周期进度一起报告，不能只显示总执行数。
- 50 个候选各以新进程复放 3 次。147 个可发 UDP 数据报在 5 秒内均无 SIP 响应，但 150/150 次目标保持存活，随后合法 `OPTIONS` 健康探测均返回 200。一个 76,590 字节候选超过 IPv4 UDP 单包 65,507 字节上限，三次均明确记为不可原样发送，未做截断。没有确认持续挂起或崩溃。
- 对自动化框架的直接要求：UDP hang 复核必须把“数据报未响应”“目标仍存活且可恢复服务”和“输入无法由当前传输原样送达”分成不同结果；不可发送输入不能被归为目标缺陷。详细证据见 [`OpenSIPS 结果`](../../opensips-benchmark/RESULTS.md)。

### 3. Kea 3.2.1（DHCPv4/UDP relay）

- Kea 默认 raw DHCP socket 不允许绑定 loopback；普通 UDP 模式则只处理 relay/unicast 流量。要让 AFLNet 通过本地 relay 路径获得真实响应，profile 显式设置 `giaddr=127.0.0.1`，Kea 监听 `127.0.0.1:6767`，AFLNet 客户端源端口固定为 67。容器只需 `CAP_NET_BIND_SERVICE`；AFLNet 原生拒绝低于 1024 的源端口，因此适配补丁只放行 DHCP 端口 67。框架需要分别探测 socket 类型、relay 地址、源端口能力和最小 capability，不能把“UDP send 成功”当成协议路径已经打通。
- 上游源文件混用 CRLF/LF。适配 patch 使用二进制行尾保留模式应用，并在正式镜像构建前执行无 fuzz 的精确 dry-run；自动 patcher 应把行尾识别和 hunk 精确命中作为独立门槛。AFLNet 的 shell launcher 设置运行库路径后 `exec` 插桩 Kea；只有 forkserver 握手和非空状态图确认后，才设置 `AFL_SKIP_BIN_CHECK=1` 跳过脚本文件预检。
- 状态提取器从 DHCP OFFER、ACK 响应映射到互不重叠的 BOOTREPLY 状态 ID `0x20002`、`0x20005`。每条样本启动新的 Kea 进程和临时 memfile 数据目录。十个新进程均完成 DHCPDISCOVER→DHCPOFFER→DHCPREQUEST→DHCPACK，返回地址一致为 `127.0.0.100`，进程保持存活；框架应要求至少重复一次完整业务事务，证明配置、请求/响应方向和进程重置策略同时有效。
- 30 分钟记录：1,800 秒、699 execs、27 paths（19 新发现、10 variable）、99.95% stability、31.34% bitmap、0.49 exec/s、0 crash、25 个 hang 候选、最大深度 2，未完成 cycle。初始化 dry-run 的 8 个种子中 5 个因时限跳过，另有 3 个提示插桩输出波动；结果报告应保留语料未完整校准和首轮周期未完成的限制，不能只给总执行数或宣称完整队列覆盖。
- 25 个候选各用新进程复放 3 次，共 75 次；所有 UDP payload 均原样发送，最长 61,587 字节、未超过 IPv4 单包上限。75 次候选数据报都未收到 DHCP 响应，但目标 75/75 次仍存活，随后独立有效 DHCPDISCOVER 健康查询 75/75 次返回 DHCPOFFER（类型 2）。归类为静默但服务可用，没有确认 hang/crash。框架的无连接 UDP triage 应将候选响应、进程状态和后续有效健康查询分开记录。
- 复现命令、运行限制与证据见 [`Kea 结果`](../../kea-benchmark/RESULTS.md)，75 次逐条复放证据见 [`triage_hangs.py`](../../kea-benchmark/triage_hangs.py) 与对应的 `results/dhcp4-30m/triage/` 记录。

### 4. open62541 1.5.10（OPC UA/TCP）

- 该实现已有上游 OSS-Fuzz `fuzz_tcp_message` libFuzzer 目标。它每轮新建服务、只发送一段 TCP 字节流，不读取响应，也不延续 SecureChannel/Session。由完整客户端事务生成的 1,324 个上游语料文件并不能证明目标会回放完整事务；正式 profile 选择 35 类消息/服务请求代表种子和一个有效 HEL，完整来源语料与哈希映射另行保留。自动化框架应区分 corpus provenance 与 target consumption model，报告 `cov`/`ft` 是 libFuzzer 反馈计数而非源码行/分支覆盖。
- 上游 harness 用共享 `volatile bool` 在服务线程和主线程间传递停止信号，并假定单次进程调用。多轮 in-process 运行时必须在每个输入开始时复位状态；C++ 跨线程读写应改用原子变量，并在返回前停止、join 服务线程。10 次有效 HEL 烟测通过。
- 全量语料初次 fork merge 耗时，且 in-process 运行积累 RSS 后出现一个 5 秒 timeout。该 97 字节输入与上游 GetEndpointsRequest 种子相同，11 个全新进程都在 2.242–2.265 秒内完成，因此保留为未复现候选。最终运行使用一个 libFuzzer fork worker 和 `-ignore_timeouts=1`，让单个慢样本不终止父运行；报告保留每个 timeout artifact 和重放结果，不能因 fork 模式继续运行就忽略候选。
- 正式运行 1,809 秒，1,803 execs，平均约 1.00 exec/s，最终 `cov=76`、`ft=54`、最小化语料 3 个输入，55 个 fork jobs，timeout/OOM/crash 为 0/0/0，退出码 0。libFuzzer fork 父进程未报告 peak RSS，也未执行独立源码覆盖 replay，应将其标成缺失信号，不能填入推算值。
- 对自动化框架的直接要求：支持上游 libFuzzer backend；发现并校验 harness 重置/线程生命周期；当目标是单帧 handler 时按消息类型选择代表集，同时归档完整上游语料；用 fork mode 隔离慢样本前需先独立重放并保留 timeout 证据。详细配置和限制见 [`open62541 结果`](../../open62541-benchmark/RESULTS.md)。

### 5. vsftpd 3.0.5（FTP/控制 TCP）

- 官方 3.0.5 发行归档的 detached signature 与 SHA-256 均验证通过；AFLNet 固定到完整 commit。正式目标只覆盖 IPv4 loopback 上的 FTP 控制连接，匿名只读、关闭数据通道与外网连接，避免把文件传输/TLS 路径混入结果。
- 上游 standalone 服务会为客户端会话创建独立进程，AFL 可能只监控监听进程。为 fuzz/coverage 变体增加保留单客户端处理进程的条件编译适配；AFL 变体单独保留 QUIT 后等待 AFLNet 终止的生命周期行为，coverage 变体不继承该宏。框架需识别 fork/exec 会话边界，并将生命周期修改按目标变体隔离。
- 源码硬编码 200 MiB `RLIMIT_AS` 会妨碍 ASan 的虚拟地址空间预留；仅在 AFL/ASan 编译变体覆盖该限制。上游 `_exit()` 会跳过 gcov 刷新，coverage 专用构建把该路径改为正常 `exit()`，验证队列回放后 `.gcda` 确实产生。上游构建脚本还假设 `/usr/lib/libcap.so`，Ubuntu multiarch 包实际提供 `/usr/lib/x86_64-linux-gnu/libcap.so`；自动构建应先探测包路径，再加兼容链接。
- AFLNet 的 FTP adapter 明确以 `CRLF` 识别消息；Python `splitlines()` 会把裸 `CR`、裸 `LF` 误切成新消息，导致回放和 fuzzer 交互序列不同。回放器必须复用协议 parser 的严格边界，同时保留帧内部的畸形字节。这个边界修复把最初 47 个表观超时缩减到 5 个真实的 2.5 秒无响应候选。
- 30 分钟正式运行：1,800 秒、1,708 execs、98 paths、0 variable paths、100% stability、1.74% bitmap、AFLNet 0 crash/0 hang。98 条队列按 CRLF 在 gcov 新进程中复放：77 条完整响应、13 条会话关闭、5 条 2.5 秒未响应且目标仍存活、3 条目标先关闭连接导致 BrokenPipe；行覆盖 28.6%、分支覆盖 18.8%、函数覆盖 32.8%。5 个无响应候选在 gcov 与 AFL/ASan 目标上各复放 3 次，均重现且目标在时限到达时仍存活；AFLNet 原始 hang 计数仍为 0，因此只标记“可重复会话无响应候选”，留待进一步判断，不宣称已确认缺陷。
- 13 条 gcov 队列回放以正数退出码 2 结束。最终 13 条在 AFL/ASan 目标上的独立复放为 9 次退出 2、1 次退出 1、3 次由回放器在一秒清理等待后终止；没有 ASan 诊断，响应文本未出现 `500 OOPS`。这类退出要与 signal crash 分栏，保留原输入并核对目标退出语义，不能只依赖 AFLNet 的 crash 计数。正式结果、逐项响应与候选证据见 [`vsftpd 结果`](../../vsftpd-benchmark/RESULTS.md) 与 `vsftpd-benchmark/results/`。

### 6. EMQX 6.3.2（MQTT 3.1.1/5.0/TCP）

- 以官方稳定版 EMQX 6.3.2 为目标并固定完整源码 commit 与归档 SHA-256。官方发布讨论记录了 6.3.2 tag 后续更新；框架应锁定最终 commit 和实际归档哈希，不能只保存可移动 tag。见 [EMQX 6.3.2 发布讨论](https://github.com/emqx/emqx/discussions/19646) 与 [官方 releases](https://github.com/emqx/emqx/releases)。
- 初版仅用 TCP connect 判断 ready 时发生间歇性 reset，原因是 socket 先于 MQTT 应用层状态就绪。以 MQTT CONNECT/CONNACK 成功握手作为 readiness 检查，并让 smoke 与 fuzz launcher 共用此检查。框架要把“端口可连”和“协议服务已就绪”作为不同状态。
- MQTT adapter 以 Remaining Length 解析 TCP 字节流帧，按响应 packet type 生成状态 ID，成功 CONNACK 另加 `2000` 命名空间；截断或畸形尾部保留给目标解析。正式图含状态 `0, 2000, 109, 103, 111, 113` 和 5 条边，能证明真实 broker 对 CONNECT、SUBSCRIBE、PUBLISH、UNSUBSCRIBE、PING 序列返回了可区分响应。
- 最终验收镜像通过 6 组 MQTT 3.1.1/5.0 发布订阅 smoke；60 秒 AFLNet 状态反馈预检通过。正式轮 1,801 秒、4,044 execs，`paths_total=5`、`stability=100%`、`bitmap_cvg=0%`、0 crash/0 hang。由于 EMQX 运行于 BEAM，本轮 C 插桩/forkserver 来自生命周期辅助桩；位图与异常计数属于辅助桩/harness，不能用它们推断 EMQX 源码覆盖或无缺陷。真实目标信号是 broker 的 MQTT 响应状态图。验收报告、锁文件、运行证据见 [`EMQX 验收材料`](../../emqx-benchmark/results/ACCEPTANCE.md) 和 [`EMQX 基准工程`](../../emqx-benchmark/README.md)。
- 对自动化框架的直接要求：先发现目标运行时与插桩后端的兼容性，再定义允许的反馈模式；每项指标保存 provenance（目标、adapter、harness），无法映射到目标代码时标成 unsupported/missing，不把辅助进程的零值写成目标通过结论。

### 7. NanoMQ 0.25.6（MQTT 3.1.1/5.0/TCP）

- 固定 NanoMQ 完整 commit、源码归档哈希、三个子模块 commit、AFLNet commit 和构建镜像 digest；NanoMQ 与 NanoNNG 均由 `afl-gcc` 编译插桩。服务 smoke 对两个 MQTT 版本各跑 3 轮发布/订阅事务，6/6 成功。AFLNet 的 MQTT parser 按 Remaining Length 切帧并保留不完整/畸形尾部；状态图分别记录 CONNACK 原因码和后续响应包类型，初始状态、协议响应图与插桩位图应作为独立信号。
- AFLNet 必须通过 shell launcher 启动服务时，launcher 以 `exec` 交接到实际插桩 ELF。仅当实际目标完成 forkserver 握手、具备插桩信号且应用层 smoke 通过后，才设置 `AFL_SKIP_BIN_CHECK=1` 越过 AFLNet 对脚本入口的文件预检；这不是关闭目标插桩检查的通用捷径。
- 单 task-queue 线程、`parallel=1` 和 500 ms 启动等待仍未消除变量路径。60 秒预检 60 execs、5 条路径，最终 stability 为 0%；正式 1,801 秒运行 2,509 execs、64 paths（59 新发现）、64 variable paths、47.26% stability、8.93% AFL bitmap、0 crash/0 hang，且结束时 `cycles_done=0`。正式图有 7 个响应状态、7 条边。该轮可作为带完整证据的低稳定度探索基线，但不适合作稳定覆盖率比较，也没有独立源码行/分支覆盖或完整 queue replay。
- 自动化框架应将目标应用层 ready、AFLNet 启动延时、每样本吞吐和初始语料稳定度分开检查；稳定度未达 profile 阈值时暂停“通过”判定。若人工决定继续正式轮，报告必须保留降级状态、未完成的 cycle 和全部 variable-path 统计。响应状态图只能证明协议响应分支信号，AFL 位图也不能直接改写成源码行/分支覆盖。复核见 [`NanoMQ 验收报告`](../../nanomq-benchmark/results/ACCEPTANCE.md) 与 [`NanoMQ 独立交付包`](../../deliverables/NanoMQ-MQTT-0.25.6.zip)。

### 8. VerneMQ 2.2.1（MQTT 3.1.1/5.0/TCP）

- 源码归档、AFLNet、构建镜像与版本断言均固定在本轮锁文件中。目标只覆盖单节点 MQTT/TCP；TLS、WebSocket、集群、持久化与外部认证不在本 profile 内。
- `vernemq.conf` 中写入 `vmq_acl` 并不代表单节点发行版启动时已加载该插件。先等待 broker 的 MQTT listener ready，再用本地 Erlang RPC 显式激活插件；随后以真实 CONNECT、SUBSCRIBE、PUBLISH、UNSUBSCRIBE 和 PING 流程验证 ACL 与消息转发。自动框架需区分“配置声明”“运行时已加载”“协议行为已生效”三个状态。
- Smoke 对 MQTT 3.1.1 与 5.0 各跑 3 轮，6/6 发布订阅成功；正式轮 1,800 秒、3,806 execs、5 paths、100% helper bitmap stability。图中状态 `0 -> 2000 -> 109 -> 103 -> 111 -> 113` 表示 CONNECT/CONNACK 后的 SUBACK、PUBLISH、UNSUBACK、PINGRESP 响应链。
- VerneMQ 运行于 Erlang BEAM。AFLNet 的 C forkserver 来自生命周期辅助程序，因此 `bitmap_cvg=0%` 与 `unique_crashes=0`/`unique_hangs=0` 都只描述辅助信号，不表示 broker 源码覆盖或目标没有缺陷。此 profile 的目标反馈是 broker 的 MQTT 响应状态图和协议 smoke；报告必须把 helper 与 target 的指标来源分开。
- 对框架的直接要求：先识别目标运行时与可用插桩后端；没有目标原生覆盖时降级到有边界的黑盒 response-state profile，并将 unsupported/missing 的目标覆盖字段留空，不用辅助进程的零值填充；插件状态应以运行时管理查询和真实协议授权行为复核。配置、证据和脚本见 [`VerneMQ 基准工程`](../../vernemq-benchmark/README.md) 与 [`VerneMQ 验收报告`](../../vernemq-benchmark/results/ACCEPTANCE.md)。

### 9. GStreamer gst-rtsp-server 1.28.8（RTSP/TCP）

- 上游 `test-launch` 忽略 SIGINT/SIGTERM，AFLNet 无法可靠逐样本重置服务。只给示例 harness 加入 GLib signal source 退出 main loop 的小补丁，锁定 patch 哈希，未改 RTSP library；并在 target 与运行环境中分别设置 `LD_LIBRARY_PATH`、`GST_PLUGIN_SYSTEM_PATH_1_0`。自动化生命周期补丁需按“目标库”与“示例/启动器”划清范围，并用多次端口重绑定验证。
- 60 秒预检为 22 execs、6 paths、0% stability、0% bitmap；正式 30 分钟则为 899 execs、31 paths、25 new paths、31 variable paths、73.05% stability、3.14% target bitmap、0 crash/0 hang，`cycles_done=0`。正式图有 10 条边、状态 200/400/404/461。短预检的 0 位图未预测正式轮；因此预检需验证启动与协议状态反馈，coverage 可用性必须用正式统计另判。正式 map 非零，但稳定度低，结果只适合作探索性基线，不能作稳定覆盖比较。
- 插桩符号存在只证明构建中包含 AFL hook；正式 bitmap 非零才证明该轮收到了边反馈；较高的 variable-path 计数仍要求标记 `unstable`。框架应把“插桩构建”“运行时 map 非零”“stability 达标”作为三个独立验收门槛。post-smoke 的 OPTIONS、DESCRIBE、SETUP、PLAY、TEARDOWN 均返回 200。
- 验收记录见 [GStreamer 验收报告](../../gst-rtsp-server-benchmark/results/ACCEPTANCE.md) 和 [独立交付包](../GStreamer-RTSP-1.28.8.zip)。

### 10. MediaMTX 1.21.3（RTSP/TCP）

- MediaMTX 是 Go 服务，AFLNet forkserver 生命周期使用独立 C helper；helper 位图与进程 crash 计数不代表 Go 目标覆盖。正式报告同时保留响应状态图、原始 helper 信号和 Go `GOCOVERDIR` 覆盖率，三者分别标注来源。本轮 campaign-only Go statement coverage 为 9.3%，独立 post-smoke 为 11.4%，合并为 11.6%；不得把后两项写成 fuzz-only 覆盖。
- Go 覆盖率数据只有在服务收到 SIGTERM、正常退出并刷新 `covcounters` 后才完整。自动化应逐个核实 campaign 和 post-smoke 服务退出码、计数器目录，并分开汇总后再展示合并值。正式运行镜像 ID须与 build lock 对上。
- 30 分钟 RTSP/TCP campaign 为 967 execs、7 paths、100% helper stability、0.01% helper bitmap、0 crashes、1 hang candidate；响应图观察到 200、400、404、454。一个候选的畸形 PLAY 在 3 个全新实例上各等待 15 秒均无任何响应字节，但每次新 OPTIONS 都返回 200，服务也都能正常退出并刷新覆盖率。因此只记录为“可重复单连接无响应候选”，不能称为进程挂死、已确认缺陷或服务不可用。
- 框架需让协议级回放在新服务实例中重复，记录首个响应字节/超时、独立健康请求、目标进程状态和覆盖率刷新状态；不能只按 AFL `unique_hangs` 定性。RTSP 重放必须保留 AFLNet 的小端长度前缀帧边界，另保存解码后的首个请求及各自哈希，便于人工复核。验收记录与候选证据见 [MediaMTX 验收报告](../../mediamtx-benchmark/results/ACCEPTANCE.md) 和 [独立交付包](../MediaMTX-RTSP-1.21.3.zip)。

## 第三批：推荐顺序第 12–16 项

### 12. ZLMediaKit（RTSP/TCP，commit `fb3265725f08`）

- 目标没有稳定 release tag，使用完整 commit 和子模块锁定源码。构建适配需要保留 `ENABLE_MP4`，否则仓库捆绑的 ext-codec 链接符号不完整；RTSP handler 编译还需 media-server/libflv include 路径。自动构建发现不能只看 profile 显式启用的功能，也要从实际链接错误追溯仓库内依赖。
- 本 profile 只覆盖 RTSP 控制请求：不存在的流收到 DESCRIBE 时会等待发布者，故以 OPTIONS/PLAY 等可稳定复核的控制响应确认流量到达，不宣称覆盖媒体数据面。正式轮 1,802 秒、569 execs、14 paths、最大状态深度 2、29.12% bitmap、35.79% stability、0 crash、5 个 AFLNet hang candidates。低稳定度与浅状态深度使该轮仅适合探索性 profile。
- 对 5 个 hang 候选逐一用官方 `aflnet-replay` 在全新服务实例重放；随后目标进程仍存活，独立 OPTIONS 健康请求均返回 200，没有确认的进程挂死。框架应保存候选原始字节、replay transcript、目标存活状态和独立健康请求，而不能把 AFLNet 候选数直接汇总为缺陷数。
- 实践材料见 [ZLMediaKit 基准 README](../../zlmediakit-benchmark/README.md)、候选复放证据目录和[独立交付包](../ZLMediaKit-RTSP-fb326572.zip)。

### 13. Haraka 3.4.0（SMTP/TCP）

- Haraka 是 Node.js 服务，AFLNet 的插桩 forkserver helper 不代表 JavaScript 目标覆盖。正式轮 1,803 秒、1,168 execs、3 response paths、100% helper stability、0.01% helper bitmap、0 helper crash/hang；以上 AFL 指标均标注 helper 来源。
- 目标原生覆盖另用 `NODE_V8_COVERAGE` 采集：正式 campaign 执行到 825 个目标脚本、4,387 个函数中有 1,341 个执行。该信号证明目标脚本/函数被执行，但不等同于源码行/分支覆盖；框架应依运行时选择覆盖后端并显式保存其计量单位。
- 交付见 [Haraka 基准 README](../../haraka-benchmark/README.md) 和[独立交付包](../Haraka-SMTP-3.4.0.zip)。

### 14. OpenSMTPD 7.9.0p0（SMTP/TCP）

- SMTP 服务进程与 AFL 生命周期 helper 分开。正式轮 1,801 秒、1,371 execs、3 paths、100% helper stability、0.01% helper bitmap、0 helper crash/hang；另用 GCOV 收集 daemon 原生覆盖：30,060 行中 1,776 行（5.9%）、1,775 个函数中 161 个（9.1%）、17,168 个分支中 646 个（3.8%），共 100 个 gcda 文件。自动报告须分开 helper feedback 与 daemon coverage，并保留各自分母。
- 结果显示不少输入触发 `500 Pipelining not supported`。框架生成 seed/client profile 时应从目标 SMTP 能力和实际响应校准流水线策略，避免把客户端假设的能力当成服务支持；覆盖采集需在 campaign 与 smoke 的进程/输出目录间保持可追溯。
- 交付见 [OpenSMTPD 基准 README](../../opensmtpd-benchmark/README.md) 和[独立交付包](../OpenSMTPD-SMTP-7.9.0p0.zip)。

### 15. TigerVNC 1.16.2（RFB 3.8/TCP）

- 使用 Xvfb 和 `x0vncserver` 提供隔离的 640×480 虚拟 framebuffer，profile 选择 RFB 3.8 与 None security；真实桌面不属于本轮范围。正式轮 1,800 秒、429 execs、14 paths、5.04% bitmap、67.97% stability、0 crash/0 hang，正式轮前后均通过握手 smoke。低于稳定度门槛时应标为探索性结果。
- RFB 初始化比简单请求耗时更长；按完整握手校准 30 秒 per-input timeout，并把服务启动、RFB smoke 与样本 timeout 分开记账。单独 30 秒短 smoke 只有 5 次执行且 0 bitmap，不能据此断言正式轮无覆盖；应以完整 campaign 的 map 和 stability 评估反馈质量。
- 交付见 [TigerVNC 基准 README](../../tigervnc-benchmark/README.md) 和[独立交付包](../TigerVNC-RFB-1.16.2.zip)。

### 16. xrdp 0.10.6.1（RDP/TCP）

- 目标 daemon 独立运行，由 helper 承担 AFLNet 生命周期。正式轮 1,802 秒、703 execs、1 response path、100% helper stability、0.01% helper bitmap、0 helper crash/hang；状态图只有 `0 → 536870912`，并由 smoke 复核 Security Exchange 协商选择协议 0。
- 当前 adapter/profile 的真实范围止于 X.224/RDP 安全协商，没有进入 MCS、登录或桌面会话；不报告 xrdp 源码行覆盖。框架需从最后一个可验证协议响应确定 profile 的深度，明确写出排除层，避免把“RDP fuzz”误读成全会话覆盖。
- 交付见 [xrdp 基准 README](../../xrdp-benchmark/README.md) 和[独立交付包](../xrdp-RDP-0.10.6.1.zip)。

## 第四批：推荐顺序第 17–21 项

### 17. tgt 1.0.98（iSCSI/TCP）

- iSCSI 输入不是按 CRLF 切分的文本：适配器按 BHS、AHS 长度、24 位数据段长度及四字节填充计算边界，并保留畸形长度和截断输入给目标处理。用真实 Security/Operational Login 和 SCSI INQUIRY 生成有效会话语料；每个 testcase 建立隔离 target 与临时后备存储。
- 正式 1,797 秒运行：1,345 execs、75 paths、75 variable paths、cycles_done=0、paths_found=71、90.93% stability、2.74% bitmap、0 crash/0 hang。AFLNet 在时限内仍处于第一队列周期，队列未完整遍历。数据面范围限于明文 TCP/3260、单个本地 target 和 file-backed LUN，不代表 CHAP、TLS、iSER 或多路径覆盖。
- 对框架的经验：非文本协议应由 adapter 提供可验证的长度/填充解析，而不是按接收缓冲区或固定头长猜帧；传输会话与后备存储都必须纳入 testcase reset。交付见 [tgt iSCSI 包](../17-tgt-iSCSI-1.0.98.zip) 和 [基准说明](../../tgt-benchmark/README.md)。

### 18. Courier-IMAP 6.0.7（POP3/TCP）

- POP3 profile 使用 Courier-IMAP 6.0.7 发布包中的 POP3 服务，隔离在 TCP/1110；Courier 同一源码还含 IMAP，因此两种 profile 共用构建结果和镜像，但分别维护 parser、种子集、端口、smoke 与正式输出目录。所有 profile 完成并归档后才能删除共享镜像及 base 标签。
- 语料覆盖 CAPA、认证失败/成功、消息读取与删除、复位和未知命令。每条 testcase 前恢复固定的一封邮件；AFLNet adapter 按命令/响应状态抽取反馈，并识别正向多行响应的点终止符。稳定状态反馈不能仅靠把任意 LF 行都当成命令来实现，邮件正文中形似命令的行应按多行响应语义处理。
- 正式 1,796 秒运行：2,345 execs、70 paths、55 variable paths、cycles_done=0、paths_found=65、85.46% stability、0.78% bitmap、0 crash/0 hang。AFLNet 在时限内未完成第一队列周期；低稳定度和不完整队列使此结果只适合探索性基线，不应直接用于稳定覆盖率横向比较；bitmap 也不是源码行/分支覆盖率。
- 对框架的经验：将协议状态数、AFL bitmap、源码覆盖和稳定度分字段报告；长测结束同时校验 timeout 的预期退出状态和 `fuzzer_stats` 时长。交付见 [Courier POP3 包](../18-Courier-POP3-6.0.7.zip)。

### 19. Cyrus IMAP 3.12.4（POP3/TCP）

- 上游稳定版为 3.12.4。正式 1,802 秒运行：2,376 execs、102 paths（102 variable）、cycles_done=0、paths_found=97、93.63% stability、7.89% AFL bitmap、0 crash/0 hang；协议 smoke、邮箱读写、AFLNet forkserver 与多状态 IPSM 均通过。AFLNet 在时限内仍处于第一队列周期，未完整遍历初始队列；由于 variable paths 覆盖全部路径且 stability 低于 95%，本轮属于探索性基线，不作稳定覆盖横向比较。
- Cyrus 的构建期邮箱初始化会经 IMAP/SASL 认证；容器构建 hostname 与运行 hostname 不同，显式 `localhost` realm 账户不足以覆盖构建期 SASL 默认 realm。应依据实际 realm 分别配置构建和运行身份，并用登录及邮箱操作验证。
- 服务器能接受 TCP 连接不等于 POP3 greeting 已就绪；初始化脚本把首响应等待从 1 秒调至 10 秒，以避免把 greeting 调度延迟误判为目标失败。创建邮箱快照的临时服务应限于单个 Docker 构建步骤，避免宽泛 `pkill` 影响 shell 或并行构建。
- POP3 字典中的原始 CR 会被传输、编辑或换行处理意外改写；控制字节使用 AFL 字典文本转义 `\x0d\x0a`，并在构建/验证前静态拒绝原始控制字节。验证还应检查 AFL 确实加载 token、forkserver dry-run 通过并产出状态图。
- 结果和实现打包为 [Cyrus POP3 3.12.4 独立包](../19-Cyrus-POP3-3.12.4.zip)；共享经验不放入该 ZIP。容器退出状态、wrapper 超时状态和 `fuzzer_stats` 实际时长分别保留，完成包校验后删除 1.73 GB 镜像并回收约 2.61 GB BuildKit cache。

### 20. Dovecot POP3 2.4.5

- 官方稳定发行版为 2.4.5。正式 1,800 秒运行：1,791 execs、38 paths（38 variable）、cycles_done=0、paths_found=33、86.68% stability、16.33% AFL bitmap、0 crash/0 hang。AFLNet 在时限内仍处于第一队列周期，队列未完整探索；稳定度低于 95%，因此作为探索性结果交付，不用于稳定覆盖横向比较。
- 发布归档自带 `configure`、不含 `autogen.sh`；框架应检查发行包中的 Autotools 生成文件后再选 bootstrap 流程。默认服务配置还要求 `dovecot` 系统组，构建探测应将运行账户、组和服务权限列入预检。
- Dovecot master 派生 POP3 workers。AFLNet 对插桩 supervisor 建立唯一 forkserver；supervisor 启动并监督服务子进程、转发停止信号、在子进程侧关闭继承的 forkserver 控制管道，同时保留 AFL 共享覆盖 map。正式运行得到 4 个状态节点和 7 条边，真实 POP3 smoke 与短时插桩预检通过。框架应分别验证协议 worker 可达、状态图反馈、目标进程回收和覆盖来源。
- 每个 testcase 前恢复固定 Maildir，确保 RETR/DELE/RSET 从相同状态开始。字典控制字符以 AFL `\xNN` 形式记录，并在运行前拒绝原始 CR/LF；结果目录须在 tee 启动前创建。`fuzzer_exit_status=124` 是本轮 30 分钟 wrapper 的预期到时码，需与实际 fuzzer 时长及容器退出码分开记录。
- 交付见 [Dovecot POP3 2.4.5 独立包](../20-Dovecot-POP3-2.4.5.zip)；包内只有该 profile 的源码锁、适配器、脚本和结果，经验留在本库。校验完包后删除约 5.2 GB 镜像并回收约 5.5 GB BuildKit 缓存。

### 21. Courier-IMAP 6.0.7（IMAP/TCP）

- 正式 1,806 秒运行：2,843 execs、119 paths、82 variable paths、cycles_done=0、paths_found=110、95.07% stability、1.46% AFL bitmap、0 crash/0 hang。AFLNet 在时限内未完成第一队列周期。CAPABILITY、无效/有效登录、SELECT、FETCH、SEARCH、STORE、LOGOUT 等 smoke 通过；bitmap 是 AFL 反馈，不能称为源码行覆盖。
- 第一次被打断的运行单独留档，没有混入正式输出或独立交付包。正式轮由 detached 容器承载，完成时核验 `fuzzer_stats` 时长、预期 wrapper 超时码和容器退出码。Courier POP3/IMAP 共用构建镜像；两个 profile 都完成并校验独立包后，已一并移除共享镜像标签和构建缓存。
- 交付见 [Courier IMAP 6.0.7 独立包](../21-Courier-IMAP-6.0.7.zip)。两套协议经验统一集中在本库，没有复制进协议 ZIP。

## 第五批：推荐顺序第 22–26 项

### 22. INN 2.7.4（NNTP/nnrpd）

- profile 只覆盖本地 loopback 上的 reader-facing `nnrpd` 命令路径；不连接外部新闻站点。正式 1,800 秒运行完成 3,407 次执行、141 条 queue path、57 条 variable path，stability 91.25%、AFL bitmap 3.77%、0 crash/0 hang，`cycles_done=0`。稳定度低于 95% 且首轮队列未完成，按探索性基线报告。
- 141/141 queue 样本通过 gcov 目标回放，0 replay error/timeout；`nnrpd` 覆盖 1,002/5,172 行（19%）。gcov 写入挂载目录需要 supplementary group 9；无该组时属于输出权限问题，应分类为回放基础设施失败并保留诊断，不误判目标行为。
- 交付见 [INN NNTP 2.7.4 包](../22-INN-NNTP-2.7.4.zip)；经验仅集中在本库。

### 23. Leafnode 1.12.0（NNTP/TCP）

- listener 每次启动新协议会话并使用本地 spool fixture，不依赖上游新闻服务。正式 1,800 秒运行：2,999 次执行、100 条路径、2 条 variable path、18.50% stability、1.08% AFL bitmap、0 crash/0 hang、`cycles_done=0`。稳定度很低，本轮只作为探索性基线。
- 100/100 queue 样本均连接到 gcov listener；3 个畸形输入触发目标关闭连接，回放器记录为目标侧 reset，0 replay infrastructure error。行覆盖 768/5,982（12.8%），分支覆盖 419/4,749（8.8%）。框架应把目标关闭、回放器异常、超时分栏，不能把三种状态压成一个“失败数”。
- 交付见 [Leafnode NNTP 1.12.0 包](../23-Leafnode-NNTP-1.12.0.zip)；经验仅集中在本库。

### 24. Ergo 2.19.1（IRC/TCP）

- AFLNet 在无目标代码 bitmap 的 dumb mode 收集 IRC response-state feedback；QEMU 2.10.0 无法为 Go 1.27.3 预留 page-summary memory，因此不报告 QEMU edge coverage。每条 testcase 使用新工作目录，避免相对路径 `ircd.db` 和锁文件污染下一条输入。
- 正式运行 1,801 秒：1,393 次执行、61 条路径（56 条 `+state`）、35 个 graph nodes、81 条 graph edges，`cycles_done=0`、stability 100%、bitmap 0%、0 crash/0 hang。100% stability 并不代表队列首轮已完成。61/61 queue 样本通过独立 Go coverage build 回放，0 replay error；Go statement coverage 17.4%，它来自队列回放，不是 AFL bitmap。
- dumb mode 的 `error waitpid` 只在 1,801 秒超时收尾时出现；`fuzzer_stats`、队列、图和预期 timeout exit 均落盘。交付见 [Ergo IRC 2.19.1 包](../24-Ergo-IRC-2.19.1.zip)；经验仅集中在本库。

### 25. UnrealIRCd 6.2.7.1（IRC/TCP）

- 正式 profile 在明文 loopback TCP/6667 fuzz；TLS TCP/6697 只做 smoke。reference、AFL/ASan 与 gcov 三种构建的 IRC numeric 回复路径一致；客户端必须回复注册前 PING、结束 CAP 协商，并等到 001 后再发注册后命令。按解析后的回复码比较比逐字节比较动态 notice 更稳健。
- detached 容器正式运行 1,800 秒：2,629 次执行、103 条 queue path、98 `paths_found`、103 `variable_paths`、90.63% stability、21.24% AFL bitmap、`cycles_done=0`、0 crash/0 hang。IPSM 图通过 Graphviz 检查，有 9 个节点、34 条边。稳定度低于 95% 且首轮未完成，属于探索性基线；AFL bitmap 不等于源代码覆盖。
- 103/103 queue 样本连到 gcov build，0 replay error；UnrealIRCd `src/` 覆盖 13,227/59,749 行（22.14%），第三方 PCRE2 不计入此分母，且本轮不报告 branch coverage。另一次交互执行只运行约 16 分钟，已留在 diagnostics 并从正式包排除；正式轮改为 detached container，同时单独核对了 1,800 秒 `fuzzer_stats` 和容器退出码。
- 交付见 [UnrealIRCd IRC 6.2.7.1 包](../25-UnrealIRCd-IRC-6.2.7.1.zip)；经验仅集中在本库。


### 26. ejabberd 26.09（XMPP/TCP）

- XMPP stream 是客户端先发起的长流：每次测试先发送 `<stream:stream>` opener，再等待服务端 stream/features；在 STARTTLS 成功后，客户端还需在 TLS 通道内重新开启 XML stream。ejabberd listener 显式配置 `starttls: true`；`starttls_required: false` 只表示 TLS 非强制，并不能单独开启 STARTTLS。reference、AFL 与 replay 运行路径均验证明文 features、`<proceed>`、TLS 握手和 TLS 后 features。框架应比较解析后的 feature 标签，不对动态 XML 顺序/属性做脆弱的逐字节断言。
- 正式 1,800 秒运行：3,000 execs、38 个 queue 文件（31 个带 `+state`）、`paths_total=38`、`paths_found=31`、`variable_paths=0`、`cycles_done=2`、stability 100%、AFL bitmap 0%、0 crash、5 个 hang 候选；IPSM 图 18 节点/34 边。38/38 queue 样本成功连接并发送，0 replay error；10 个畸形/关闭型输入使对端在读取时 reset。五个 hang 候选各在全新实例重放 3 次，进程和后续 XMPP health probe 均 15/15 正常，因此保留 AFLNet 原始 hang 候选计数，但不将其归类为已确认服务挂死。
- AFLNet 使用 XMPP response-state feedback 的 dumb mode，bitmap 为 0；没有启用 BEAM 源码行/分支覆盖工具。自动报告须把响应状态图、bitmap、queue replay 连接行为和源代码覆盖字段分开，缺失源码覆盖应明确标记为未采集。
- 每条 testcase 使用独立工作目录、HOME、Mnesia spool、日志和 PID，EPMD 绑定 loopback，以免 Erlang 持久状态污染相邻用例。构建时 slim runtime 不含 CA bundle，HTTPS apt 索引先于 CA 包无法验证；使用日期固定的 Debian snapshot over HTTP，同时保留 apt Release 签名校验，未关闭包签名检查。此分支和快照时间写入 `source-lock.json`，框架应将 transport 与 metadata signature verification 分开判定。
- 交付见 [ejabberd XMPP 26.09 包](../26-ejabberd-XMPP-26.09.zip)及其中的正式统计、38 样本回放、五组 hang 复核和 TLS smoke 证据；共享规则仍集中在本库。

## 第六批：推荐顺序第 27–31 项

以下经验集中服务于后续自动基准化框架：每个协议交付 ZIP 保留自己的复现材料和结果；跨协议规则只在本经验库维护。

### 27. Openfire 5.1.2（XMPP/TCP）

- 隔离容器启动日志可能出现 hostname 解析告警，即使 XMPP listener 已正常提供服务。自动 readiness 不应将单条 `UnknownHostException` 直接判为失败；应要求端口监听和真实 XMPP stream/features smoke 同时通过，并将告警作为环境诊断保存。
- 此为 Java 二进制黑盒 profile。AFLNet 的 response-state/bitmap 信号与 Java 源码覆盖不是同一指标；没有对应字节码插桩证据时，源码覆盖应标为未采集。

### 28. Prosody 13.0.7（XMPP/TCP）

- 源码归档在构建上下文中的路径必须显式复制并校验；不能假设容器 build context 自动包含解包目录。构建器应在 `COPY` 前检查归档清单和固定摘要，在镜像内再校验目标版本。
- 归档签名密钥的有效期状态需要与归档摘要分别记录。密钥过期不等价于文件摘要不匹配；自动结论应分别说明身份、有效期、签名结果和锁定的归档哈希。
- XMPP 服务 readiness 需要先发起客户端 stream opener，再检查服务器 features；普通 TCP connect 不足以证明协议层可用。

### 29. Apache Artemis 2.57.0（AMQP 1.0/TCP）

- AMQP 适配器要按 8 字节协议头和长度前缀 frame 解析边界，再按 performative descriptor 建立可读的响应状态映射。畸形长度、截断 frame 和开放尾部应保留为测试输入，parser 不能静默丢掉错误尾部。
- SASL outcome 为 AMQP described value；smoke 判定需读取小整数构造器之后的值字节（本轮为 `0x50 0x00`），不能把构造器字节误当 outcome。此类字节偏移必须由 parser 单测和真实握手共同锁定。
- 正式计时从 AFLNet 完成初始种子 dry-run、`fuzzer_stats` 出现后开始。日志中的 hostname 解析告警也要与真实 AMQP handshake/readiness 分开判定。0% AFL bitmap 在 Java 二进制黑盒轮中不能解释为源码覆盖为零。

### 30. Apache Qpid Broker-J 10.1.1（AMQP 1.0/TCP）

- JVM 启动参数可能已由上游 launcher 选定 GC；追加互斥的第二个 GC 参数会让 Broker 在启动前退出。构建/profile 预检应读取最终 JVM 参数、检查重复或冲突选项，并以 broker ready 日志和 `connection.open` smoke 验证实际进程。
- Qpid Broker-J 默认可在非 TLS 端口限制 PLAIN。测试 profile 先读取服务端公布的 SASL mechanisms，再根据显式初始配置选择机制。本轮在 `--network none` 隔离环境使用 `secureOnlyMechanisms: []` 以启用 PLAIN；不可将该设置用于外部网络，因为测试凭证不经 TLS 保护。二进制发行包的默认配置也不可从另一套 Docker 镜像文档推断。
- 本轮正式计时从初始 seed dry-run 结束后开始，并由 wrapper 记录 `active_seconds`；正式 1,802 秒结束，fuzzer 状态码为 0。后续报告应对账 wrapper 时长、`fuzzer_stats`、退出码和队列文件，不能仅凭会话存活时间写成完整基准。
- 后跑队列复放时，响应数和超时数可能同时非零，因为复放器在首个响应后仍继续读取；框架要分别报告连接、响应、reset、timeout 与 replay error，并说明计数可重叠。

### 31. RabbitMQ 4.4.0（AMQP 1.0/TCP）

- Erlang 29 与新 GCC 下，AFLNet 的可选 x86 探测小程序可能因编译器警告策略失败；先识别失败是否只影响可选探测，再用该 profile 支持的 `AFL_NO_X86=1` 关闭探测并继续构建，不能把这个探测失败误判为服务本体不可编译。
- AMQP SASL outcome 的小整数值同样位于其构造器字节之后。认证 smoke 应解析 outcome 值并继续验证 AMQP `connection.open`，而不是仅以收到任意 SASL frame 判成功。
- 正式 fuzz 时长、签名/归档校验、服务协议 smoke 和 queue replay 是独立验收证据；每一项分别写入结果和来源锁。


### 32. Apache ActiveMQ Classic 6.4.0（STOMP 1.2/TCP）

- STOMP 的单帧边界由 NUL 字节结束；CRLF heartbeat 可出现在帧之间。请求提取器应按 NUL 切分并保留帧内原始字节，不能按换行拆分，也不能把未结束的尾帧误当作完整请求。
- 正式语料只放完整帧。未带 NUL 的截断帧会让 broker 等待剩余内容并消耗 testcase 超时；截断输入保存在独立 fixture 中，供 parser 单测和故障回归使用，不作为持续运行时的 seed。
- STOMP 命令不都产生即时响应。CONNECT 应等待 CONNECTED；SEND 等状态性命令需带 `receipt` 并等待 RECEIPT；无效命令可用带 receipt 的输入验证 ERROR。语料生成和状态映射要按“请求是否确有响应”建模，否则静默请求会被误判成服务卡死或 hang。
- AFLNet 的外部 server helper 只负责 readiness 探测并立即退出；broker 由容器生命周期单独托管。helper 如果等待服务进程或 `sleep infinity`，会被 AFLNet 当成 testcase 子进程等待，导致每轮卡住。
- 参数单位要在 profile 中显式记录并做预检：该 AFLNet 版本 `-D` 使用微秒，`-D 10000` 是 10 ms；不可把它当成毫秒配置。超时/轮询值需用一次短时 dry-run 验证，保存实际统计后再启动正式计时。
- 本轮在容器内完成 1,801 秒运行，稳定性 100%，队列 119 条；容器网络内逐项回放为 119/119 有协议响应、0 错误。宿主机原始 TCP 被运行环境权限阻止，因此 smoke/replay 改在目标容器网络命名空间执行；框架应先做连接能力探针，再选择 host/container 的验证执行位置。
- ActiveMQ 是 Java 二进制黑盒服务。AFLNet 的协议状态稳定性、状态路径数量和 bitmap 信号不能写成 Java 源码覆盖；报告要明确指标来源和覆盖范围。

### 33. Apache ActiveMQ Artemis 2.57.0（STOMP 1.2/TCP）

- STOMP 支持由 Artemis 的协议插件和 acceptor 配置共同决定。框架应区分“插件已启用”“STOMP acceptor 正在监听”和“STOMP CONNECT 成功”，并通过专用 STOMP 端口验证；默认多协议端口能连接不代表 STOMP profile 已就绪。
- 单轮使用明确的 `/queue/...` 目的地、订阅和 SEND 序列。正式运行后对原始 AFLNet queue 逐条复放；本轮 64 条中 62 条产生可识别 STOMP 响应、2 条静默、0 条回放错误，且之后的新实例 smoke 仍通过。静默样本应与 broker 存活状态分开记录，不直接等同 hang。
- 本轮正式运行 1,802 秒、2,489 execs、64 paths（59 新发现）、0 variable paths、100% stability、0.00% bitmap、0 crash/0 hang。Artemis 为 Java 二进制目标，bitmap 为零只说明本 profile 未取得可解释的插桩覆盖，不代表 Java 源码覆盖为零或目标无缺陷。
- 该容器内可以访问 broker loopback，但宿主机 socket 权限受限；基准框架应先做 host→target 网络探测，并允许把 smoke/replay 放到同一容器网络命名空间。封包与 SHA-256 验证通过后，精确删除目标容器和镜像；记录清理对象和释放空间，避免清理共享镜像时误删仍在使用的 base。


本批新增的框架候选规则：

| 规则 ID | 触发条件 | 框架动作 | 通过门槛 / 不满足时处理 | 案例 |
|---|---|---|---|---|
| `CAMPAIGN-TIMER-01`（candidate） | AFLNet 在正式变异前执行初始 seed dry-run/校准 | 以 wrapper 定义的 active fuzz 起点计时；同时保存容器启动时间、fuzzer 启动时间、正式 active 秒数、退出码和 `fuzzer_stats`；deadline 由监督器对 fuzzer 进程组重复 SIGINT，并记录信号次数/退出码；只有在 fuzzer_stats 写入后才验收时长，TERM/KILL 只作有记录的兜底。 | active 时长达到 profile 预算且统计/退出码对账后才标 `complete`；少跑、被打断或缺少结束证据时标 `incomplete` | Apache Artemis AMQP/STOMP、Qpid Broker-J、RabbitMQ、YugabyteDB 2026.1.3.0、NATS Server 2.15.3 |
| `AUTH-MECH-01`（candidate） | 协议认证机制受服务器配置、TLS 状态或安全策略影响 | 从服务端实际公布的机制和生效配置选择测试凭证/机制；记录明文凭证风险和网络隔离方式 | 用有效认证和后续业务命令证明机制生效；PLAIN 无 TLS 时必须限制在隔离网络并使用测试账户，否则停止该 profile | Apache Artemis、Qpid Broker-J、RabbitMQ |
| `AMQP-FRAME-01`（candidate） | fuzz 目标使用 AMQP 1.0 二进制头、长度帧和 described performative | 分别解析协议头、frame size/type/channel 与 performative descriptor；维护截断和非法长度 corpus，并用 wire-level seeds 测试 SASL outcome 偏移 | 长度边界、截断、额外尾部和各状态值均有单元测试；烟雾测试通过 SASL outcome 及 `connection.open`；解析失败样本不被静默丢弃 | Apache Artemis、Qpid Broker-J、RabbitMQ |
| `JVM-ARGS-01`（candidate） | Java 服务启动器追加 JVM 参数或修改内存设置 | 检查 launcher 与环境变量合成后的最终参数，识别互斥/重复 GC 选择及堆外内存上限 | Java 进程与 broker ready 均成功，内存限制符合 profile；启动错误留作配置诊断，不作为 fuzz 结果 | Apache Artemis AMQP/STOMP、Qpid Broker-J |
| `READY-02`（candidate） | 启动日志含 DNS/hostname 等环境告警，但协议 listener 可能已就绪 | readiness 必须同时采集进程状态、目标端口和应用层 smoke；保留非致命日志供诊断 | 真实 XMPP stream/features 或 AMQP handshake 通过才可进入正式 fuzz；日志告警本身既不等于成功也不等于失败 | Openfire、Apache Artemis |
| `TOOLCHAIN-PROBE-01`（candidate） | 可选编译器/CPU 探测与目标本体使用不同工具链或警告策略 | 标记该探测是否为必需能力；仅对不兼容的可选探测采用 profile 级禁用开关，并记录实际编译命令 | AFLNet 主体、AMQP parser 和目标服务都完成构建与运行 smoke；不隐藏目标本体的真实编译错误 | RabbitMQ |

| `STOMP-FRAME-01`（candidate） | STOMP/TCP 目标按命令帧接收请求，帧尾使用 NUL，且连接可能含 heartbeat | 用字节级 NUL 边界提取请求；完整帧作为 live seed；截断尾帧只进入 fixture/parser regression；显式识别 heartbeat | 单测覆盖多帧、heartbeat、缺失 NUL 和尾随字节；完整 seed 的 smoke/replay 都应得到可解释的响应或有意的静默状态 | ActiveMQ Classic 6.4.0、Apache Artemis 2.57.0、RabbitMQ 4.4.0 |
| `STOMP-RECEIPT-01`（candidate） | 协议命令并非每条都同步返回响应 | 以 CONNECTED、MESSAGE、RECEIPT、ERROR 等响应态建模；SEND 等需 receipt 的命令用固定 receipt token 并检查对应回执 | live seed 的每个待验证状态都有期望响应或显式声明为 no-response；不能把合法静默误报成 hang | ActiveMQ Classic 6.4.0、Apache Artemis 2.57.0、RabbitMQ 4.4.0 |
| `STOMP-VHOST-01`（candidate） | RabbitMQ STOMP CONNECT/STOMP 帧带 `host` 头，服务端用它选择 virtual host | 从实际 vhost 配置生成 `host` 值，并验证测试用户对该 vhost 的权限；不要把 TCP 主机名直接填入该字段 | 冒烟成功完成 CONNECT、SUBSCRIBE receipt 和消息投递；若收到 “vhost access denied”，检查 host/vhost 与权限映射，不要误诊为网络或插件故障 | RabbitMQ 4.4.0 |
| `HARNESS-EXIT-02`（candidate） | AFLNet 通过外部 target/helper 脚本启动网络服务 | target helper 只检查服务 ready 并快速退出；独立 supervisor 管理长生命周期服务 | 用一次 testcase 级短跑确认 helper 返回且 AFLNet 无子进程超时；记录最大 helper 时长 | ActiveMQ Classic 6.4.0、Apache Artemis 2.57.0、RabbitMQ 4.4.0 |
| `AFLNET-UNITS-01`（candidate） | profile 配置 AFLNet 的 delay、wait 或 timeout 参数 | 将每个选项的单位和换算值写入机器可读 profile；预检输出换算结果并运行短时 calibration | 参数单位经当前 AFLNet 版本源码/帮助信息确认；短跑无 timeout storm 后才允许正式 campaign | ActiveMQ Classic 6.4.0 |
| `AFLNET-NOFORK-REAP-01`（candidate） | AFLNet 使用 `-n`/no-forkserver 网络模式，且 `send_over_network()` 在返回到 `run_target()` 前等待 `kill(pid, 0)` 失败 | 检查目标辅助子进程是否由当前 fuzzer parent 延后 `waitpid()` 回收；no-forkserver 路径跳过 forkserver 专用 busy-wait，保留既有 SIGTERM 和后续 `waitpid()` 生命周期 | 短预检必须超过 seed dry-run、执行多于一次 testcase、生成 fuzzer stats 并正常响应限时 SIGINT；日志与队列确认不是单纯完成 seed 校验 | Apache Cassandra 5.0.9：未修复版本首个样本后占满 CPU；窄补丁后 10 秒预检 `execs_done=2` 、Apache ZooKeeper 3.9.7：30 分钟 397 execs，SIGINT 后 stats 完整落盘；NATS Server 2.15.3：30 分钟 2,123 execs，SIGINT 一次后完整收尾 |
| `AFLNET-NETCFG-01`（candidate） | AFLNet `-N` 网络端点解析复制用户字符串后再调用 `strlen`/tokenizer | 检查复制长度、目标缓冲区边界和 NUL 终止；在构建时以相同 endpoint 重复执行真实参数解析，边界长度单测失败则阻断构建 | 精确 patch 无 fuzz 命中；64 次 endpoint 解析均到达预期解析阶段；短 no-forkserver 预检和目标 smoke 通过 | NATS Server 2.15.3、pynetdicom 3.0.4：`parse_net_config()` 的 `strncpy` 未补 NUL；边界修补后各自 64 次 endpoint 解析与正式轮通过 |
| `RESULT-PERM-01`（candidate） | 容器内有效 UID/GID 无法写入宿主 bind mount，或容器写出的 queue/结果在宿主不可读 | 在 target/fuzzer 启动前做挂载目录写入探针；优先显式对齐容器与宿主 UID/GID，或使用受控的结果导出工具，避免泛化 chmod；容器退出后从宿主验证 | 预检目录能创建文件；正式产物可由宿主枚举、读取、回放和归档；权限问题须归类为基础设施失败，不得伪报目标失败 | Apache Cassandra 5.0.9；NATS Server 2.15.3；libmodbus 3.2.0：首次预检在 target 启动前因挂载权限失败，UID/GID 对齐后通过 |
| `PROFILE-IMMUTABLE-01`（candidate） | 运行 profile 以宿主映射 UID 启动后，seed generator 或适配脚本仍尝试修改镜像内只读安装目录 | 镜像内 profile、锁和 bundled corpus 保持不可变；需要生成/临时文件时写入经过权限探针的结果挂载；生成 corpus 后与 image-bundled manifest 比较 | fuzzer 启动前确认写入位置位于结果挂载、所有种子 hash 与锁定清单一致；记录安装目录写入失败为 setup error，不得将其算作目标故障 | Modbus/TCP #110：UID 1000 在 `/opt/modbus/seeds` 写入失败；改到 results/seed-source 后两实现的 r1 预检通过，14 个 seed hash 一致；正式轮复用同一不可变安装目录 |
| `RESULT-PERM-02`（candidate） | 宿主 FUSE/UID 映射拒绝修改容器拥有的 queue 权限，但 Docker 守护程序可从隔离容器内读取原始结果 | 用受限 root utility container 只读挂载结果树、完成完整性检查与 ZIP 封装；将交付 ZIP 写到宿主可读目录；保留原始文件，不用忽略权限错误的方式跳过语料 | utility container 能读取全部 queue 并逐项封入 ZIP；宿主可验证 ZIP、必需文件和 SHA-256；原始 replay 样本数与包内清单对账 | YugabyteDB 2026.1.3.0 |
| `NETWORK-EXEC-01`（candidate） | 宿主环境限制原始 TCP，导致宿主侧 smoke/replay 无法连容器服务 | 探测 host→target socket 能力；失败时通过 `docker exec` 或共享网络命名空间运行 smoke/replay，并将具体位置写入结果 | smoke、queue replay 均通过并记录连接数、响应数、错误数；不能把环境 `EPERM` 归为服务缺陷或跳过验证 | ActiveMQ Classic 6.4.0、Apache Artemis 2.57.0 |
| `LDAP-BER-LENGTH-01`（candidate） | LDAP smoke/replay 需要按 BER 解析 LDAPMessage 外层 SEQUENCE | 前两个字节已是 sequence tag 与首个长度 octet；仅在长格式时再读后续长度 octet，随后按长度读取本帧 | 对真实 BindResponse、长于 127 字节的 SearchResultEntry 和 SearchResultDone 做 smoke；截断/非法长度由 parser fixture 单独覆盖 | 389 Directory Server 3.3.1、ApacheDS 2.0.0.AM27 |
| `AFLNET-TARGET-ELF-01`（candidate） | AFLNet 以持久独立服务作为 `-N` 目标，target 只负责服务生命周期探测 | `afl-fuzz` 即使在 `-n` 模式仍要求 ELF；不能直接传 shell。先在最终 runtime image 检查配置的精确 target 路径存在、可执行且为 ELF，不能假定跨基础镜像都存在 `/usr/bin/python3`。持久服务模式下让 target ELF 与 testcase 同生命周期：在 `-K` SIGTERM 后做服务健康探测；仅在服务确实不可用时用信号让 AFLNet 记录当前输入。静态链接只在需要跨环境携带 probe 时采用 | 短预检确认状态图/路径增长；注入一次服务停止验证被测输入能被记录且 `-c` 恢复 hook 可用；重放 crash 候选并做跑后应用层 smoke。区分可复现故障与未确认的健康告警 | 389 Directory Server 3.3.1、ApacheDS 2.0.0.AM27、Netopeer2 2.8.21、YugabyteDB 2026.1.3.0、pynetdicom 3.0.4 |
| `EXTERNAL-SERVER-RECOVERY-01`（candidate） | fuzz engine 每 testcase 连接独立 supervisor 托管的外部服务，且目标服务可能在 testcase 后不可用 | 在 testcase 后由 ELF monitor 记录可用性，在下一 testcase 前通过 cleanup hook 做幂等恢复；恢复次数、失败状态写入 campaign results。恢复不能清除或改写原始 testcase | 受控停止服务后，monitor 将当前输入记为 outage，hook 在下一输入前恢复并记录；连续 fuzz 后完成 queue replay 与应用层 smoke | Netopeer2 2.8.21 |
| `LDAP-ONEWAY-01`（candidate） | LDAP testcase 可能包含 Unbind 等不要求服务端回复的操作 | 在协议动作/回复映射中标记 one-way 操作；response-required smoke 和单输入响应统计只纳入有响应预期的操作，并另做服务健康探针 | 单向输入的静默不计为目标 hang；队列结束后服务应用层健康检查通过，才能判定服务仍可用 | OpenLDAP 2.7.2 |
| `NETCONF-SSH-ADAPTER-01`（candidate） | NETCONF 服务仅以 SSH subsystem 提供入口，而 fuzz engine 需要原始 TCP 会话 | 在隔离容器内将测试 TCP 连接桥接到新建的 SSH `netconf` subsystem 会话，SSH 管理端口仅保留在容器内；把端口、认证和会话重置边界写入 profile | 验证 SSH NETCONF hello、原始 TCP 适配器链路和队列 replay 都能通过；测试端口限制为 loopback/隔离网络 | Netopeer2 2.8.21 |
| `NETCONF-QUERY-SAFETY-01`（candidate） | 冒烟测试或种子生成器会对 NETCONF `<get>` / `<get-config>` 响应持久化或输出诊断 | 优先使用 subtree filter 只读取所需监控模块；诊断仅输出 RPC 错误标签、message-id 和字节计数，不输出原始响应体或服务端错误文本 | 检查测试日志、语料和包中没有密钥/凭证；仍能用过滤后的回复验证 RPC 成功 | Netopeer2 2.8.21 |
| `NETCONF-FRAMING-01`（candidate） | NETCONF profile 使用 base:1.0 end-of-message delimiter，或在协商后使用 base:1.1 chunked framing | 每个语料和 parser 明确绑定已协商的 framing mode；1.0 使用 `]]>]]>`，1.1 使用 `LF #length LF` chunks 与终止标记；不要仅凭字节样式猜测模式 | 分别用完整 hello/RPC smoke、多个拼接消息和截断 fixture 覆盖；1.1 未完成协商验证前只把它保留为 parser fixture，不放入 live seeds | Netopeer2 2.8.21 |
| `HEALTH-MONITOR-TRIAGE-01`（candidate） | AFLNet `unique_crashes` 来自外部服务 health monitor 的合成信号（如服务暂时无响应时 ELF 主动 SIGSEGV），且 recovery hook 记录服务重启 | 不把 fuzzer crash 文件数直接当作目标缺陷数；每个候选至少独立复放 3 次，逐次检查服务可用性，队列回放后再做应用层 smoke，并保留恢复计数 | 候选在独立复放中再次导致目标不可用且应用层 smoke 失败，才升级为 confirmed crash；未复现时明确写为 unconfirmed health alert，并保留 `unique_crashes` 与复放计数 | Netopeer2 2.8.21：26 个候选各复放 3 次，78/78 发送、0 次 SSH 不可用，跑后 smoke 通过 |
| `RUNTIME-VERSION-01`（candidate） | 上游发行版版本与容器 `latest` 标签/锁定 digest 可能不同步 | 在目标容器内部读取版本命令和包管理器 NEVRA；以实际服务版本为准，并将 runtime base/package 锁与 upstream release 分开记录 | 若镜像实际版本不满足目标版本，禁止基准；改用官方可验证的匹配版本包并再次运行时核验 | 389 Directory Server 3.3.1、MySQL Server 26.7.1、TiDB v8.5.8 |
| `RUNTIME-CLI-01`（candidate） | 目标以应用 CLI 启动，选项枚举、二进制路径或日志级别可能随包版本变化 | 从最终 runtime image 执行实际入口 `--help`，探测 `command -v`/绝对路径和配置枚举；在正式 fuzz 前用该完整命令启动服务并执行协议 readiness | 配置值须被当前 runtime 接受，精确 target stub 存在且为 executable ELF；服务层 handshake 通过后才允许运行正式轮 | pynetdicom 3.0.4：`storescp -ll warning` 被拒，合法值为 `warn`；官方 Python image 的解释器是 `/usr/local/bin/python3`，不是 `/usr/bin/python3` |
| `RELEASE-IDENTITY-01`（candidate） | 官方发布归档、源码 tag 或构建锁与运行时内嵌版本字符串不一致，且上游发布/tag 身份可独立验证 | 分别记录官方发布版本、tag/commit、源码归档哈希和真实运行时版本探针；只在来源证据明确时按官方发布身份标识基准，并显式披露内嵌版本差异 | 发布/tag 与 commit 或归档哈希可复验；构建锁和运行时探针均随包保存；无法解释的版本差异阻止正式基准 | ApacheDS 2.0.0.AM27（JAR 元数据为 AM28-SNAPSHOT）；SSDB 1.9.9（`ssdb-server --help` 仍报告 1.9.8） |

### 批次验收记录

- 第 27–31 项均分别生成独立 ZIP；每包包含对应实现、来源锁、适配脚本、正式结果和校验清单。Qpid 在发现初次运行的计时起点早于 dry-run 结束后，废弃该轮报告并重跑；只以 1,802 秒有效时长的完整轮次交付。
- 五项完成后已删除本批专用 Docker 镜像。镜像清理必须在正式结果、post-run smoke/replay、ZIP 与 SHA-256 验证完成之后进行，并按精确镜像 tag 清理，不能用宽泛 prune。
- 推荐顺序第 32 项 ActiveMQ Classic 6.4.0 完成 1,801 秒正式运行、119/119 队列回放和独立 ZIP/SHA-256 校验；清理使用其精确容器名与镜像 tag。该项把容器网络内回放与 STOMP receipt/frame 约束纳入经验。
- 推荐顺序第 33 项 Apache Artemis STOMP 2.57.0 完成 1,802 秒正式运行、64 条队列回放和独立 ZIP/SHA-256 校验；清理使用其精确容器名与镜像 tag。该项扩展了 Java broker 的 STOMP profile，并再次验证容器网络内回放、静默队列分类和指标来源标记。
- 推荐顺序第 34 项 RabbitMQ STOMP 4.4.0 完成 1,801 秒正式运行、100 条队列回放和独立 ZIP/SHA-256 校验；99 条产生可识别 frame，1 条正常关闭但无可识别响应，0 timeout/reset/error。正式统计为 2,472 execs、100 paths（95 新发现）、100% stability、0 crash/0 hang、`cycles_done=0`。RabbitMQ 的 `host:localhost` 会选择名为 `localhost` 的 virtual host；本 profile 的测试账户只配置在默认 `/` 上，因此将 smoke 与语料统一为 `host:/` 后全部通过。应把 STOMP `host` 视为应用层 vhost selector，不能按 TCP hostname 推断。后跑 smoke 通过；正式队列回放后 broker 仍健康。AFLNet bitmap 为 0%，本 profile 使用黑盒响应状态反馈，不代表 Erlang 源码覆盖。
- 推荐顺序第 35 项 389 Directory Server 3.3.1 完成 1,801 秒正式运行、164/164 队列连接和独立 ZIP/SHA-256 校验；回放得到 794 个完整 LDAP response frame、3 个无响应样本、50 次等待额外 frame 超时，0 reset/其他错误；后跑匿名 Bind、RootDSE Search smoke 通过。正式统计为 3,568 execs、164 paths（162 新发现）、100% stability、0 crash/0 hang、`cycles_done=0`。官方 `quay.io/389ds/dirsrv:latest` 实际为 2.4.6，不能用于 3.3.1；改用 Fedora 45 稳定 `389-ds-base-3.3.1-3.fc45` 后再次以 rpm NEVRA 与 `ns-slapd -v` 双重核实。预检也发现 LDAP 外层 BER 长度读取多消费一个字节，以及 AFLNet 拒绝 shell 脚本目标；以真实 RootDSE smoke 修复 BER reader，并改用静态 ELF readiness probe 后预检通过。AFLNet bitmap 0% 仅说明该 black-box state-feedback profile 没有源码覆盖数据。
- 推荐顺序第 36 项 ApacheDS 2.0.0.AM27 完成 1,801 秒正式运行、111/111 队列回放和独立 ZIP/SHA-256 校验；正式统计为 3,772 execs、111 paths（109 新发现）、100% stability、0 crash/0 hang、`cycles_done=0`。回放共收到 154 个完整 LDAP 响应帧，0 无响应、0 reset、0 错误；86 次是等待后续帧的有界超时。真实匿名 Bind 与 RootDSE Search 在跑前、跑后均通过。归档服务 JAR 显示 AM28-SNAPSHOT，但 Apache Directory 官方明确说明 AM27 release 包含此元数据，归档 SHA-512 匹配后仍以发布 artifact AM27 标识；该差异新增 `RELEASE-IDENTITY-01` 候选经验。正式结果包校验后删除精确容器、标签镜像和悬空构建镜像，回收 512.9 MB Builder cache。AFLNet bitmap 0% 仅代表本 profile 未提供可解释的 ApacheDS JVM 源码覆盖。

- 推荐顺序第 37 项 OpenLDAP 2.7.2 的官方签名归档通过 GPG 与 SHA-256 校验。正式轮次为 1,801 秒、4,131 execs、127 paths（125 新发现）、100% stability、0 crash/0 hang、`cycles_done=0`。队列 replay 为 127/127 连接、153 个完整 LDAP response frame、80 个单次输入静默、37 次等待下一帧的有界超时、0 reset/错误；跑前和跑后真实匿名 Bind 与 RootDSE Search 均通过。一次单输入没有完整响应不等于服务 hang：LDAP Unbind 等单向操作应标注为无需回复，并在整个队列之后用独立应用层探针判断服务健康。此案例形成 `LDAP-ONEWAY-01`，并再次验证黑盒状态反馈的 bitmap 不能解释为源码覆盖。

- 推荐顺序第 38 项 Netopeer2 2.8.21 按 2026-11-10 核验的上游发布版构建，源码与 libyang 6.4.13、libnetconf2 4.6.4、sysrepo 5.2.27 均按归档 SHA-256 锁定。正式轮为 1,801 秒、1,405 execs、62 paths（59 新发现）、100% stability、0 hang、`cycles_done=0`；黑盒状态反馈的 bitmap 为 0%，不代表源码覆盖。NETCONF 走 SSH subsystem，因此 profile 以隔离的 TCP-to-SSH bridge 提供每 testcase 新 SSH 会话；烟测使用只读 subtree filter，避免保存整份 datastore 响应。队列 62/62 连通、20,728 个完整响应帧、20,676 个 RPC reply、52 次有界等待、0 reset/网络错误；hello-only seed 仅收到 server hello 属于预期。AFLNet 报告 26 个 `unique_crashes`，正式轮记录 28 次服务恢复；因该 ELF monitor 在 SSH health check 失败时合成 SIGSEGV，这些值不能直接归因于 Netopeer2。26 个候选各复放 3 次后均未导致服务不可用，跑后 filtered `<get>` smoke 通过，故均保留为未复现告警。本案例新增 `HEALTH-MONITOR-TRIAGE-01`，并再次验证外部服务 recovery、NETCONF framing、查询安全及 crash 归因规则。详细证据见 NETCONF profile `ACCEPTANCE.md` 与 `results/netconf-30m/`。

## 第七批：推荐顺序第 39–43 项

以下条目将协议案例提炼成自动基准化框架可执行的检查点。每个协议 ZIP 仍只保留该实现的构建、适配、结果和验收材料；这份经验库集中维护跨实现规则。

### 39. CockroachDB v26.2.11（PostgreSQL wire）

- 30 分钟正式轮为 1,801 秒、3,441 execs、36 paths（27 新发现）、100% stability、0 crash、11 个 AFLNet hang 候选。后续分类不能把 AFLNet 标签直接当成目标缺陷。
- 36/36 queue 样本连接成功；11 个候选单独复放均表现为 connection reset 且无响应数据，服务保持运行，新的 `SELECT 1` smoke 通过。因此保留为未确认的协议级断开/不完整输入候选，不确认为持续挂起。
- 框架规则：异常计数、单样本复放结果、目标容器状态和跑后协议 smoke 要各自保存，不能由一个 crash/hang 计数替代。

### 40. QuestDB 10.1.0（PostgreSQL wire）

- 30 分钟正式轮为 1,800 秒、2,367 execs、38 paths（29 新发现）、100% stability、0 crash/hang。queue replay 为 37/37 连接、353 个响应 frame、35 个 ReadyForQuery、1 个有意语法错误、0 reset/网络错误；idle-read timeout 与已收到的有效响应分别记录。
- 框架规则：PostgreSQL wire 的一个 testcase 可产生多 frame；计数窗口中的静默等待可能与响应并存，必须区分协议 frame、SQL error 和有界 idle timeout。

### 41. MariaDB Server 13.0.2（MySQL Classic）

- 30 分钟正式轮为 1,801 active seconds、7,191 execs、408 paths（400 新发现）、100% stability、0 crash/hang、`cycles_done=0`。该黑盒网络状态反馈的 `bitmap_cvg=0%` 不是源码覆盖。
- 适配器解析 MySQL Classic 四字节包头（3 字节小端 payload 长度加 sequence ID）。auth proxy 消费 server-first greeting，因此适配器显式生成合成初始状态 0；parser test 和短预检的 IPSM 均验证 `0 -> SQL response state`，避免 AFLNet 初始状态表找不到 0。
- 认证用 loopback proxy 在每个 testcase 重新向真实服务器握手，随后原样转发 `COM_QUERY`；认证不在本轮 fuzz 范围。自动框架应在 profile 中明确协议边界，并将认证 smoke 和 fuzz 输入层分开。
- 408/408 queue 样本都收到非空响应（276,630 bytes、10,949 packets）；18 次 socket response-collection errors 和 68 次 350ms idle-read timeouts 不能直接等同 server failure。容器保持 running、正式测试后重启数不变，`SELECT 1` 跑后 smoke 通过；日志中的 aborted client sessions 按畸形/不完整包导致的单连接关闭分类。
- 该次 replay 的 18 个 socket errors 只以聚合计数落盘，缺少逐样本 error type；框架规则要求进一步按样本记录 connect/send/read/EOF/timeout，并和目标 restart/health 探针关联，避免汇总数无法复核来源。

### 42. MySQL Server 26.7.1（MySQL Classic）

- 官方 26.7.1 镜像通过运行时 `SELECT VERSION()` 断言为 26.7.1；Oracle image 初始化阶段先启动临时 mysqld，再切换到 3306 正式服务，故 `RestartCount` 在 fuzz 前已为 1。正式 30 分钟轮和 queue replay 后该值未增长。自动框架应保存正式 fuzz 前基线，并比较 campaign 中的增量，而不是因初始化阶段非零重启计数直接判目标失败。
- 正式轮为 1,800 active seconds、6,103 execs、285 paths（277 新发现）、100% stability、0 variable paths、0 crash/hang、`cycles_done=0`。网络 response-state 轮的 bitmap 为 0%，不作源码覆盖解释。
- 队列 285/285 均连接且全部收到非空响应，共 5,731 个 MySQL packets；5 个 response-collection `ConnectionResetError` 均发生在已有响应字节之后，157 个对端关闭、123 次 350ms idle-read timeout 另计。fresh `SELECT 1` smoke 通过，目标运行且没有正式轮新增重启。
- 相比 MariaDB 本轮聚合型 replay 证据，逐样本回放器记录了 connect/send/receive error、peer close 和 idle timeout。框架应保留这种分层，防止接收阶段 reset 被并入“连接失败”并丢失收到的数据。

### 43. TiDB v8.5.8（MySQL Classic）

- 官方 self-managed release index 在 2026-11-10 核验时将 v8.5.8 列为最高已发布稳定 LTS 版本。运行时 `/tidb-server -V` 与目标版本匹配；PD、TiKV、TiDB 三个官方镜像分别锁定 digest。单节点部署仍要按三个组件建 readiness 顺序，不能把 TiDB SQL 端口单独启动成功当作集群就绪。
- 首次启动诊断发现该镜像使用 `-P=4000` 指定 SQL 端口，且可执行文件位于 `/tidb-server`。启动错误应先检查容器 usage，而不是重复长时间轮询端口。AFLNet 初次 dry-run 还暴露 MySQL auth proxy 消费 greeting 后缺少合成初始状态 0；补入 state 0 并添加 parser assertion 后，60 秒预检通过。这一案例再次支持 `STARTUP-ARG-01` 和 `MYSQL-STATE-01`。
- 正式轮次为 1,801 active seconds、5,247 execs、283 paths（275 新发现）、100% stability、0 variable paths、0 AFLNet crash、2 AFLNet hang candidates、`cycles_done=0`。这是 MySQL 响应状态黑盒反馈，bitmap 0% 不代表 TiDB 源码覆盖。
- 队列 283/283 连接成功且全部收到非空响应（170,100 bytes、7,670 packets）；2 次 `ConnectionResetError` 均发生在已有响应字节后，另有 118 个 peer close 与 163 次 350ms idle-read timeout。两个 hang 候选各自回放时返回两个 SQL error packet、收到 122 bytes 后 idle timeout；回放后 `SELECT 1` smoke 通过。
- Docker 事件包含两个 `server-recover.sh` 主动 restart（exit 0），以及一次 TiDB 处理 `SHUTDOWN` 语句后的 graceful exit 0。官方语义要求 `SHUTDOWN` privilege，并停止客户端连接的 TiDB 实例；本 profile 的 auth proxy 使用 root，因此把管理命令退出与 AFLNet crash 分开记录。容器 restart policy 自动拉起后，PD/TiKV/TiDB 仍健康；`server-health-evidence.txt` 保存事件与 restart count。TiDB 同时写出 21 条 per-connection handler panic 日志，不能把这些日志直接转换为 process-level crash 计数。
- 该案例形成 `MYSQL-PRIV-01`、`CLUSTER-01`、`RECOVERY-01` 和 `STARTUP-ARG-01` 候选经验：声明代理账户权限、锁定所有集群组件、核对每次 recovery 事件、让 profile 参数错误在长时间 readiness polling 前暴露。


## 第八批：推荐顺序第 44–48 项

### 44. Vitess v24.0.5（MySQL Classic / vtgate）

- 版本锁必须验证目标容器内的真实版本。浮动别名 vitess/vttestserver:mysql84 实际解析到 v25.0.0-SNAPSHOT，虽可启动也不满足 v24.0.5 锁定目标；立即移除该别名镜像，再使用官方版本化 tag 与 digest，最后在运行时断言 Git revision。该案例再次支持 ID-01 与 RUNTIME-VERSION-01。
- vttestserver 在一个容器内启动 vtcombo/vtgate 和 backend MySQL。MySQL 前端端口是 vtgate 的 33703，backend mysqld 使用 33702；框架需从启动参数/服务发现构造端口角色表，协议 smoke 与 AFLNet 都应访问用户协议 frontend，而不是只选一个“看起来像 MySQL”的监听端口。此观察形成 SERVICE-ENDPOINT-01 候选。
- Vitess MySQL 查询帧为四字节 classic packet header 加 COM_QUERY 字节和 SQL。请求 body 不以 NUL 结尾；本轮 startup/dry-run 发现附加 NUL 会让 SQL 请求不被正常接受。框架的协议 adapter 应把 framing 和命令 payload 分开建模，并以 SELECT 1 的真实回包加尾随字节边界测试验证，形成 MYSQL-COMQUERY-01 候选。
- loopback auth proxy 为每个 testcase 新建 vtgate 会话并处理 server-first greeting/authentication，因此 AFLNet seed 从认证后的 query packet 开始。MySQL response-state parser 需要合成状态 0，后续才会出现 SQL response state；该案例再次支持 MYSQL-AUTH-01 与 MYSQL-STATE-01。target scope 仅包含一个 unsharded keyspace 的 vtgate MySQL 查询路径，不涵盖 topology gRPC、tablet-control 或 backend MySQL。
- 正式轮 1,801 active seconds、7,415 execs、362 paths（354 新发现）、100% stability、0 crash、0 hang、cycles_done=0。queue 362/362 成功连接；79 次 connection reset 都在读取到响应字节后发生，不能折算为无响应/连接失败；245 次 peer close 与 38 次 idle timeout 单独统计。AFLNet hang 数为 0，故无 hang 候选复现任务；跑后 SELECT 1 通过，container restart count 为 0。按 REPLAY-02 将“收到响应后 reset”与 replay infrastructure failure 分开记录。
- AFLNet feedback 为 MySQL response state；bitmap 0% 只描述 AFL-instrumented helper，不是 Vitess 源码覆盖。正式 campaign、queue replay、跑后 smoke、restart count 和镜像清理均须分阶段记录。

### 45. MediaMTX v1.21.3（RTMP v3）

- RTMP C0/C1、服务器 S0/S1/S2、客户端 C2 是有依赖关系的握手阶段。AFLNet 原始语料不能直接复用某个固定 C2；本 profile 的 loopback bridge 每条连接读取服务端 S1，并将其回显为 C2 后才转发 AMF0 命令。自动框架应把 handshake bridge 明确建模为协议适配层，并用握手版本、完整响应长度和 connect `_result` 做前置及跑后 smoke。
- AFLNet 的 response parser 结果会由 AFLNet 自身释放，必须使用其 `ck_realloc`/`ck_alloc` allocator family；普通 `malloc`/`realloc` 与 `ck_free` 混用会触发 AFLNet allocator abort。将 adapter parser test 与短时实际 fuzz preflight 作为构建验收门槛。
- AFLNet 初始无响应轮询会跨越常见的短 handshake 等待值。对经过代理桥接的 RTMP profile，应测量 client/server handshake 和 AMF 响应时序，并协调 `-D`、`-W`、`-w` 与 `-t`，确保目标不会在 AFLNet 判超时前被 proxy 提前断开；用真实响应图验证路径状态，而非只看 AFL bitmap。
- Go 目标的原生覆盖采集需要可写的 `GOCACHE` 和预建的 covdata merge 目录；对非 root 容器要把权限和输出目录纳入 profile。正式 campaign 覆盖与独立 post-smoke 覆盖分别归档，避免把 smoke 命中合入模糊测试指标。
- 将确定性 RTMP seeds 烘焙进镜像并以只读语料驱动测试，避免容器以非 root UID 运行时试图重写 root-owned seeds。报告分别给出 AFLNet 响应状态与目标 Go 覆盖；本轮为 1,800 秒、5,567 execs、3 paths、100% stability、0 crash/hang、Go statements 8.0%。

### 46. NGINX 1.30.6 + nginx-rtmp-module v1.2.2（RTMP v3）

- 版本解析要区分 NGINX stable 与 mainline：上游当前将 1.30.6 列为 stable、1.31.8 列为 mainline。nginx-rtmp-module 的最新 tag 是 v1.2.2，锁定 commit `23e1873aa62acb58b7881eed2a501f5bf35b82e9` 和归档 SHA-256。模块源码内部版本宏仍写 1.1.4，不能只用该宏判定 release identity；自动框架应保存 tag、commit、归档哈希和运行时探针各自的来源。
- RTMP fuzzing 前置仍需逐连接动态完成 C0/C1、S0/S1/S2、C2 握手，再发送 AMF0 命令；固定 C2 seed 不足以跨连接复用。正式轮和 queue replay 均经同一 loopback bridge，3/3 队列样本完成握手；跑前与跑后 connect `_result` smoke 通过。此项再次验证 `RTMP-HANDSHAKE-01`。
- NGINX build-time 配置检查与运行时 prefix 文件系统要分开：root 下的版本/配置检查可能生成 root-owned PID 或 access log，导致之后的非 root campaign 无法写入。每次启动前预建并授权 `logs`、PID 与 coverage 输出目录，避免复用 build-time 文件；用真实 RTMP 握手预检确认问题已解决后再开始长跑。此案例形成 `NGINX-RUNTIME-PREFIX-01` 候选规则。
- 正式轮为 1,816 active seconds、4,996 execs、3 response paths、100% stability、0 crash/hang，`cycles_done=24`。队列回放中 3/3 已完成握手，共发送 13 条消息、收到 10,171 bytes；1 个有界 idle timeout 单独记录，不能与握手失败或服务挂死混为一类。正式轮和回放各自保留独立 coverage 数据。
- NGINX 与 RTMP module 的 GCC/gcovr 合并覆盖报告为 13.6% 行覆盖（7,886/58,049）；AFLNet `bitmap_cvg=0.01%` 是 helper instrumentation 数值，不替代目标 coverage。自动框架应给每类指标加上采集对象和阶段标签。
- 验收通过后按精确容器名 `nginx-rtmp-30m` 与镜像 tag `nginx-rtmp-aflnet:1.30.6-module-1.2.2` 删除，保留 build lock、正式结果、回放、烟测、coverage 和清理记录供审计。

### 47. SRS v6.0-r3（RTMP v3）

- 版本锁定官方 v6.0-r3 release 与 commit `9f6d88164c8608d80ac41264998e80b8076d5e43`；运行时版本探针显示 v6.0.195。版本身份需同时保留 release tag、源码 commit、归档哈希和运行时版本，不能只从可执行文件的内部版本字符串推断发布版本。
- SRS 即使关闭实际转码引擎，部分 FFmpeg 相关符号仍被目标构建引用。直接完全关闭兼容组件会造成链接失败；框架应先扫描目标配置和链接错误，区分“运行期关闭的功能”与“构建期仍需提供的接口”，再选择最小 stub 或兼容依赖，并以目标二进制及配置证据证明 fuzz 范围没有启用转码。
- SRS PID 文件默认相对当前工作目录写入 `objs`。只让二进制目录可写仍不足够；每个独立服务阶段都要创建隔离且可写的工作目录，并确认 PID、日志和 GCC coverage 数据都落在各自目录。正式轮 1,801 秒、4,161 execs、3 response paths、100% stability、0 crash/hang、`cycles_done=26`；3/3 队列样本完成动态 RTMP 握手，发送13条消息、收到12,428 bytes。
- 使用 `-fprofile-abs-path` 固定 gcda/gcno 中的源码位置，且按 preflight、campaign、replay、post-smoke 分开清零及归档覆盖计数。SRS 原生 GCC/gcovr 报告为23.4%行（8,148/34,747）、31.1%函数、9.4%分支；AFLNet `bitmap_cvg=0.01%` 只表示 adapter/helper instrumentation，不可替代 SRS 源码覆盖。此案例再次验证 `RTMP-HANDSHAKE-01` 与指标来源标签规则。
- 框架候选规则 `BUILD-FEATURE-DEPENDENCY-01`：触发条件是 profile 关闭某构建 feature 后出现该 feature 接口的链接引用；动作是保留最小兼容 stub/依赖并明确将运行时 feature 关闭；验收要求目标可执行文件链接成功、运行配置能证明 feature disabled、协议 smoke 和正式 coverage 都只计目标进程。

### 48. ZLMediaKit master `fb3265725f08`（RTMP v3）

- GitHub Releases 页面截至2026-11-11没有已发布 release；因此把官方 master 当前 HEAD `fb3265725f0880da1f52a3cc6e6eb04bbc327fa3`、所有子模块 commit 与源码归档 SHA-256 一起锁定，版本字段明确标成 `master@fb3265725f08`，不能伪装成 release 版本。框架触发 `RELEASE-IDENTITY-01` 后应保留“无发行版、固定源码快照”的来源说明和可复验哈希。
- 默认相对日志目录按可执行文件所在目录解析，而非进程工作目录；非 root 容器运行时必须在 `/opt/zlmediakit/log`（以及 profile 实际使用的 www/snap、ffmpeg、objs）预建可写目录。只调整 fuzz 的 cwd 无法修复二进制相对目录的权限问题。预检需启动真实服务、验证 RTMP connect、再做 SIGTERM 优雅退出，不能以端口瞬间打开代替运行验收。
- 为满足 bundled ext-codec 对 FLV/MOV 符号的链接引用，构建保留 `ENABLE_MP4=ON`，同时运行配置关闭 MP4/转封装和其他非 RTMP 服务；框架应把 CMake feature 与 runtime listener/conversion 分成两层 profile 字段，不以一个 option 推断运行期暴露范围。
- Ubuntu gcovr 7.0 无法解析 vendored PugiXML 的一份 gcov metadata。只排除 `Onvif/pugixml.cpp` 对应 `.gcno/.gcda` 后，剩余目标报告可正常生成；不要因此跳过整棵 third-party 目录。正式轮覆盖为10.3%行（3,899/37,718）、14.3%函数、5.5%分支；对应原生报告明确标注省略的 vendored file 和 denominator，AFLNet bitmap 仍单独报告。
- 正式轮 1,800 秒、2,732 execs、3 response paths、100% stability、0 crash/hang、`cycles_done=17`。3/3 队列样本完成握手，13条消息共收到10,294 bytes；一个输入在已有多个响应后发生有界 idle timeout，0 reset、连接/发送错误或 peer close。服务跑后重新启动并通过握手/connect `_result` smoke，三个阶段均 SIGTERM 优雅退出；正式轮后已删除精确 tag 和本批四个悬空预检镜像 ID。
- 框架候选规则 `COV-TOOLCHAIN-COMPAT-01`：触发条件是 gcovr 解析 `.gcno/.gcda` 时仅在单个 vendored source 上报格式错误；动作是隔离并排除该精确 translation unit、保留其余 native coverage；验收要求报告中写出排除文件、代码总行数与覆盖 denominator，且再次通过 target smoke。`RTMP-HANDSHAKE-01` 在本实现再次验证：跨连接 C0/C1 与服务端 S1 必须在 bridge 中完成动态 C2 回显后才传递 RTMP 命令。

### 49. Redpanda v26.2.6（Kafka protocol）

- 目标版本以官方发布页与不可变镜像 digest 双锁定：Redpanda v26.2.6 / Git `06e1aca30b726c8de9dc9db5c2b83b4da8edf6d0`，镜像 `docker.redpanda.com/redpandadata/redpanda:v26.2.6@sha256:8b1076e0d61bfceb66594dc01536427ce0b529f8ead35fdab9763ab6085891ce`。容器内 `rpk` 与 server 二进制版本探针均须与锁匹配。
- Kafka 协议状态反馈为黑盒响应分类：请求 correlation ID 与响应帧对齐后提取响应状态。目标 broker 未以 AFL 插桩，因此 `bitmap_cvg=0.00%` 只描述 AFLNet/helper bitmap，不是 Redpanda 代码覆盖；交付报告要把状态图、helper bitmap 与目标 coverage 分栏，并明确没有原生覆盖数据。
- 每个 testcase 在独立 Redpanda 进程和空数据目录中启动，以避免 topic、offset 与日志状态跨样本污染；正式轮前后分别执行 API sequence 和 `rpk` topic/produce/consume smoke。长跑以外的 readiness 等待应纳入 bounded startup guard，AFLNet `-K` 终止目标进程后每轮需创建新 socket。
- AFLNet 原始 `queue/` 保存可直接发送的 TCP byte stream；`replayable-queue/` 与 `replayable-new-ipsm-paths/` 则由 KL-message 保存器写入每个消息前置 4-byte little-endian 长度。回放器必须显式识别输入容器格式：只对确认过的 KL-message 格式剥离长度前缀，不能将前缀发给 broker，也不能对 raw queue 一律剥除。用已知 Kafka 帧长度断言、运行格式识别单测和三类目录各自的统计验收。该做法形成候选规则 `AFLNET-REPLAY-FRAMING-01`。
- 正式轮为 1,800 秒、974 execs、10 paths、100% stability、0 crash/hang、7 个 IPSM states。三类回放目录合计 27 个新进程样本、42 个响应帧，0 malformed/transport error；跑后 5/5 API smoke 通过。三项计数按目录分别报告，目录之间样本可能重叠，不把它们误写成 27 个唯一 corpus 文件。
- Kafka adapter/parser、response-state graph、broker 运行版本和原生覆盖是不同证据来源。把 `AFLNET-REPLAY-FRAMING-01` 保持 candidate，等在另一个协议及 AFLNet 版本上复验后再提升状态。

### 50. FerretDB v2.7.0（MongoDB Wire Protocol OP_MSG）

- FerretDB 的官方 Go 生产二进制未插桩。AFLNet 普通插桩启动检查会拒绝目标；改用 `-n` 后虽能完成 seed dry-run，零 helper-bitmap novelty 仍会阻止变异样本进入队列。为黑盒响应状态输入增加独立的 response-path novelty 保留逻辑，只有保存输入后才把新路径纳入 IPSM。该机制形成 candidate 规则 `AFLNET-STATE-ONLY-01`：无目标插桩时分开计算协议响应状态新颖度与 AFL bitmap，并要求队列中新状态数、IPSM 图及 replayable 状态路径互相核验。
- 正式计时器为 30 分钟，最终 1,506 execs、24 queue paths（17 新发现）、4 个响应状态、10 条 IPSM 边、100% stability、0 crash/hang；平均约 0.84 exec/s，第一轮完整队列未遍历。helper bitmap 为 0%，不是 FerretDB 源码覆盖。
- 原始 queue、KL 长度前缀 `replayable-queue`、`replayable-new-ipsm-paths` 分别有 24、24、19 个样本。格式分层后 67 个目录样本均在新进程中复放，收到 216 个 MongoDB 响应；138 个成功、78 个命令/协议错误回复。31 个输入以对端关闭或 10 秒接收等待结束，逐样本记录且不能直接折算成 crash/hang；67 个 FerretDB 进程均正常退出。跑后 15 个新进程 smoke 返回 36 个 `ok:1` 回复。
- 自动框架经验：为 AFLNet `-n` 增加无副作用的状态路径签名计算，不能从辅助 bitmap 推断目标覆盖；分别落盘原始 stream、KL framing 和新增 IPSM 路径，并按目录计数。候选规则尚需在另一种未插桩服务和 AFLNet 修订版上复验。

### 52. Apache Cassandra 5.0.9（Cassandra Native Protocol v4）

- 官方 Apache 下载页核验 5.0.9 GA，目标镜像按 amd64 manifest digest 锁定；每次 readiness 不以 9042 的 TCP connect 为准，而以 `system.local.release_version=5.0.9` 查询通过为准。启动日志中的 native listener 早于 CQL 服务完全就绪，短 smoke 首轮因此曾误判未启动。
- AFLNet `-n` 的 no-forkserver 网络路径在首个 testcase 后忙等未回收的 helper zombie。源代码显示 `send_over_network()` 等待 `kill(pid,0)` 失败发生在 `run_target()` 的 `waitpid()` 之前；加入窄条件跳过 no-forkserver 专用等待后，10 秒短预检得到 2 execs 并完成 SIGINT 收尾。经验候选 `AFLNET-NOFORK-REAP-01` 要求短预检确认超过 seed dry-run，并观察多次 testcase、最终 stats 与信号关闭，而不能只看 AFLNet 启动横幅。
- 该数据库冷启动约 1 分钟。正式 profile 复用一个隔离 JVM，每例用 CQL 删除全部非 system keyspace，且首次启动前清空数据/commitlog/saved-cache/hints；这属于逻辑隔离，系统表、进程缓存和 compaction 行为仍可能跨样本保留。队列回放采用同一 reset contract，报告必须明确它与每样本全新 JVM 的差异，不能从 keyspace reset 推断进程级隔离。
- 30 分钟轮为 1,802 秒、418 execs、28 paths、100% stability、0 AFLNet unique crash/hang、`cycles_done=0`。AFLNet helper bitmap 为 0%，不代表 Cassandra 源码覆盖；首轮队列未遍历，结果只作有界基线。
- 服务端 fuzz 日志有 18 个 `Unexpected exception during request` decoder 记录（17 次 `ArrayIndexOutOfBoundsException`、1 次 `IndexOutOfBoundsException`），而进程没有退出。81/81 队列样本的 reset/readiness 正常，收到 262 个响应、另有 4 个 bounded timeout 和 6 个 connection reset。三个保存输入在新进程回放 3/3 触发 `Message$Type.fromOpcode` 中 opcode 索引越界，但各自只关闭客户端连接，目标持续可用、跑后 13-response smoke 通过。该案例支持 `TRIAGE-03`：服务端 decoder exception、连接错误、进程 crash、服务不可用应独立计数，`unique_crashes=0` 不能掩盖请求级异常，异常日志也不能直接计成进程 crash。
- 容器 bind mount 输出目录在宿主上映射为不可访问 UID，queue 子目录为 0700。脚本退出钩子需放宽本次结果树权限，并从宿主重新检查；容器内 root 能读并不证明交付可读，形成候选规则 `RESULT-PERM-01`。

### 51. MongoDB Server 9.0.8（MongoDB Wire Protocol；完成）

- 官方 release notes 将 9.0.8 列为 2026-11-10 发布的 patch 版本；目标锁定官方 linux/amd64 manifest digest 和 mongod GitVersion。host kernel 7.0.12 时官方二进制依照产品保护逻辑拒绝启动；升级后使用 `7.2.15+kali-amd64`，版本断言、实际 OP_MSG ping 和五类命令 smoke 全部通过。这一前后对照验证了 `MONGODB-KERNEL-GUARD-01` 的前置决策价值，但规则仍需跨产品验证。
- AFLNet `-n` 黑盒状态反馈要求其受监督的 target 进程可在 testcase 后退出，而 MongoDB 是常驻服务。采用独立 ELF holder 作为 AFL target，并由 cleanup hook 停止 `mongod`、创建全新的空 WiredTiger dbPath、重启服务后再处理下一例；MongoDB 冷启动时间计入每次执行。该生命周期桥接经验形成候选 `AFLNET-PERSISTENT-SERVICE-01`，自动框架应将 holder 与协议服务作为不同进程角色建模，并验证 reset hook 与 readiness。
- 正式轮约 1,802 秒、861 execs、24 response-state paths、17 found paths、一个 cycle、100% stability、0 unique crashes/hangs、94 MiB peak RSS。`bitmap_cvg=0%` 只是 helper bitmap；MongoDB 官方发行二进制未插桩，不得报告为 server source coverage。
- 67 个队列样本在每例全新服务进程与空数据目录下回放，得到 231 响应（132 成功、96 MongoDB error replies、3 个 parser 未分类响应）。40 个输入只出现 request-level receive event：32 次连接关闭、8 次有界读取超时；所有回放 mongod 受控停止码均为 0，日志无 fatal assertion、segmentation fault 或 panic。跑后三轮五种命令 smoke 返回 36/36 个 `ok:1` 响应，且每次停止后监听器关闭。
- 交付 ZIP 与内部 244 项清单通过校验后，删除本项三个容器、专用 benchmark 镜像和精确锁定的 MongoDB 9.0.8 基础镜像；复核没有残留 MongoDB 容器或上述 image tag。该案例再次验证 `CLEANUP-01`：先校验交付物，再按镜像 ID 精确清理。
- 第 50 项 FerretDB 验证的是兼容实现；它不能替代本项的 MongoDB Server 结果。正式范围仅为未认证独立节点的 OP_MSG/TCP，不外推至 TLS、认证、压缩、旧 opcode、复制集、分片或完整命令面。

### 53. ScyllaDB 2026.3.5（Cassandra Native Protocol v4）

- 产品身份需用产品二进制和 image digest 共同断言。2026.3.5 的 system.local.release_version 是 3.0.8 compatibility value，不能拿它当产品 release version 或写入矩阵版本栏。版本号用 2026.3.5，运行时完整 binary string 与 pinned official linux/amd64 image digest 保存在 source lock。
- 9042 TCP listener 可先于 CQL ready。启动检查应执行受版本断言的 SELECT，而不能只用 TCP connect。campaign 前清空数据、commitlog、saved-cache、hints；每 testcase 逻辑删除非 system keyspaces，replay 使用相同 reset contract，必须声明单一长寿命进程下系统表和缓存状态仍会跨 testcase。
- 2026.3 的默认 Tablets 与 SimpleStrategy 不兼容。使用 SimpleStrategy 做协议 smoke 时应明确在创建 keyspace options 中关闭 tablets；不应把此错误误诊为 CQL parser 或服务启动失败。反馈覆盖表格本身也应记录 tablets/replication strategy 约束。
- 官方 Docker 指南的 ScyllaDB 运行时最低内存是 1.5 GiB；本次将数据库配置为 1.5 GiB，并给 fuzzer/容器辅助开销留 3.2 GiB cgroup 总量、2 CPU 配额。资源不足可能在服务器 readiness 前失败，故先以短预检验证 cgroup 与启动参数，再进入长轮。
- AFLNet `-n` 网络模式仍要求一个可执行 ELF placeholder；镜像的 /bin/true 是 shell wrapper，AFLNet 会在 dry-run 前拒绝它。改用 /usr/bin/python3 -c pass 后预检推进到 testcase。该占位进程不是被测服务；run parameters 必须清楚区分 AFL target stub 和单独管理的 Scylla TCP endpoint。
- 正式轮 1,801 秒、668 execs、34 paths（27 新）、100% stability、0 AFLNet crash/hang、`cycles_done=0`。helper bitmap 0% 不是 ScyllaDB source coverage；bounded timer 尚未遍历完第一周期，应作为初始基线报告。100/100 replay 样本都通过版本 readiness，收到 311 个回复；44 条畸形输入接收/发送事件应与进程 crash/hang 分开统计。跑后三轮四流程收到 39 个有效回复，目标关闭后监听端口关闭。
- 该案例再次验证 READY-01、RESET-03、AFLNET-TARGET-ELF-01、AFLNET-REPLAY-FRAMING-01、TRIAGE-03 和 RESULT-PERM-01；新增候选 CQL-TABLETS-01（按版本记录 keyspace 默认分布模型约束）及 DB-RESOURCE-PREFLIGHT-01（按官方最小要求和 cgroup overhead 分开建模目标内存与容器总内存）。规则用于自动化框架的前置决策和验收，不代表已写入代码或已跨产品验证。

### 62. Unbound 1.26.2（DNS/TCP）

- **按真实 transport 选择 DNS framing。** 本 profile 只模糊 DNS/TCP：每条 query 前有 2-byte big-endian 长度，AFLNet `DNS_TCP` adapter 必须按该长度拆分；不能因为 DNS server 同时监听 UDP，就把 UDP datagram 与 TCP stream 输入混用。响应状态从 QR/opcode/AA/TC/RCODE 解析，profile scope 固定为本地静态 `fuzz.test` zone，不访问外部递归服务。此案例再次验证 `AFLNET-DNS-TCP-01` 和 `DNS-AUTHZONE-READINESS-01`。
- **逐样本冷启动要把 readiness 成本计入吞吐。** 每个 testcase 停止并重启 Unbound，正式 1,800 秒 deadline 的 stats span 为 1,797 秒、1,733 execs（1.08 exec/s）、8 response-state paths、5 cycles、100% stability、0 crash/hang。ready 条件是实际 DNS/TCP query 得到本地答案，而非只检查 TCP connect。自动框架应单独记录 stop/start/query-ready 耗时和 reset-inclusive exec/s；不要为追求更高执行数而隐式改成持久服务。此案例扩展 `RESET-COST-01` 与 `READY-01`。
- **覆盖指标要标明被测对象。** Unbound 未以 AFL instrumentation 编译；AFLNet 使用 `-n` 和 Python helper，`bitmap_cvg=0%` 仅指 helper bitmap，不是 Unbound 源码覆盖。框架应把 target instrumentation、response-state feedback 与 helper bitmap 分字段记录；没有目标插桩证据时禁止输出目标源码覆盖结论。此案例再次验证 `COV-01`。
- **deadline 成功要联合核对 supervisor、stats 与收尾日志。** 1800 秒到时后一次 SIGINT，deadline JSON 记录 child return code 0；终端脚本的外层返回码 124 表示 deadline wrapper 到时。AFLNet 在 stop 时还打印 `WARNING: error waitpid`，但最终 stats 完整、0 crash/hang、队列 replay 与跑后 smoke 均通过。自动框架应保存 signal 次数和两层 return code，核对 stats 时间跨度、目标回收、协议 smoke 与 listener closure；遇到 waitpid warning 应保留日志用于趋势分析，不可单凭 warning 判失败或忽略 cleanup。此案例扩展 `CAMPAIGN-TIMER-01` 和 `AFLNET-NOFORK-REAP-01`。
- **把 raw/KL queue 回放和跑后协议烟测作为独立验收阶段。** 18/18 样本通过 readiness 并产生 18 个 DNS 回复（15 NOERROR、3 NXDOMAIN），0 replay event；随后三轮 A/AAAA/MX/NXDOMAIN 共 12/12 通过，且同一容器内确认 TCP/5300 关闭。框架应把输入解析/发送、响应分类、目标存活和跑后 listener 状态分别落盘，避免只凭 `unique_crashes=0` 判定 profile 正常；此案例补充 `REPLAY-02`、`TRIAGE-03`。
- **先验 ZIP，再精确回收目标镜像。** 12,160,865-byte protocol ZIP CRC/SHA-256 均通过后，按专用 image ID 删除 `unbound-dns-aflnet-bench:1.26.2`，移除 Unbound base alias，保留之后 DTLS 共用的 pinned Ubuntu digest 和 Rocky builder；没有宽泛 prune。中央经验只保存在此文件，未放入 Unbound ZIP。此案例再次验证 `PACK-03`、`IMAGE-CLEANUP-ALIASES-01` 与 `CLEANUP-01`。

本案例新增候选 `DNS-TCP-RESET-01` 与 `AFLNET-STOP-WARNING-01`，并以实际证据扩展 `AFLNET-DNS-TCP-01`、`DNS-AUTHZONE-READINESS-01`、`RESET-COST-01`、`READY-01`、`COV-01`、`CAMPAIGN-TIMER-01`、`AFLNET-NOFORK-REAP-01`、`REPLAY-02`、`TRIAGE-03`、`PACK-03`、`IMAGE-CLEANUP-ALIASES-01` 和 `CLEANUP-01`。这些是面向后续自动基准化框架的触发、判定和验收经验，不表示规则已经自动实现或跨产品验证。

### 63. GnuTLS 3.8.13（DTLS 1.2/UDP）

- **种子兼容性要由目标原生握手证明。** TinyDTLS ClientHello 虽通过通用 DTLS record 检查，但 GnuTLS 返回证书类型不支持，AFLNet 没有有效响应状态。改用 GnuTLS 3.8.13 自带 `gnutls-cli`，经本地 UDP relay 捕获不同 SNI 的真实 ClientHello；3/3 完整握手、echo、dry-run 与 response-state 都通过。框架应保存 seed 来源、目标身份和握手证据，不能只依赖语法检查。新增候选 `DTLS-SEED-COMPAT-01`。
- **UDP listener probe 要解析本地列。** `ss -lunH` 输出为 Netid、Recv-Q、Send-Q、本地地址/端口、peer 地址/端口；GnuTLS replay helper 一度把 peer 的 `0.0.0.0:*` 当成本地列，导致每样本等满 8 秒。对照已知监听输出后改用 local endpoint（split index 3），并用真实 listener open/closed 状态验证。新增候选 `UDP-LISTENER-PROBE-01`。
- **DTLS replay 响应等待必须覆盖实际握手延迟。** 40 ms 的单次 `recv` timeout 漏掉有效 ClientHello 回复；将 timeout 当无响应会造成误分类。将初始响应窗口设为 250 ms，并在每个收到的数据报后保留 150 ms quiet window，修正预检收到 39 个响应，最终队列 replay 得到 1,397 个 DTLS 响应数据报和状态。新增候选 `DTLS-REPLAY-WINDOW-01`。
- **结构解析错误与目标错误分栏。** 正式队列 574 个 raw/KL/IPSM 文件中，128 个在发送前发现 DTLS record 长度或尾部边界损坏；这些输入归为 `parse_error`，没有启动目标，不计入 crash。其余 446 个样本各用全新服务进程完成 readiness，目标在样本后仍存活；无 transport、target-exit、oversize 或 crash/hang 事件。自动报告需同时给出总数、eligible 数、结构错误、目标 readiness 和应用响应。新增候选 `REPLAY-STRUCTURE-TRIAGE-01`。
- **正式 campaign 必须独立于交互终端存活。** 首次尝试因 terminal idle expiration 在约 2 分钟被中止，统计明确作为 partial run 清理而非完成结果；重新启动后由活跃 polling 保持会话，supervisor JSON 记录 1 次 SIGINT/目标 return code 0，`fuzzer_stats` 时间跨度为精确 1,800 秒。自动框架应使用持久 supervisor 和日志文件，并联合检查 supervisor、目标进程和 stats 时间，不以容器存在或 UI 返回状态单独判完成。新增候选 `CAMPAIGN-SUPERVISION-01`。
- **正式轮指标要说明插桩和状态反馈范围。** GnuTLS 3.8.13 与 `libgnutls` 使用 AFL instrumentation；AFLNet DTLS12 parser 提供响应状态反馈。30 分钟得到 17,529 execs、286 paths、20 variable paths、3 cycles、99.31% stability、7.03% bitmap、0 crash/hang。`bitmap_cvg` 是插桩 bitmap 指标，不是 line coverage，也不能与 replay response-state 数互换。
- **依赖最低版本应从上游构建需求中锁定。** Ubuntu 24.04 自带 Nettle 3.9.1，但 GnuTLS 3.8.13 要求 Nettle ≥3.10；使用签名和哈希核验的 Nettle 3.10.2 私有依赖完成构建，不应为了快速通过配置而降低目标版本。
- 独立交付 ZIP CRC 与 SHA-256 校验通过；目标镜像按精确 tag 清理，Ubuntu pinned base 保留供后续 OpenSSL/WolfSSL DTLS profile 复用。经验只写在中央库，没有复制进 GnuTLS ZIP。

本案例新增候选 `DTLS-SEED-COMPAT-01`、`UDP-LISTENER-PROBE-01`、`DTLS-REPLAY-WINDOW-01`、`REPLAY-STRUCTURE-TRIAGE-01` 与 `CAMPAIGN-SUPERVISION-01`，并扩展 `READY-01`、`FRAME-01`、`REPLAY-02`、`TRIAGE-03`、`CAMPAIGN-TIMER-01`、`COV-01`、`DEP-01`、`PACK-03` 和 `CLEANUP-01`。这些规则面向自动化框架的触发、判定和验收，仍需跨实现回归验证。

## 规则状态与后续维护

推荐顺序第 67 项新增 candidate `AFLNET-FORKSERVER-ABI-01`、`AFLNET-MAP-SIZE-01`、`UDP-DATAGRAM-FRAMING-01` 与 `QUIC-SCOPE-01`，并以 supervisor 单调时钟和边界内 stats 刷新再次验证 `CAMPAIGN-TIMER-01`；这些规则仍需跨实现回归后才能标记为 `validated`。

原有通用规则来自 12 个独立交付案例；`PFB-*` 候选来自 13 个 ProFuzzBench 更新目标；`HARNESS-01`、`LIBFUZZER-01`、`SCOPE-02` 由 open62541 实践补充；`PROC-01`、`FRAME-02`、`EXIT-01`、`COV-03`、`ASAN-01` 与 `DEP-01` 由 vsftpd 实践补充；`READY-01` 与 `COV-04` 来自 EMQX，并由 VerneMQ 进一步验证运行时 readiness 与指标来源；`COV-05`、`STARTUP-01`、`STABILITY-01` 由 NanoMQ 实践补充；第 12–21 项另贡献插件、目标原生覆盖、异常复放、协议范围、邮件语料、认证 realm 和进程生命周期等候选规则。推荐顺序第 22–24 项补充 `RESET-02`、`COV-09`、`REPLAY-02` 与 `STABILITY-02`；第 25 项补充 `IRC-01`，并验证了 detached campaign 生命周期、parsed numeric transcript 对照和独立 gcov 队列回放；第 26 项补充 `XMPP-01`、`DEP-02`、`CLEANUP-01`，并以五个未确认 hang 候选的三轮健康探针验证 `TRIAGE-02`、再次验证逐 testcase reset、long-run lifecycle 和状态计数规则；第 27–31 项新增 `CAMPAIGN-TIMER-01`、`AUTH-MECH-01`、`AMQP-FRAME-01`、`JVM-ARGS-01`、`READY-02` 与 `TOOLCHAIN-PROBE-01` 候选，并再次验证 `COV-04`、`CLEANUP-01` 和集中经验库原则；第 34 项补充 `STOMP-VHOST-01`，并再次验证 `STOMP-FRAME-01`、`STOMP-RECEIPT-01`、`HARNESS-EXIT-02`、正式 campaign 计时、静默样本分类与精确镜像清理；第 35 项新增 `LDAP-BER-LENGTH-01`、`AFLNET-TARGET-ELF-01`、`RUNTIME-VERSION-01` 候选并再次验证 campaign 计时、黑盒覆盖来源、队列回放分层计数与精确镜像清理；第 36 项再次验证前两项并新增 `RELEASE-IDENTITY-01`，记录官方发行包标签与内部组件元数据不一致时的证据链、区分队列响应帧和等待额外帧超时。第 38 项新增 `HEALTH-MONITOR-TRIAGE-01`，以 26 个候选 78 次未复现复放验证合成健康告警必须与目标 crash 分开计数，并再次验证 NETCONF SSH bridge、过滤式只读 smoke、framing 和外部服务恢复记录。推荐顺序第 39–43 项补充 `MYSQL-AUTH-01`、`MYSQL-STATE-01`、`MYSQL-PRIV-01`、`CLUSTER-01`、`RECOVERY-01`、`STARTUP-ARG-01`，并为 `FRAME-01`、`REPLAY-02`、`RUNTIME-VERSION-01`、启动阶段 restart baseline 提供 MariaDB/MySQL/TiDB 案例。第 44 项新增 `MYSQL-COMQUERY-01` 与 `SERVICE-ENDPOINT-01` 候选，并再次验证 `ID-01`、`RUNTIME-VERSION-01`、`MYSQL-AUTH-01`、`MYSQL-STATE-01`、`REPLAY-02` 和黑盒覆盖范围规则；第 45 项新增 `RTMP-HANDSHAKE-01`、`AFLNET-ALLOCATOR-01`、`GO-COVERAGE-01` 与 `CORPUS-IMMUTABLE-01` 候选，记录 RTMP 动态 C2、AFLNet allocator family、Go covdata 可写目录与正式轮/跑后覆盖分离。第 46 项再次验证 `RTMP-HANDSHAKE-01`，并新增 `NGINX-RUNTIME-PREFIX-01` 候选，记录 stable/mainline 版本分流、上游 tag/commit/hash 与陈旧模块版本宏冲突、非 root prefix 日志目录权限，以及 AFLNet helper bitmap 与目标 gcov 覆盖必须分开归档。第 47 项新增 `BUILD-FEATURE-DEPENDENCY-01` 候选并再次验证 `RTMP-HANDSHAKE-01`、coverage 阶段隔离和目标/adapter 指标分离；第 48 项新增 `COV-TOOLCHAIN-COMPAT-01` 候选，并再次验证 `RELEASE-IDENTITY-01`、`RTMP-HANDSHAKE-01`、相对运行时目录权限、按精确 translation unit 处理覆盖工具不兼容与精确镜像清理。第 49 项新增 `AFLNET-REPLAY-FRAMING-01` 候选，区分 AFL 原始 queue 与 KL-message replayable 队列的长度前缀格式，并再次验证状态反馈和 helper bitmap 不等于目标源码覆盖。第 50 项新增 `AFLNET-STATE-ONLY-01` 候选：在未插桩目标上独立计算响应状态路径新颖度并驱动 AFLNet `-n` 队列保留，同时把 helper bitmap 与目标代码覆盖分开报告。第 52 项新增 `AFLNET-NOFORK-REAP-01`、`RESET-03`、`TRIAGE-03` 和 `RESULT-PERM-01` 候选：no-forkserver 子进程回收、逻辑 reset 边界、服务端 request-level decoder exception 与容器输出权限；并再次验证 `READY-01` 与黑盒 coverage/状态指标分离。第 51 项验证 `MONGODB-KERNEL-GUARD-01`（老内核拒绝、升级后成功）并新增候选 `AFLNET-PERSISTENT-SERVICE-01`（per-case ELF holder 与常驻 mongod 分离、cleanup hook 冷重置、回放采用相同边界），以正式轮、67 个样本回放和 36 个跑后 smoke 响应验证生命周期闭环；第 53 项再次验证 `READY-01`、`RESET-03`、`AFLNET-TARGET-ELF-01`、`AFLNET-REPLAY-FRAMING-01`、`TRIAGE-03` 和 `RESULT-PERM-01`，并新增 `CQL-TABLETS-01`、`DB-RESOURCE-PREFLIGHT-01` 候选；第 56 项新增 `NATS-CAPABILITY-01`、`AFLNET-NETCFG-01` 和 `PACK-03` 候选，并扩展字典转义、限时收尾、样本静默分类和宿主结果权限经验。以上规则适合作为框架需求和初版决策逻辑的输入，但尚不代表规则已经在自动化代码中实现或跨框架验证。框架实现时应给规则增加 `candidate`、`validated`、`disabled` 等状态，并用不同仓库和构建系统回归验证。每新增一个协议案例，更新规则映射、证据和不适用条件；协议交付单元继续只保存自身所需的源码锁、适配器、脚本和结果，经验条目仍集中维护于本库。


## 推荐顺序第 54 项：YugabyteDB YCQL Native Protocol

- **把产品版本和协议兼容版本分开断言。** 目标身份来自锁定的 linux/amd64 manifest digest 与 `yb-server --version` 的 `2026.1.3.0 build 100`；协议查询中的 CQL compatibility 字段不替代产品版本。自动框架应分别保存上游 release、镜像摘要、二进制版本输出和协议层兼容值。
- **先验证 AFLNet target 占位程序的文件格式。** 镜像里的 `/usr/bin/true` 是脚本包装器，AFLNet 在 no-forkserver 网络模式仍会拒绝非 ELF target。对待执行文件做 `file`/ELF 检查并先跑 seed dry-run；当真实目标是独立常驻服务时，使用无副作用的 ELF 解释器命令作受监督占位程序，服务 readiness 仍用 YCQL 协议握手验证。此案例再次验证 `AFLNET-TARGET-ELF-01`。
- **限时结束必须让 fuzzer 写完统计。** 30 分钟监督器对 AFLNet 整个进程组重复发送 SIGINT，记录每次信号和退出码，并以 `fuzzer_stats.start_time/last_update` 核对有效时长；不能只依据外层容器退出状态。#54 统计跨度 1,803 秒，SIGINT 3 次后 AFLNet 以 0 退出，最终队列和统计均落盘。该证据补充 `CAMPAIGN-TIMER-01`。
- **畸形输入的 socket 事件不能充当目标 crash。** 102/102 replay 样本都通过版本与 readiness 检查，41 个 receive outcomes 为 24 个有界 timeout 和 17 个 peer close；目标停服码为 0，跑后 12 个有效流程均通过。自动框架应按样本保存 reset/readiness、发送、响应帧、timeout/EOF、目标进程状态和跑后 smoke 结果，分栏计数，分别报告。此案例扩展 `REPLAY-02`。
- **每例 reset 的成本要和变异执行数一起报告。** #54 在每个 testcase 前查询并删除用户 keyspace，保证逻辑状态复位但保留单节点进程；30 分钟只完成 409 execs 且 `cycles_done=0`。框架需单独计时 reset/readiness 并把进程复用策略写入 profile；有限队列遍历应标作初始基线，不外推为充分探索。此案例补充 `RESET-03`。
- **容器 UID 映射和宿主机文件权限要在交付门槛中检查。** 输出卷内 AFL queue 由容器用户写入，宿主机不能对其递归 chmod。框架应在输出权限探针失败时，改用受控容器 root 完成队列检查和归档，并确认最终 ZIP 对宿主用户可读、内部清单完整且 SHA-256 通过；不能因为宿主端读取失败而丢弃结果。此案例扩展 `RESULT-PERM-01`。
- **digest 锁和本地镜像保留标签是两个独立字段。** 按 digest 拉取的 ZooKeeper 镜像因仅有 `<none>` 显示而被悬空镜像清理误删；重新拉取后同时保留了指向同一 image ID 的本地标签。自动清理应保留 source lock 中的不可变 digest，构建期间加可识别本地标签；验收后按精确标签删除。若做镜像 prune，先确认其他 profile 的 digest-only 基础镜像已被固定标签保护。此规则是 `CLEANUP-01` 的前置检查。
- **交付完成后精确回收目标镜像。** #54 独立 ZIP 内含原始 queue、逐样本回放、烟测和版本锁，外部 ZIP 完整性与 SHA-256 校验后删除了精确 YugabyteDB benchmark image；ZooKeeper 保留标签供下一项使用。不要用宽范围清理代替镜像 ID 对账；该案例再次验证 `CLEANUP-01`。

本案例新增并验证了协议版本探针、ELF target preflight、SIGINT 收尾、样本级回放分类、reset 开销和容器卷归档门槛。经验继续集中在本文件；`54-YugabyteDB-Cassandra-Native-2026.1.3.0.zip` 只包含 YugabyteDB 专属实现和证据。

### 55. Apache ZooKeeper 3.9.7（ZooKeeper Jute client protocol）

- **把连接阶段与已建立会话的响应分开解析。** 首个 Jute 响应是 `ConnectResponse`，后续才是带 xid/zxid/error 的 `ReplyHeader`；adapter 应按会话阶段解析并映射响应状态，不能把首字节或一个固定响应结构用于所有消息。请求端按 4-byte big-endian 长度切帧；畸形或截断尾部保留给目标处理。
- **把昂贵的 testcase reset 成本单独量化。** 本 profile 每条输入都停掉并重启 ZooKeeper JVM、清空 data/dataLog。30 分钟得到 397 execs、8 paths、100% stability、0 crash/hang，`cycles_done=0`；lifecycle 日志显示冷启动造成约 0.19 exec/s。框架先测 stop/start/readiness 与协议交换时间，再决定保持冷启动还是验证安全的进程内 reset；不得为了提高吞吐自行削弱隔离语义。首轮未完整遍历时报告为限时初始基线。此案例新增 `RESET-COST-01` candidate。
- **AFLNet `-n` 必须经过真正的多样本预检。** 仅启动并完成 seeds dry-run 不能证明 no-forkserver 生命周期可用；先检查 `send_over_network()` 的 helper 子进程回收路径，再做短轮确认多次执行、队列/统计更新和可控 SIGINT。ZooKeeper 复验了 `AFLNET-NOFORK-REAP-01`。
- **每个验证阶段用独立输出路径。** 同一日期的 smoke 文件可能来自正式轮之前的预检；脚本遇到非空路径应拒绝覆盖。框架应把 preflight、campaign、replay、post-campaign smoke 作为不同阶段目录并记录时间戳，防止误把早期 smoke 当作跑后验收。
- **对账队列格式和目标健康，而非只报 AFLNet 统计。** raw queue、KL `replayable-queue` 和新增 IPSM 队列共回放 19 个样本，19/19 readiness 成功、50 个 ZooKeeper 响应、0 classified events；跑后 3 轮 27 个成功回复。fuzzer stats 的 `unique_crashes=0` 与 smoke/replay 是不同证据，应并列记录。
- **完成包校验后按精确 image ID 清理。** ZIP 内容不包含中央经验库；校验 ZIP、侧车 SHA-256、目标版本和所有结果后才删除本项专用 benchmark 和上游镜像。不要执行宽范围 prune 删除其他 profile 的共享构建器。

本案例再次验证了锁定上游目标、阶段化 smoke、no-forkserver 预检、回放后协议健康检查和精确镜像回收；本条经验仅写入中央经验库，不复制进 ZooKeeper ZIP。

### 57. FRRouting 10.7.1（BGP-4）

- **握手检查不能改变服务端 peer 状态。** 对端 TCP connect 本身会让 FRR 建立动态 BGP peer，会改变真正 fuzz session 的邻居状态并污染下一样本。listener readiness 使用被动 `/proc/net/tcp*` LISTEN 检查；协议 smoke 则每轮先重启 bgpd，再完整执行 server OPEN、client OPEN/KEEPALIVE/UPDATE。框架应把无副作用 readiness 与协议功能 smoke 分开；无法避免状态改变时，探针后必须执行 profile reset。新增候选 `READY-SIDE-EFFECT-01`。
- **记录服务端先发数据的协议会话序言。** BGP 建立 TCP 连接后由 server 先发送 OPEN；smoke harness 先读并验证 server OPEN，再发送 client OPEN 和 KEEPALIVE。按 request seed 是否从首个客户端字节开始建模之前，应识别协议是否存在 greeting、banner 或 server-initiated state，并把会话序言与模糊输入分离。新增候选 `SESSION-PRELUDE-01`。
- **把每例服务重启成本计入 campaign 吞吐。** 每个样本重启独立 bgpd、清空 VTY 状态并重新建立 peer；30 分钟得到 2,010 execs（1.07 exec/s）、6 paths，稳定性 100%，无 crash/hang。自动框架应在正式轮前量化 reset/readiness/handshake 的时间和语义，保留需要的隔离边界；低队列结果应标为限时初始基线，不把周期数或 helper bitmap 写成源码覆盖。此案例补充 `RESET-COST-01` 与 `COV-01`。
- **按底层 libc 对 AFLNet 适配器做构建和链接验证。** 官方目标 Alpine/musl 环境不能直接使用原版 AFLNet parser/build；适配包含 basename/Graphviz portability patch，并在 build 与 target runtime 两端执行 `ldd` 未解析库检查。框架应在 profile build 阶段识别 glibc/musl、对补丁做 `--fuzz=0 --dry-run`，并在最终 runtime image 复验依赖。新增候选 `BUILD-LIBC-01`。
- **在 `pipefail` 下避免会提前关闭上游的管道。** `head -1` 提前结束管道导致 `set -o pipefail` 的 smoke 以 SIGPIPE/141 失败；此处用 `sed -n '1p'` 保持读完上游。自动生成的 version probe 应选择完整消费输出或对预期 SIGPIPE 作显式处理。新增候选 `SHELL-PIPEFAIL-01`。
- **把 fuzz 阶段、队列容器格式和跑后服务状态分别验收。** 20 秒 preflight 使用独立结果目录；正式轮 1,798 秒、deadline wrapper 两次 SIGINT 后 AFLNet 返回 0；14 个 raw/KL 样本全部 ready 并解析 30 个响应，8 个畸形输入产生 peer-close 事件但不是 crash。跑后三次 smoke 成功且 listener closed。结果包只选择 formal 与 post-smoke 根目录，并验证 source checksums、ZIP 清单和侧车 SHA-256；经验仅保存在此中央文件。此案例再次验证 `CAMPAIGN-TIMER-01`、`TRIAGE-03`、`PACK-03` 和 `CLEANUP-01`。

本案例新增 `READY-SIDE-EFFECT-01`、`SESSION-PRELUDE-01`、`BUILD-LIBC-01`、`SHELL-PIPEFAIL-01` 候选，并以 BGP 运行证据补充 `RESET-COST-01`。这些经验用于后续自动框架的 profile 决策、适配构建、阶段验收和分类器设计；当前仍是候选规则，尚未声称已自动实现或跨产品验证。协议 ZIP 只含 FRR 专属实现和证据，没有复制本经验库。

### 56. NATS Server 2.15.3（NATS Core client protocol v1）

- **显式测试协议能力协商。** NATS 2.15.3 的 HPUB/HMSG 需要 CONNECT 中声明 `headers: true`；服务端支持头部不代表客户端已协商。初始 smoke 触发 `message headers not supported`，加入能力声明后 3 个流程、30 个服务端事件全部通过。框架应从目标协议握手提取 feature/capability 字段，并确保种子和烟测都启用 fuzz 范围依赖的能力，新增候选 `NATS-CAPABILITY-01`。
- **按 AFL 字典语法写控制字节并执行实际加载预检。** 双重转义的 `\r\n` 与 `\"` 不能当成通用 C 转义使用；AFL 字典应使用其支持的 `\xNN` 表达控制字节。AFL 启动时必须确认 token 数量与解析结果，字典解析失败属于 profile 输入错误，不应进入正式 fuzz。该案例扩展 `DICT-01`。
- **修复或阻断未终止的网络 endpoint 字符串。** 该 AFLNet 快照的 `parse_net_config()` 用 `strncpy()` 复制 `-N` endpoint 后未补 NUL，却继续调用字符串长度/分词函数，导致相同参数解析结果不确定。边界补丁后，Docker build 重复解析同一 endpoint 64 次，随后 20 秒多样本预检及正式轮通过，形成候选 `AFLNET-NETCFG-01`。框架应做字符串边界检查和重复的真实参数解析，而非只依赖一次成功启动。
- **formal 时长、退出状态与统计需三方对账。** NATS 30 分钟轮跨度 1,800 秒；deadline JSON 记录一次 SIGINT、AFLNet 返回码 0，`fuzzer_stats` 落盘为 2,123 execs、9 cycles、8 paths、100% stability、0 crash/hang。即便结果一致，仍分别保留外层容器状态、监督器状态和 fuzzer 统计，复验 `CAMPAIGN-TIMER-01` 与 `AFLNET-NOFORK-REAP-01`。
- **把静默观察窗作为传输结果单独报告。** 8/8 raw queue 样本经独立 NATS 进程回放，0 replay errors、每个进程退出码 0，共解析 41 个事件；每个记录在最后一个响应后的 0.15 秒无数据窗口结束，脚本状态为 `quiet-timeout`。该状态表示有界静默，不是服务端 hang。跑后 3 次 Core NATS smoke 收到 30 个事件，listener 关闭。框架应把响应静默、peer close、解析错误、目标退出和 watchdog hang 分成独立分类。
- **用显式验收清单选择 ZIP 文件。** 旧 no-forkserver 预检目录残留容器 UID 拥有且宿主不可读的临时结果；递归打包被该无关文件阻断。正式轮、replay、post-smoke 和构建输入各自按明确清单纳入，ZIP/SHA-256 验证通过。框架应使用阶段与状态驱动的 artifact manifest，不要递归收集全部历史 `results/`；形成候选 `PACK-03`，并再次验证 `RESULT-PERM-01`。
- **校验后精确清理镜像。** 独立 ZIP 为 85 个文件、11,709,566 字节，SHA-256 `bc71d111b02a1c30bfbf7a08f4793754b2b5a1acfcdf33a7f20efdeccc829de1`；交付校验后按精确标签删除 NATS benchmark image `sha256:5716a4b6b54f2b5168b725a2cfcf03e72deaf3afb2ca56b280106ab7f82a6693`、官方 NATS target `sha256:ebabea7c61861e18b8820961301b49fcd7f3df6d9c5db6cc8d0482bef2ef4847` 和 Debian runtime base `sha256:43f84a0b210f98845ef003912981774c95efe439eaa4b1cb62cf803fd46fc82a`；保留仍供 FRR/DICOM 使用的共享构建器，复验 `CLEANUP-01`。

## 推荐顺序第 58 项：dcm4che DICOM UL/TCP

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 58 | DICOM Upper Layer / dcm4che `storescp` | 5.35.2 | `58-dcm4che-DICOM-5.35.2.zip` |

- **按目标入口选择可运行发行物。** 上游 `dcm4che-core` Maven 索引出现 5.36.0，但官方完整工具包和 `storescp` 模块仍是 5.35.2。目标是 `storescp` SCP，不是单独 Maven 核心 JAR；锁定最新可验证的完整工具发行物，并在目标内用 `storescp -V` 断言。框架应把“最高模块版本”和“包含指定入口的完整目标发行物”分开解析，缺少同版本可执行包时标明版本差异并转人工复核，新增候选 `ARTIFACT-ROLE-01`。
- **把 AFLNet 请求切分与响应状态解析分开审查。** 上游 `-P DICOM` 已按 6 字节 UL PDU 头和大端长度切分请求，但 stock response extractor 只检查接收 buffer 的首字节。本 profile 单独解析完整响应 PDU，并从 command PDV 提取 DIMSE Command Field；parser 单测涵盖多 PDU 与截断长度。自动框架不能因请求 parser 已支持某协议，就默认响应状态提取也正确；应分别检查两条路径，新增候选 `AFLNET-DIRECTIONAL-PARSER-01`。
- **把进程冷启动开销纳入执行预算。** 每条 testcase 重启 storescp JVM 并清空接收目录。正式 1,800 秒轮完成 1,014 executions（约 0.56 exec/s）、5 paths、100% stability、0 crash/hang；服务隔离边界得以保留。框架应先测量 stop/start/readiness 和一次协议会话的耗时，再评估吞吐，不为提高 exec 数擅自改为常驻服务；本案例补充 `RESET-COST-01`。
- **分别对账 deadline supervisor、fuzzer 子进程和最终统计。** supervisor 记录 deadline 到达、一次 SIGINT、子进程返回码 0；外层 deadline wrapper 以 124 表示到时，`run.sh` 按预期收敛为成功状态。AFLNet 在中断日志中写有 `error waitpid`，但最终 `fuzzer_stats` 完整落盘。框架要保存并解释这三个状态来源，不能只根据 Compose 退出码判断 campaign；本案例再次验证 `CAMPAIGN-TIMER-01` 与 `AFLNET-NOFORK-REAP-01`，并保留中断日志供审计。
- **用阶段清单排除过期尝试。** 20 秒 preflight、正式轮、queue replay、post-smoke 使用不同目录；另一次被打断的尝试保留在 `results/aborted/`，未进入交付包。ZIP 明确打包本轮 preflight/formal/replay/post-smoke 和构建证据，98 个文件通过 ZIP 与 source checksums 验证，SHA-256 为 `0f29ad6f160967a217e812bb5479e8276edf60cb544f0567a7ba48279bc5cb63`；继续验证 `PACK-03`。
- **回收镜像前检查本地 tag 与 digest 别名。** dcm4che 目标基础镜像同时被 benchmark tag 和固定 Eclipse Temurin digest 引用，直接按 image ID 删除时 Docker 报多仓库引用冲突。框架应先检查 `.RepoTags`/`.RepoDigests` 和容器引用，再删除本轮确认的精确别名并复查；不要直接宽泛 prune 或 force。完成交付后删除 benchmark image 与两个目标 base 引用，共释放约 878 MB，保留共享 Rocky builder，补充 `IMAGE-CLEANUP-ALIASES-01`。

本案例将 `ARTIFACT-ROLE-01`、`AFLNET-DIRECTIONAL-PARSER-01`、`IMAGE-CLEANUP-ALIASES-01` 保持为 candidate；并用目标重启耗时、deadline 状态和多阶段结果清单再次验证 `RESET-COST-01`、`CAMPAIGN-TIMER-01`、`AFLNET-NOFORK-REAP-01`、`PACK-03` 与 `CLEANUP-01`。这些是后续自动框架的检测条件和验收经验，不表示自动化能力已经实现。协议 ZIP 只含 dcm4che 专属材料；本经验条目只保存在本中央经验库。


## 推荐顺序第 59 项：pynetdicom DICOM Upper Layer/TCP（3.0.4）

- **把应用 CLI 和运行时可执行路径作为 profile 输入验证。** `storescp -ll warning` 不被 pynetdicom 3.0.4 接受，帮助输出列出的是 `warn`；Python slim image 的解释器位于 `/usr/local/bin/python3`，常见 `/usr/bin/python3` 路径不存在。首轮短预检因此分别在服务 readiness 和 AFLNet seed dry-run 阶段停止。框架应在最终 runtime image 查询真实入口 `--help`、检查 `test -x` 和 ELF 格式、用完整命令启动并执行协议 readiness；错误的短跑必须单独隔离，不能沿用其输出目录或计作预检通过。此案例新增候选 `RUNTIME-CLI-01`，并补充 `AFLNET-TARGET-ELF-01` 的路径存在门槛。
- **在 builder 阶段对 AFLNet `-N` endpoint parser 做确定性边界检查。** ProFuzzBench snapshot 的 `parse_net_config()` 使用 `strncpy()` 复制参数却不写终止 NUL，后续 tokenizer 对未初始化栈内容求长度，使合法 `tcp://127.0.0.1/11112` 偶发被拒。加入精确无 fuzz 补丁，以同一个 endpoint 连续解析 64 次，并要求到达预期 usage 阶段；随后 20 秒多样本预检和正式轮通过。该案例再次验证候选 `AFLNET-NETCFG-01`。
- **request framing 与 response-state parser 分开验证。** DICOM UL 请求切分使用六字节头和大端长度；响应解析还需跨 PDU 提取 DIMSE Command Field。多 PDU、C-ECHO、association reject、截断长度单测通过；有效 C-ECHO 和 C-STORE 队列样本各有一个 P-DATA-TF 回复。该案例复验 `AFLNET-DIRECTIONAL-PARSER-01`。
- **保留每 testcase 的目标冷启动隔离，并报告实际吞吐。** 正式 1,800 秒 deadline 对应 `fuzzer_stats` 1,796 秒（10:03:02–10:32:58 UTC）；1,228 executions、5 paths、2 cycles、100% stability、0 crash/hang。目标未插桩，helper bitmap 0% 不是源码覆盖率。短样本量来自每条输入重启 Python `storescp` 的隔离成本；不得为提高执行数私自改成常驻进程。本案例扩展 `RESET-COST-01` 和 `COV-01`。
- **分别记录 deadline、AFLNet 退出和最后统计。** supervisor 一次 SIGINT、子进程返回码 0；外层 124 是 wrapper 到时信号，`run.sh` 在 fuzzer stats 落盘后将该预期状态归一化。中断日志另含 `error waitpid`，不能隐藏，但最终 queue、`fuzzer_stats` 与 stats 时间跨度完整。框架按 supervisor JSON、退出状态和最终统计三方验收，扩展 `CAMPAIGN-TIMER-01` 与 `AFLNET-NOFORK-REAP-01`。
- **队列回放按原始 DICOM 流逐个新进程执行，并分开看空响应与服务健康。** 5/5 样本通过 readiness、0 start/connection errors；有效 C-ECHO/C-STORE 各返回 1 个 10-byte P-DATA-TF，畸形/截断两例无响应但服务仍存活，没有响应后超时。跑后三轮 association、C-ECHO、C-STORE、release 全通过并确认 TCP/11112 已关闭。框架需要同时归档每样本 response、quiet/peer-close、target-alive 和记载，而不是只看 `unique_crashes=0`；该证据扩展 `REPLAY-02`、`TRIAGE-03` 和 `READY-01`。
- **在交付校验后按 image ID 清除本轮生成的所有镜像别名。** ZIP 首次通过后删除 pynetdicom benchmark ID、Python runtime-base tag 与 RepoDigest alias，以及本轮两份覆盖的旧 image ID；复查无容器、专用别名消失、共享 Rocky builder 仍在。最终归档加入 cleanup manifest 并重新校验 ZIP/SHA-256。该案例再次验证 `IMAGE-CLEANUP-ALIASES-01`、`CLEANUP-01` 与 `PACK-03`。

本案例新增候选 `RUNTIME-CLI-01`，并以正式运行与多阶段证据扩展 `AFLNET-NETCFG-01`、`AFLNET-TARGET-ELF-01`、`RESET-COST-01`、`CAMPAIGN-TIMER-01`、`REPLAY-02`、`TRIAGE-03`、`PACK-03` 和 `IMAGE-CLEANUP-ALIASES-01`。这些经验用于自动框架的 profile 探测与验收门槛；尚不表示已在框架代码中实现。协议 ZIP 仅含 pynetdicom 自身源码锁、适配器和证据，经验条目只保存在本中央经验库。


## 推荐顺序第 60 项：Knot DNS 3.6.2（authoritative DNS/TCP）

- **按实际传输层选择 AFLNet parser。** AFLNet 内置 `DNS` profile 按 UDP DNS message 解析，不包含 DNS/TCP 的 2-byte big-endian length prefix。该 target 使用独立 `DNS_TCP` adapter：request segment 按帧长度切分，response state 从 QR、opcode、AA、TC、RCODE 生成；测试覆盖多帧与截断。框架应把产品协议能力、TCP stream framing 和 AFLNet 内置 parser ID 分开建模，新增候选 `AFLNET-DNS-TCP-01`。若运行环境支持多传输，必须记录“daemon 实际监听”与“driver 实际发送/计分”的区别。
- **从精确版本 sample/schema 验证服务配置，再启动正式 campaign。** Knot DNS 3.6.2 拒绝 `server.udp: off`，并要求 `storage` 位于 `database` 而非 `server`；前者表现为启动失败和连接拒绝。最终 profile 去掉无效键、按随源码样例移动存储配置，并以 framed authoritative query readiness 验证。自动框架应优先读取版本化官方 schema/sample 或执行原生 config-check，再要求一次实际协议查询通过；不能只凭 YAML 可解析或端口探测进入长跑。新增候选 `TARGET-CONFIG-SCHEMA-01`。
- **在长跑之前做终态协议 readiness。** 第一次错误配置的进程无法启动，单纯 TCP connect 会给出无上下文的拒绝；修正后的 probe 检查 DNS/TCP length prefix、transaction ID、QR、AA、question/answer counts 和预期 RCODE。框架的启动门槛应验证真实请求/响应以及配置日志，并把失败预检目录与成功 preflight 隔离，失败结果不计作 campaign 数据；扩展 `READY-01` 与 `PACK-03`。
- **检测 AFLNet 的工具链 wrapper 对普通编译器的遮蔽。** AFLNet 在 `/opt/aflnet` 安装 `as` wrapper，镜像把此目录放到 `PATH`。随后用系统 `/usr/bin/cc` 编译独立 parser test 时，GCC 会选中 AFLNet 的 `as`，触发 `Endless loop when calling 'as'`。使用 `/usr/bin/cc -B/usr/bin/` 明确指定系统工具链后测试通过。自动构建应隔离目标编译器、AFLNet wrapper 与 host helper 编译步骤，并对构建后新增 helper binary 做实际 compile/run 验收；新增候选 `TOOLCHAIN-WRAPPER-SHADOW-01`。
- **把每样本停启成本作为 profile 性能字段。** 正式 1,800 秒 deadline 对应 fuzzer stats 1,797 秒、1,417 executions、8 paths、5 cycles、100% stability、0 crash/hang；每条 testcase 停止 Knot、清空 runtime storage、重启并等待真实 DNS/TCP readiness，因此吞吐约 0.8 exec/s。框架先测量 reset/start/readiness，再报告含 reset 的实际吞吐；不得为了追求 exec 数而无提示去掉隔离重启。此案例再次验证 `RESET-COST-01`。
- **回放要同时确认 framing、响应和服务健康。** 8 个 raw queue、8 个 KL-framed replayable queue 与 2 个 KL-framed 新状态样本均通过独立 reset/readiness，18/18 收到有效响应且目标仍存活；15 个 NOERROR、3 个 NXDOMAIN、0 replay event。跑后三轮 9 条正/负 DNS/TCP 查询通过，停服后 TCP/5300 被拒绝。AFLNet helper bitmap 0% 仅表示该 helper/adapter，不是 Knot 源码覆盖；框架需把每样本响应解析、目标存活和覆盖来源分开归档。
- **两次 SIGINT 仍须按最终 child 状态判断 deadline 收敛。** supervisor 到时后第一次 SIGINT 1 秒内未结束，于是第二次 SIGINT 后 AFLNet 返回 0；deadline JSON 保留 `sigint_attempts=2`，stats 跨度和终态齐全。自动框架应保存 signal attempt count，并依据最终 return code、stats 时间跨度和状态文件联合判定成功，不能只要求“一次信号”或用外层 124 直接标为失败。此案例扩展 `CAMPAIGN-TIMER-01`。
- **只清理可归属的目标镜像，保留后续共用基础层。** 首轮 ZIP 与 SHA-256 校验后按 image ID 删除 Knot formal/final 与旧构建镜像，确认没有容器残留；为第 61 项保留固定 Ubuntu runtime base 和共享 Rocky builder，未做全局 image/build-cache prune。重新打包后才更新中央索引和经验。本案例再次验证 `IMAGE-CLEANUP-ALIASES-01`、`CLEANUP-01` 与 `PACK-03`。

本案例新增候选 `AFLNET-DNS-TCP-01`、`TARGET-CONFIG-SCHEMA-01` 和 `TOOLCHAIN-WRAPPER-SHADOW-01`，并用实际结果扩展 `READY-01`、`RESET-COST-01`、`CAMPAIGN-TIMER-01`、`PACK-03` 与精确镜像清理经验。以上是为后续自动基准化框架提供的触发条件与验收思路，尚不表示框架代码已经实现；Knot 专属经验只汇总在中央经验库，未放入 `60-Knot-DNS-3.6.2.zip`。


## 推荐顺序第 61 项：PowerDNS Recursor 5.4.9（DNS/TCP local auth-zone）

- **按真实传输层选择 framing 与响应 parser。** DNS UDP message 和 DNS/TCP stream 不是可互换的输入格式；本 profile 发送 TCP 上的 2-byte big-endian length-prefixed DNS messages，使用 `DNS_TCP` request adapter 与响应状态解析。框架在预检前应根据 driver transport 选择 parser、frame length 和端点 scheme，并用多消息、截断帧测试验证；与 Knot 案例共同扩展 `AFLNET-DNS-TCP-01`。记录 listener 可提供的传输和 fuzz driver 实际覆盖的传输，不能以“DNS”标签推断两者一致。
- **用隔离的本地 auth-zone 消除外部解析依赖，并按目标语义定义 readiness。** 目标从只读 `fuzz.test` 区域应答，避免外部网络、缓存、根提示与上游递归影响测试。PowerDNS 官方说明 auth-zone 响应不设置 AA；ready probe 因而检查 ID、QR、RCODE 和答案，而不把 `AA=1` 错当通用 authoritative-DNS 条件。自动框架应从产品角色生成 profile-specific readiness 字段，而不是复用协议的固定 flag 模板；新增候选 `DNS-AUTHZONE-READINESS-01`，并扩展 `READY-01`。
- **版本身份要同时锁定支持线、上游仓库 package 和容器内运行版本。** 截至 2026-11-12，官方把 5.4 列为 Recursor 当前支持线，5.4.9 是该线最新 stable patch，5.5 页面仍属 prerelease；最终安装 package 为 `5.4.9-1pdns.ubuntu24.04`，由官方签名 `noble-rec-54` repository 安装。框架应将 stable/support channel、source/repository、package revision 和 runtime version 分字段保存，并要求包管理器与可执行文件两处断言一致；仅根据镜像 tag 或 `pdns_recursor --version` 不能确认完整 package identity。候选 `TARGET-VERSION-PROVENANCE-01`。
- **把每 testcase 服务冷启动和 readiness 延迟纳入结果。** 每条输入都停止、重启 Recursor 并等真实协议查询；正式 1,798 秒轮得到 2,357 execs（约 1.31 exec/s）、8 paths、7 cycles、100% stability、0 crash/hang。自动框架应分别量取 stop、start、ready 和一次输入耗时，报告 reset-inclusive throughput；若要比较 cold-start 与 persistent profile，必须作为不同配置执行，不能为抬高 exec 数而静默改掉隔离语义。此案例再次验证 `RESET-COST-01`。
- **联合判定 deadline supervisor、fuzzer 返回码和最终 stats。** 正式轮的 supervisor 在 deadline 后一次 SIGINT，记录 child return code 0；stats 跨度 1,798 秒且最终目录、queue 和统计完整。结合 Knot DNS 两次 SIGINT 仍成功的结果，框架应保存 signal attempt count 并容忍 profile/fuzzer 的不同收敛次数；成功门槛同时检查 deadline flag、child 状态、`start_time/last_update` 和 stats 落盘，不应只依据 Compose 状态或外层 timeout code。扩展 `CAMPAIGN-TIMER-01` 与 `AFLNET-NOFORK-REAP-01`。
- **按样本类别回放并把协议输出与服务健康分开记账。** 8 个 raw queue、8 个 KL-framed replayable queue 和 2 个 KL-framed 新状态样本共 18/18 通过 reset/readiness、每条均解析到一个 DNS 响应，15 个 NOERROR、3 个 NXDOMAIN、0 replay event，stop hook 返回 0。跑后三轮 A/AAAA/MX/预期 NXDOMAIN 共 12 条查询通过，随后确认 listener closed。框架至少保存每例 reset/readiness、发送帧、响应字段、transport event 与 target-alive；不能把 `unique_crashes=0`、有效响应或端口关闭中的任一单项当作完整验收。此案例扩展 `REPLAY-02`、`TRIAGE-03` 和 `READY-01`。
- **明确覆盖指标的采集对象。** PowerDNS target 没有 AFL compiler instrumentation；`bitmap_cvg=0.00%` 是 AFLNet helper bitmap，不是 Recursor statement/branch coverage。profile manifest 应声明 instrumented binaries、feedback source 和 coverage stage；无目标源码插桩时禁止汇报 helper bitmap 为“目标覆盖率”。扩展 `COV-01`。
- **清理 image ID 前先枚举所有 repository/tag/digest 引用。** PowerDNS benchmark image 在 ZIP 初检后按精确 tag 删除。Ubuntu runtime base image ID 同时有 Knot、PowerDNS 专用 alias 和 `ubuntu:<none>` 引用；第一次按 ID 删除被 Docker 拒绝，先移除已知精确 tags 再删除剩余 ID 成功。自动清理应先检查 `.RepoTags`/`.RepoDigests` 与容器引用，按确认的别名解引用后再删 image ID，并在清理后重列容器、镜像；保留共享 Rocky builder，不作全局 image/build-cache prune。该案例再次验证 `IMAGE-CLEANUP-ALIASES-01`、`CLEANUP-01` 与 `PACK-03`。

本案例新增候选 `DNS-AUTHZONE-READINESS-01`、`TARGET-VERSION-PROVENANCE-01`，并以 DNS/TCP 与服务冷启动实测扩展 `AFLNET-DNS-TCP-01`、`READY-01`、`RESET-COST-01`、`CAMPAIGN-TIMER-01`、`REPLAY-02`、`TRIAGE-03`、`COV-01`、`IMAGE-CLEANUP-ALIASES-01`、`CLEANUP-01` 和 `PACK-03`。这些内容是给后续自动基准化框架使用的触发条件与验收建议，不表示框架代码已实现；PowerDNS 专属经验仅保存在中央经验库，未复制进 `61-PowerDNS-Recursor-DNS-5.4.9.zip`。


## 推荐顺序第 64 项：OpenSSL DTLS 1.2/UDP（4.1.0）

- **正式运行前探测 CLI 对协议 profile 的实际支持。** OpenSSL 的 `s_server -rev` 不能提供所需 DTLS 回显行为，因此 profile 改用链接 AFL 插桩版 `libssl`/`libcrypto` 的单客户端 UDP echo harness。自动框架应执行目标版本的 CLI capability probe；若缺少该组合功能，显式选择经协议 smoke 验证的专用 harness，并把 target binary 与插桩库纳入版本/覆盖范围清单，不能把 CLI 不支持伪装成 OpenSSL 不支持 DTLS。
- **Datagram BIO 需同时建立内核 UDP peer 和 OpenSSL BIO peer。** 只调用 `BIO_ctrl_set_connected` 不足以让该 harness 在 DTLS 握手后可靠回包；将 bound UDP socket 先 `connect()` 到首个 ClientHello peer，再设置 datagram BIO 的 connected peer 后，3/3 握手与反向 echo 通过。框架应把“握手成功”和“应用层请求/响应”分开设门槛；客户端 stdin EOF 后需要用 `s_client -ign_eof` 等待回显，并在收到响应后有界退出。
- **回放必须把结构无效输入与目标行为分开。** 636 个 queue/replayable/IPSM 样本中，218 个无法按 DTLS 1.2 record length/version framing 解析，应在送入目标前分类；余下 418 个有效 framing 样本全部到达 readiness。框架应保存 parse status、是否发送、ready、响应和服务健康字段，不把送入前拒绝的畸形 record 计为目标 crash，也不把它从总样本对账中静默删掉。此案例扩展 `FRAME-01`、`REPLAY-02` 与 `TRIAGE-03`。
- **把 one-client server 的干净退出与崩溃/挂起分开。** 134 个有效 framing 样本令 echo harness 在不完整或畸形 DTLS handshake 后以 return code 0 结束；其余 284 个目标在样本后保持运行，所有有效样本均先通过 readiness。自动 triage 应分别记录启动 readiness、样本后存活状态、退出码、信号和响应；本目标按设计 clean exit 0 不等于 crash，nonzero/signal/hang 才进入异常候选。此案例扩展 `TRIAGE-03` 和 `RESET-COST-01`。
- **用 supervisor deadline 和最后 stats 时间戳联合验证时长。** deadline JSON 记录 1,800 秒到时、一次 SIGINT、AFLNet 返回 0；`fuzzer_stats` 的 `last_update-start_time` 为 1,801 秒，因为最后刷新发生在 deadline signal 之后约 1 秒。正式轮 18,804 execs、314 paths、27 cycles、95.27% stability、0 crash/hang。框架应以 supervisor 记录为限时权威，容忍最后 stats 刷新的小幅边界偏差并保留两种时间证据，不能因单秒写盘延迟误判失败；扩展 `CAMPAIGN-TIMER-01`。
- **标明 AFL bitmap 的具体插桩范围并报告变异路径。** 本 profile 的 25.46% bitmap 来自定制 harness 及 AFL 插桩版 OpenSSL libraries，不能直接称为 OpenSSL 源码覆盖率；104 variable paths 和 95.27% stability 需如实保留，不能隐藏为 100%。框架应在 profile 中记录 instrumented binary/library 清单、反馈种类和随机性来源，并区分 AFL bitmap、协议状态和源码覆盖；扩展 `COV-01`、`STABILITY-01`。
- **交付初验后按精确标签清理专用镜像。** ZIP 先通过 CRC/SHA-256 校验后，删除 `openssl-dtls-aflnet-bench:4.1.0`（image ID `sha256:c17a…d50071`，310,553,401 bytes）；复查该 tag 和引用它的容器均为空，没有执行全局 prune。清理清单纳入最终 ZIP 并重新校验。该案例扩展 `IMAGE-CLEANUP-ALIASES-01`、`CLEANUP-01` 与 `PACK-03`。

本案例新增 candidate `DTLS-HARNESS-CAPABILITY-01`、`DGRAM-BIO-PEER-01` 和 `TARGET-EXIT-SEMANTICS-01`，并以实际证据扩展 `FRAME-01`、`REPLAY-02`、`TRIAGE-03`、`RESET-COST-01`、`CAMPAIGN-TIMER-01`、`COV-01`、`STABILITY-01`、`IMAGE-CLEANUP-ALIASES-01`、`CLEANUP-01` 与 `PACK-03`。这些条目是给后续自动基准化框架实现使用的规则线索，不表示框架代码已具备这些能力。OpenSSL 的源码锁、harness、解析器和运行证据仅在 `64-OpenSSL-DTLS-4.1.0.zip`；本案例经验只在本中央库。


## 推荐顺序第 65 项：wolfSSL DTLS 1.2/UDP（5.9.4）

- **严格 framing 分类应覆盖 raw 与 AFLNet 转换队列，并保持输入总数可对账。** 本案例 176 项由 85 个 raw 与 91 个 KL-framed queue 项组成；DTLS 1.2 record parser 在发送前分类 160 项畸形输入（错误版本 121、截断头 18、record 长度越界 18、KL 帧长错误 3），16 个可解析输入均通过 readiness、各收到一个响应 datagram，目标均保持存活。自动框架应将“队列总数、预解析拒绝、已发送、响应、目标状态”分别保存；不能把 parser 拒绝记为服务端崩溃，也不能静默丢弃。此案例扩展 `FRAME-01`、`REPLAY-02` 与 `TRIAGE-03`。
- **协议可用性门槛要验证应用层回显，且跑前跑后用相同探针。** 3 条 DTLS 1.2 ClientHello 种子在 AFLNet dry-run 通过，跑前后各 3/3 完整握手与 echo 成功；formal campaign 后以及队列回放后都确认 UDP listener/server 已关闭。自动 profile 应固定相同的 handshake+application-data smoke 并记录阶段时间，单纯 UDP socket 可绑定或 ClientHello 发出不能替代功能验收。扩展 `READY-01`、`PACK-03`。
- **统计报告需把 feedback、稳定性与源码覆盖口径分开。** 1,800 秒正式轮得到 17,238 execs、85 paths、26 cycles、100% stability、3.43% AFL bitmap、0 crash/hang。feedback 来自插桩的 wolfSSL、官方 `examples/server` 与 libwolfssl；bitmap 不是源码行覆盖。自动报告应从构建变体清单追溯实际插桩对象，不以 bitmap 百分比替代 line/branch coverage，并保留稳定度与异常计数。扩展 `COV-01`、`STABILITY-01`。
- **镜像清理要以包初验为前置并核对精确对象。** 独立 ZIP 与侧车 SHA-256、CRC、关键 campaign/replay/smoke/listener 证据完成验证后，按精确 tag 删除 `wolfssl-dtls-aflnet-bench:5.9.4` 并确认不存在；没有运行宽范围 prune。自动框架应把 package validation 成功设为 cleanup gate，并将删除对象、image ID、后验状态随结果归档。扩展 `CLEANUP-01` 与 `PACK-03`。

本案例新增 candidate `DTLS-STRICT-FRAMING-REPLAY-01`，并用 raw/KL 双格式队列与官方 DTLS echo 行为补充 `FRAME-01`、`REPLAY-02`、`TRIAGE-03`、`READY-01`、`COV-01`、`STABILITY-01` 与精确镜像清理门槛。以上经验用于指导后续自动基准化框架；尚不表示框架代码已实现。wolfSSL 源码锁、profile、运行结果只在 `65-wolfSSL-DTLS-5.9.4.zip`，经验仅在本中央库。


## 推荐顺序第 66 项：Apache HTTP/2（2.4.71）

- **服务端支持多种协议入口时，日志告警要按入口分支解释。** Apache 的 `AH10034` 说明 prefork 的协商/Upgrade 路径受限；本 profile 设置 `H2Direct on`，由 h2c preface 直连入口处理。跑前和跑后各 3 次严格 HTTP/2 客户端 smoke 均获得 200 和标记正文，因此这条 direct h2c 路径确实工作。框架应按 profile 路径执行真实握手和响应断言，不能把一个 MPM 路径警告泛化为所有 HTTP/2 入口关闭；TLS、HTTP/1.1 Upgrade 在本轮均未测试。新增 candidate `PROTO-PATH-01`。
- **单线程目标隔离也必须保持协议范围诚实。** 为避免 AFLNet 2.56b 的进程内 feedback state 被目标多线程并发修改，本 profile 使用单进程 `prefork`。Apache 官方文档说明 prefork 每条 HTTP/2 连接一次只处理一个请求；种子包含一个和两个请求 stream，但结果不能解释成并发 stream 吞吐。框架应检查 target MPM/线程模型与 feedback runtime 的适配性，若选择串行 target，必须报告被限制的并发语义。新增 candidate `AFL-THREAD-SCOPE-01`。
- **AFLNet hang 标签要经原样重放和协议层解析后再定性。** 正式轮 `unique_hangs=3`；3 个输入都缺少有效 HTTP/2 preface。每个样本得到 HTTP/1.1 400、0 个 HTTP/2 response frames，Apache 输入后仍存活，受控 SIGTERM 后以退出码 0 结束。它们是非 HTTP/2 输入收到错误响应后的 AFLNet no-response/hang 分类，不是服务进程 hang。全部 115 个 queue 输入也完成新进程回放，243 个 HTTP/2 response frames，目标均存活并干净退出。框架需记录原始响应字节、期望协议帧数、输入后进程状态和清理退出码；新增 candidate `TRIAGE-04` 并扩展 `TRIAGE-02`。
- **稳定度、反馈来源和覆盖声明需分开。** 1,801 秒正式轮为 5,924 execs、115 paths、36.74% stability、9.81% bitmap、0 crash、3 AFLNet hang classifications。稳定度偏低必须作为限制保留；系统 `libnghttp2` 未插桩，因此 bitmap 不能报告为 Apache 全源码覆盖。框架结果模型应保留统计来源、插桩对象、协议响应深度和稳定度，不把 bitmap 转成源码覆盖结论。
- **Compose 必须固定加载自定义镜像变量文件。** 本轮一次 listener 检查未带 `--env-file images.env`，Compose 因变量空值额外构建 `apache-http2-benchmark-fuzz:latest`。发现后确认无运行容器，按精确 tag 删除该 tag 和 `apache-http2-aflnet-bench:2.4.71`，并记录两个 image ID；未做全局 prune。框架应让 config/build/run/cleanup 共用同一 `--env-file`，并将解析后的 image 与锁定值比较；新增 candidate `COMPOSE-IMAGE-ENV-01`。

本案例新增 candidate `PROTO-PATH-01`、`AFL-THREAD-SCOPE-01`、`TRIAGE-04` 和 `COMPOSE-IMAGE-ENV-01`，并验证 direct h2c scope、队列/挂起样本分类、低稳定度披露、包校验后精确镜像清理规则。上述是框架规则线索，不表示自动化实现已具备这些能力。Apache 源码锁、HTTP/2 parser patch、profile 和运行证据只在 `66-Apache-HTTP2-2.4.71.zip`；本经验只在中央经验库。


## 推荐顺序第 67 项：Cloudflare quiche QUIC v1/UDP（0.30.0）

- **在选定 AFLNet runner 前做 forkserver ABI 探测。** `cargo-afl 0.18.2` 构建的目标报告 AFL++ 4.40c forkserver，而 AFLNet 2.56b 使用 vanilla AFL 协议；未适配时目标/runner 协议不兼容。profile 显式设 `AFL_OLD_FORKSERVER=1` 后，60 秒预跑有 371 execs、非零反馈并稳定到时。自动框架应读取 runner 与编译器身份，执行短 dry-run，确认 forkserver 握手、首个 testcase 和反馈递增，再准许正式轮；只因二进制成功构建不能判为兼容。新增 candidate `AFLNET-FORKSERVER-ABI-01`。
- **覆盖图尺寸必须同时满足插桩目标和 fuzzer 的编译期配置。** 目标报告 148,103 个插桩位置，AFLNet 默认 65,536 字节不足；本案例同步将 AFLNet `MAP_SIZE_POW2` 提升到 18 并设置 `AFL_MAP_SIZE=262144`，正式轮产生 6.03% bitmap feedback。框架应获取目标编译器/插桩器报告的 map 需求，检查 runtime map size 不小于需求，并验证没有共享内存尺寸或 forkserver 错误；不能只增大运行时环境变量。新增 candidate `AFLNET-MAP-SIZE-01`。
- **UDP testcase framing 应保留数据报原子性。** QUIC parser 将每个完整 UDP datagram 作为一个 request region，并按 QUIC long-header 长度字段识别包边界；不得把 TCP 长度前缀或跨数据报拼接规则套用到 UDP。状态提取只基于公开 header/type/version，不解密 QUIC transport frame。自动框架应让 transport profile 明示 `datagram_atomic`、单个 testcase 内多包规则和解析失败策略，并对一包、多包、截断 varint、错误长度做单元探针。新增 candidate `UDP-DATAGRAM-FRAMING-01`。
- **Smoke 应验证协议输入、目标生命期和真实响应三者。** 三次 1,200-byte QUIC v1 Initial smoke 均得到 1,200-byte QUIC v1 Initial 响应，target 保持存活到受控 SIGTERM，退出码为 0 且 UDP/4433 可重新绑定；正式轮前后均复验。自动框架应使用版本匹配的有效种子和协议字段检查，不能把“UDP socket 已绑定”或“程序未退出”单独当作 readiness。此案例扩展 `READY-01` 和 `PACK-03`。
- **把连接语义与实际 fuzz scope 一起固化到 profile。** 本轮每个 testcase 只提交一个 client Initial datagram，目标在 testcase 间重置；未完成 TLS handshake，也未测试 HTTP/3 请求/响应。普通队列 148/148 个输入均完成独立进程回放，102 个无响应、35 个收到 Initial、11 个收到其他 long-header 响应；全部目标仍存活并干净退出、释放 UDP listener，未产生 crash/hang。框架应分别记录输入协议阶段、连接状态是否跨 testcase 保留、响应深度和应用层事务范围，避免把一个 Initial round trip 标成完整 QUIC fuzz。新增 candidate `QUIC-SCOPE-01`，并扩展 `REPLAY-02`、`TRIAGE-03`。
- **正式限时以单调 deadline 记录为权威，接受统计时间戳的秒级刷新偏差。** supervisor 记录 1,800.033 秒、按时发 SIGINT、目标退出码 0；AFL stats 的整秒跨度为 1,802 秒。正式轮为 11,557 execs、148 paths、98.49% stability、6.03% bitmap、0 crash、0 hang。自动验收应同时归档 deadline JSON 和 `fuzzer_stats`，先验证 supervisor 的精确时长，再给 stats 写盘时间设置明示窄容差；不能用 `wrapper_exit_code=124` 单独判为目标失败。扩展 `CAMPAIGN-TIMER-01`。
- **镜像清理记录需覆盖同义 tag 和项目构建中间镜像。** 验收包生成后按 quiche 项目 label 核对并删除 2 个镜像 tag 和 8 个精确 image ID，逐一确认 ID/tag 不存在，保留共享 Ubuntu 基础镜像，未执行全局 prune。自动框架应将包 CRC/SHA 校验作为清理前置条件，并把删除对象、项目 label、后验状态写入证据。扩展 `CLEANUP-01` 与 `PACK-03`。

本案例新增 candidate `AFLNET-FORKSERVER-ABI-01`、`AFLNET-MAP-SIZE-01`、`UDP-DATAGRAM-FRAMING-01` 和 `QUIC-SCOPE-01`，并扩展 `READY-01`、`REPLAY-02`、`TRIAGE-03`、`CAMPAIGN-TIMER-01`、`CLEANUP-01` 与 `PACK-03`。这些条目用于指导后续自动基准化框架，不表示能力已实现或完成跨实现验证。quiche 源码锁、AFLNet parser、构建 profile、正式结果和回放证据只在 `67-Cloudflare-quiche-QUIC-0.30.0.zip`；本经验只在中央经验库。

### 推荐顺序第 68 项：Google QUICHE main（QUIC v1/UDP）

- **有效 QUIC Initial 必须通过密码学校验并被真实目标接收。** 只检查 long-header、版本和长度会放过 AEAD/header protection 不匹配的种子；该候选虽“看起来像 Initial”，目标却静默丢弃。重建完整 TLS 1.3 ClientHello 和 QUIC transport parameters，独立验证 Initial 密钥、AEAD 与 header protection，再要求目标返回可解析的 QUIC Initial。框架应把结构检查、密码学验证和 target smoke 分成不同验收项。扩展 `SEED-VALID-01`、`READY-01`。
- **AFLNet 的目标入口要与 AFLNet forkserver 直接兼容。** 2.56b 在目标参数位置收到 shell 脚本时中止，脚本里再 `exec` 真正二进制并不能修复启动协议。应以编译插桩的目标可执行文件作为 AFLNet 命令，参数直接跟在后面；如果 profile 需要 wrapper，应先证明 AFLNet 能启动它并获得多样本反馈。新增 candidate `AFLNET-DIRECT-TARGET-01`。
- **将 UDP 数据报作为原子输入，QUIC 加密帧保持不透明。** 每个 testcase 是一个完整 datagram；状态解析器只依赖可公开读取的 QUIC header/version/type，不把密文 frame 当成可解析的明文状态。对未响应样本、不同公开响应头、目标存活和 listener 释放分别记录；不能把静默丢弃直接等同 crash 或协议成功。扩展 `UDP-DATAGRAM-FRAMING-01`、`TRIAGE-03`。
- **基准范围必须写出实际协议深度。** 此 profile 用一个有效客户端 Initial 触发服务器第一个数据包，没有完成 TLS handshake 或 HTTP/3 请求响应。正式轮 1,800.065 秒、11,675 execs、87 paths、99.40% stability、4.76% bitmap、0 crash/hang；87 个 queue 输入全部独立启动、存活至清理、释放 UDP listener，其中 63 个未收到响应。结果模型应并列保存输入阶段、响应深度、覆盖反馈和稳定度，不能把 Initial round trip 标成完整 QUIC 或 H3 测试。扩展 `QUIC-SCOPE-01`、`REPLAY-02`。
- **旧 AFLNet 与现代 LLVM runtime 的 ABI 要在短预检暴露。** Ubuntu 24.04 自带 LLVM 18 与 AFLNet 2.56b 的旧 LLVM 插桩路径不匹配；此处用 AFLNet 同版 `afl-gcc`/`afl-g++` assembler wrappers 编译目标，并在构建时将 `/opt/aflnet` 从普通 `PATH` 隔离，防止 `as` 再次解析到 AFL wrapper。框架应锁定 fuzzer/compiler/runtime 组合，检查二进制和 forkserver 握手，再用短轮确认 coverage map 递增。扩展 `AFLNET-FORKSERVER-ABI-01`、`BUILD-TOOLCHAIN-01`。
- **先校验候选交付包，再按精确 image ID 回收空间。** 本项先生成 CRC 通过且 SHA-256 已记录的候选 ZIP，再删除 368 MB 专用镜像并确认 tag/ID 消失；保留共享基础镜像，没有执行全局 prune。最终包还需验证 cleanup 证据、ZIP CRC、侧车 SHA-256，并确保中央经验库不混入单协议包。扩展 `CLEANUP-01`、`PACK-03`。

本案例新增 candidate `AFLNET-DIRECT-TARGET-01`，并扩展 `SEED-VALID-01`、`READY-01`、`UDP-DATAGRAM-FRAMING-01`、`TRIAGE-03`、`QUIC-SCOPE-01`、`REPLAY-02`、`AFLNET-FORKSERVER-ABI-01`、`BUILD-TOOLCHAIN-01`、`CLEANUP-01` 和 `PACK-03`。这些是用于指导自动基准化框架的候选规则，尚不表示框架已实现或跨产品验证。协议专属源码锁、profile 与运行证据仅在 `68-Google-QUICHE-QUIC-main-23e525e.zip`；经验集中记录在本文件。

### 推荐顺序第 69 项：LiteSpeed QUIC (LSQUIC) v4.11.1（QUIC v1/UDP）

- **BoringSSL 静态库位置应由实际 CMake 输出和 consumer 查找规则共同确认。** 本构建的 BoringSSL in-source CMake 将 `libcrypto.a` 与 `libssl.a` 输出到 source root；原检查误用 `crypto/`、`ssl/` 子目录，导致库已成功编译却被错误标成失败。LSQUIC 的 `LIBSSL_DIR` 会在给定目录执行库查找。框架应从 configure/build 日志验证实际产物，再用 consumer 的真实查找语义验链接，不根据上游目录名猜归档位置。新增 candidate `BUILD-STATIC-LIB-PATH-01`。
- **镜像要安装测试控制脚本运行时依赖，而不只安装 target 的动态库。** 本 profile 的 `run.sh` 会在容器内调用 Python 做种子校验、协议 smoke、deadline、逐样本回放和 listener 检查；runtime 阶段最初未安装 `python3`，直到构建末尾才发现。框架应从入口脚本递归收集解释器/工具需求，并在正式 fuzz 前执行构建信息、seed validation 和三轮协议 smoke。新增 candidate `RUNTIME-CONTROL-DEPS-01`。
- **Docker COPY 会保留源码文件执行位，脚本 mode 是可复现构建输入。** 镜像内直接执行 mode 0644 的 `build-info.sh` 得到 permission denied；为应直接执行的 shell 文件设置并打包 executable bit 后，入口正常运行。框架应检查 `COPY` 后的 `stat`/执行权限，或显式通过解释器启动脚本，不能等到 fuzz 前的最后构建步骤才发现。新增 candidate `BUILD-SCRIPT-MODE-01`。
- **回放样本目录与回放汇总文件要用两套明确命名。** 运行器把样本放入 `replayable-hangs/`、`replayable-crashes/`，汇总却写作 `hangs-replay-summary.json`、`crashes-replay-summary.json`；打包器曾把目录前缀机械拼进汇总名，导致零 hang/crash 也被误报为缺证据。验证器应显式映射 kind、sample directory 和 summary path，并分别校验空样本集与真实样本集。新增 candidate `REPLAY-EVIDENCE-NAME-01`。
- **以 supervisor 单调时钟作为正式限时基准，给 AFL stats 写盘时间留窄容差。** deadline wrapper 精确记录 1,800.065 秒，AFLNet `start_time`/`last_update` 跨度为 1,804 秒，额外几秒来自 SIGINT 后结束运行和刷新统计。验收应校验 supervisor 的请求时长及误差，并对 `fuzzer_stats` 使用有上限的 writeout 容差；不能因为 stats 的秒级结束时刻略晚就误判 campaign 超时。扩展 `CAMPAIGN-TIMER-01`。
- **QUIC 目标 smoke、模糊范围和逐样本回放需一起记录。** LSQUIC 4.11.1 对有效 1,200-byte Initial 返回 60-byte Initial；本轮没有完成 TLS handshake 或 HTTP/3。正式轮 1,800.065 秒、11,647 execs、95 paths、99.80% stability、2.33% bitmap、0 crash/hang；95/95 queue 输入均启动、输入后目标存活、SIGTERM 干净退出并释放 UDP listener，其中 60 个无响应。框架应把未响应、响应公开头类型、目标状态和 crash/hang 分类分开报告，不把 Initial 响应宣称为完整 QUIC/H3 会话。扩展 `QUIC-SCOPE-01`、`TRIAGE-03`、`REPLAY-02`。
- **正式包 CRC 与 SHA 通过后再精确删除目标镜像及失败构建残留。** 本项先校验候选 ZIP 的 CRC/SHA，再删除 195 MB LSQUIC 专用镜像和两个本 profile 的未标记中间镜像，并确认精确 ID 消失；Ubuntu/Rocky 共享基础镜像保留，没有全局 prune。自动化应把 candidate/final package 阶段、镜像 ID 和回收后状态写入独立证据。扩展 `CLEANUP-01`、`PACK-03`。

本案例新增 candidate `BUILD-STATIC-LIB-PATH-01`、`RUNTIME-CONTROL-DEPS-01`、`BUILD-SCRIPT-MODE-01` 和 `REPLAY-EVIDENCE-NAME-01`，并扩展 `CAMPAIGN-TIMER-01`、`QUIC-SCOPE-01`、`TRIAGE-03`、`REPLAY-02`、`CLEANUP-01` 和 `PACK-03`。这些条目用于指导自动基准化框架，尚不表示规则已实现或跨目标验证。协议专属源码、profile、正式结果和回放证据仅在 `69-LSQUIC-QUIC-4.11.1.zip`；经验集中保存在本文件。

### 推荐顺序第 70 项：MsQuic v2.6.4（QUIC v1/UDP；稳定性待复核）

- **示例服务的交互等待需要纳入 harness 适配。** 官方 `quicsample` 在服务就绪后等待 stdin/回车，而 AFLNet 将 stdin 设为 `/dev/null`，不能直接把该交互示例当作长期服务入口。只在 harness 层把等待改为可控暂停循环，保留协议库和处理路径原样；将适配补丁、哈希、目标命令与生命周期检查写入 profile。自动框架应识别服务入口对 stdin/TTY 的依赖，并用受控启动、真实 UDP smoke、SIGTERM 和端口释放验证适配有效。新增 candidate `AFLNET-STDIN-SERVICE-01`。
- **QUIC listener 检查必须覆盖 IPv4 与 IPv6 socket 表。** 三次 1,200-byte QUIC v1 Initial 均得到有效 Initial 响应，服务在输入后存活，受控退出并释放 listener。MsQuic 的 IPv6 wildcard listener 可能无法被仅针对 IPv4 的 bind probe 发现；框架应检查 `/proc/net/udp` 与 `/proc/net/udp6` 的本地端口字段，或使用经双栈验证的专用探针。新增 candidate `UDP-LISTENER-DUALSTACK-01`，并扩展 `READY-01`。
- **正式轮达到时不等于基准稳定通过。** 1,800.072 秒正式轮得到 12,234 execs、273 paths、60.86% stability、7.04% bitmap coverage、0 unique crashes/hangs；AFLNet dry-run 同时报告 instrumentation output varies across runs。应将该项标为“稳定性待复核”，保留实测版本与证据，不把计时完成或非零 coverage 当作通过。自动框架应把重复样本反馈差异作为独立稳定性门槛，稳定性不足时进入复核/重跑分支并保存变化样本；不能把正常的状态变异和不稳定插桩混为一类。新增 candidate `AFLNET-STABILITY-GATE-01`。
- **队列回放成功不能覆盖稳定性失败。** 273/273 个队列样本均启动服务、输入后存活、可受控退出并释放 listener，其中 265 个没有响应；回放证明了生命周期和 framing，不证明 AFL feedback 稳定。报告要分开输出状态覆盖稳定性、协议响应分类、目标存活和 crash/hang，验收逻辑不得用回放 PASS 覆盖 stability gate。扩展 `REPLAY-02`、`TRIAGE-03` 与 `COV-01`。
- **候选 ZIP 完整性校验后再删除目标专用镜像。** 单协议包 CRC 与侧车 SHA-256 均已校验；按专用 image ID 删除 `msquic-aflnet-bench:v2.6.4` 并保留共享基础镜像。该步骤继续遵循“先封存和校验结果、再精确回收镜像”的清理顺序，扩展 `CLEANUP-01` 与 `PACK-03`。本经验仅记录在中央经验库，不放入 MsQuic 单协议 ZIP。

本案例新增 candidate `AFLNET-STDIN-SERVICE-01`、`UDP-LISTENER-DUALSTACK-01` 与 `AFLNET-STABILITY-GATE-01`，并扩展 `READY-01`、`REPLAY-02`、`TRIAGE-03`、`COV-01`、`CLEANUP-01` 和 `PACK-03`。这些是面向自动基准化框架的触发、判定和验收经验，不表示规则已实现或已跨实现验证；MsQuic 的源码锁、profile、结果与适配补丁只在 `70-MsQuic-QUIC-v2.6.4.zip`。


### 推荐顺序第 71 项：ngtcp2 QUIC v1/UDP（v1.26.0）

- **归档源码恢复时递归展开 gitlink，不能假设 release tarball 已包含所有子模块。** nghttp3 v1.19.0 的 release archive 没有包含 `lib/sfparse` 子模块源码，导致 CMake 配置缺文件。根据上游 gitlink 锁定 `sfparse` commit `4b313cfd2e1b389ae632b36dcd50402307289af2`，单独下载并校验归档，再放回精确子模块路径；ngtcp2 的 `urlparse`、`munit` 也按 gitlink 分别锁定。自动框架应从指定 commit 枚举递归子模块，下载、哈希、展开并验证路径闭合，不能只检查主仓源码包。新增 candidate `SOURCE-GITLINK-CLOSURE-01`。
- **旧 AFLNet 构建与新系统编译器要分阶段。** Ubuntu 26.04 GCC 15 与 Graphviz 14 会触发 AFLNet 2.56b 的旧 C 编译探针和 `TRUE/FALSE` 兼容问题。先由 system GCC 构建 AFLNet 自身工具，再切换到 AFLNet 的 `afl-gcc`/`afl-g++` 插桩目标；adapter 用固定哈希，并在最终目标上验证 forkserver、首个有效输入和反馈图。框架应区分 fuzzer bootstrap compiler 与 target instrumentation compiler，新增 candidate `BUILD-FUZZER-BOOTSTRAP-CC-01`，并扩展 `BUILD-TOOLCHAIN-01`、`AFLNET-FORKSERVER-ABI-01`。
- **运行时动态库要以目标真实链接方式闭合。** ngtcp2 `osslserver` 使用 `libngtcp2_crypto_ossl.so.0` 和 `libngtcp2.so.16`；把这些 `.so` 从构建树复制到 runtime `/opt/benchmark/lib`，设置 RPATH/`LD_LIBRARY_PATH` 并在最终 runtime 里复验 `ldd`，才可避免“构建成功但目标启动失败”。框架应从链接结果收集运行库并做最终镜像依赖检查，而不是依据静态/共享的预期手动猜测。新增 candidate `RUNTIME-ELF-CLOSURE-01`。
- **最小容器缺 OpenSSL 默认配置时，只为证书生成命令指定空配置。** OpenSSL 4.1.0 安装到无系统默认 openssl.cnf 的精简 prefix，`req -x509` 需显式设 `OPENSSL_CONF=/dev/null`。此选项仅用于生成临时 smoke 证书，不应改变被测服务的 TLS 配置。框架应将“生成测试凭证”与 target TLS runtime 配置分开建模。新增 candidate `OPENSSL-EPHEMERAL-CERT-CONFIG-01`。
- **AFLNet calibration 警告必须和量化稳定度并列呈现。** 启动 dry-run 报告 “Instrumentation output varies across runs”，正式 stats 同时记录 22 个 variable paths、97.78% stability；60 秒预跑为 97.82%。该 profile 完成 1,800.067 秒、11,575 execs、53 paths、7.26% bitmap feedback、0 crash/hang。自动框架应保留原始 warning、variable-path 计数与稳定度，并按协议 profile 的门槛判定；warning 本身既不能自动抹掉，也不能单独代替最终稳定度结论。bitmap 只能标为 AFL feedback，不能当作源码行覆盖。扩展 `AFLNET-STABILITY-GATE-01` 与 `COV-01`。
- **QUIC no-response 分类要与 hang/crash 和目标健康分开。** 三次有效 Initial smoke 均返回有效 Initial，目标保持运行并受控退出、释放 UDP/4433。53/53 个正式 queue 输入都能启动新服务、输入后保持存活、SIGTERM 干净退出并释放 listener；39 个无响应、3 个返回 Initial、6 个返回 short-header、5 个返回 Version Negotiation，unique hangs/crashes 均为 0。自动回放应将响应类型、静默、进程状态、受控退出和端口释放建成独立字段，不能把无响应直接判为 hang。扩展 `QUIC-SCOPE-01`、`REPLAY-02` 与 `TRIAGE-03`。
- **交付 ZIP 是删除专用镜像的前置 gate。** 候选包包含构建失败日志、正式/预跑统计、原始队列、逐样本回放、smoke、deadline 与 source lock；CRC/SHA 均通过后，确认没有容器引用，再按精确 image ID 删除 241 MB 专用镜像，并复核 tag/ID 已消失。共享基础镜像与 3.607 GB 构建缓存保留，未运行全局 prune。自动框架要把候选包校验结果、镜像 ID/大小、删除前引用检查和删除后确认写进最终证据，并删除临时候选包以控制占用。扩展 `CLEANUP-01`、`PACK-03`。

本案例新增 candidate `SOURCE-GITLINK-CLOSURE-01`、`BUILD-FUZZER-BOOTSTRAP-CC-01`、`RUNTIME-ELF-CLOSURE-01` 与 `OPENSSL-EPHEMERAL-CERT-CONFIG-01`，并以数值稳定度与回放证据补充 `AFLNET-STABILITY-GATE-01`、`QUIC-SCOPE-01`、`REPLAY-02`、`TRIAGE-03`、`COV-01`、`CLEANUP-01` 和 `PACK-03`。这些是自动基准化框架的输入闭合、构建决策、验收 gate 与清理规则线索，不表示框架代码已实现或已跨目标验证。ngtcp2 源码锁、profile 和 71 号正式结果只在 `71-ngtcp2-QUIC-1.26.0.zip`；本经验只保存在中央经验库。

### 推荐顺序第 72 项：OpenSSL QUIC v1/UDP（4.1.0；稳定性需复核）

- **被测服务 smoke 通过不代表 AFLNet runtime 可运行。** 首次三次 QUIC Initial 均收到 107-byte Retry，服务生命周期正常，但 AFLNet 进程因缺少 `libcgraph.so.8` 以 exit 127 退出。runtime 阶段补装 `libcgraph8`，并分别对最终镜像中的 `/opt/aflnet/afl-fuzz` 和插桩目标运行 `ldd`，检查无 `not found` 后，forkserver 与 60 秒预检才通过。自动框架应对 fuzzer、target 和 helper 分别计算动态依赖闭包；不能以目标协议 smoke 代替 fuzzer 可执行性检查。新增 candidate `AFLNET-RUNTIME-ELF-CLOSURE-01`，并扩展 `RUNTIME-ELF-CLOSURE-01`。
- **短预检稳定不等于正式语料稳定。** 新 runtime 的 60 秒预检为 387 execs、15 paths、100% stability；正式 1,800.065 秒轮为 11,483 execs、64 paths、19.81% stability、4.41% AFL bitmap、1 variable path、0 unique crash/hang。自动框架应将正式 stability 与 variable-path 数作为独立验收信号，短预检仅负责启动和明显退化的早期筛查；正式低于 profile 门槛时要转“需复核”，不能由无 crash、正 bitmap 或 smoke/replay PASS 覆盖。扩展 `AFLNET-STABILITY-GATE-01` 与 `COV-01`。
- **稳定性计数必须能追溯到具体变异输入。** 此轮 stats 报告 `variable_paths=1`，但完成后 `queue/.state/variable_behavior` 中没有可导出的样本，无法将变异反馈归因到具体 OpenSSL 路径。自动框架应核对 stats 计数、变异语料及 AFLNet `variable_behavior` 证据；计数非零但样本缺失时应保存警告和环境信息，报告“原因未知”，不要猜测归因或静默降级。新增 candidate `AFLNET-VARIABLE-PATH-EVIDENCE-01`。
- **QUIC 响应静默要与目标健康及 hang/crash 分开。** 三次跑前和跑后 Initial smoke 都收到 Retry。正式 64/64 queue 输入均启动全新服务、输入后进程存活、SIGTERM 可控退出并释放 listener；36 个无响应、19 个 Retry、9 个 Version Negotiation，unique crash/hang 均为 0。自动回放应独立输出 QUIC 响应头类型、静默、进程存活、退出码和 listener 释放，不把无响应归为 AFLNet hang，也不把 Initial 响应描述成完整 TLS/HTTP3 会话。扩展 `QUIC-SCOPE-01`、`REPLAY-02` 与 `TRIAGE-03`。
- **候选交付校验后精确清理本协议镜像。** 首次失败预检遗留的 180 MB OpenSSL 专属旧镜像与正式轮最终镜像均按确切 image ID 检查标签和容器引用；正式候选 ZIP CRC/SHA 校验通过、且没有容器引用后才删除最终镜像，并验证 ID/tag 消失。保留共享 Ubuntu 基础镜像和 4.75 GB 构建缓存，没有全局 prune。自动化应把 candidate 包摘要、引用计数、镜像 ID/大小和删除后状态写入清理证据；临时候选 ZIP 在最终包复验后应删除。扩展 `CLEANUP-01` 与 `PACK-03`。

本案例新增 candidate `AFLNET-RUNTIME-ELF-CLOSURE-01` 与 `AFLNET-VARIABLE-PATH-EVIDENCE-01`，并以“预检/正式稳定度分栏”和可回放的 QUIC 生命周期数据扩展 `AFLNET-STABILITY-GATE-01`、`RUNTIME-ELF-CLOSURE-01`、`QUIC-SCOPE-01`、`REPLAY-02`、`TRIAGE-03`、`COV-01`、`CLEANUP-01` 与 `PACK-03`。该 profile 的正式稳定性仍需复核，以上规则是供自动基准化框架使用的证据闭合与判定经验，不表示已在框架代码中实现。OpenSSL 源码锁、脚本、队列与完整结果只在 `72-OpenSSL-QUIC-4.1.0.zip`；本经验只保存在中央经验库。

### 推荐顺序第 73 项：picoquic QUIC v1/UDP（v2026.11.12.36f49b7）

- **复用 runtime 依赖经验并在最终镜像强制闭合。** 三次有效 Initial smoke 都成功，但首次 AFLNet 启动因缺少 `libcgraph.so.8` 退出 127。安装 `libcgraph8` 并在最终 runtime 对 AFLNet 与 `picoquicdemo` 分别执行 `ldd`；任何 `not found` 都让镜像构建失败。自动化应将 fuzzer 与被测程序作为两个独立的动态依赖对象，分别验证，不能因为服务能收到 QUIC 包就认为整个 profile 可运行。此项再次验证 `AFLNET-RUNTIME-ELF-CLOSURE-01`。
- **文档命令和文件权限要一起检查。** scaffold 的 README 使用 `./build.sh` 和 `./preflight-benchmark.sh`，但主机文件最初没有 execute bit，直接运行返回 126；将 profile 入口脚本设为可执行后，文档路径才与实际行为一致。自动框架应在交付前检查 shell entrypoint 的 mode bits，或统一用 `bash script.sh` 编写调用说明；新增 candidate `HOST-SCRIPT-EXEC-BIT-01`，并扩展 `BUILD-SCRIPT-MODE-01`。
- **QUIC Initial 响应只能证明目标进入了初始协议处理。** 三次 1,200-byte QUIC v1 Initial smoke 都收到 51-byte Initial 响应，服务仍存活、受控 SIGTERM 退出并释放 UDP/4433；该交换没有完成 TLS handshake 或 HTTP/3。自动报告应记录响应类型和字节数，并将范围明确限制在 Initial 与首个响应，不将其概括为完整 QUIC 会话。扩展 `QUIC-SCOPE-01` 与 `READY-01`。
- **保留 `variable_paths` 与 stability 作为两个指标。** 正式轮为 11,322 execs、48 paths、98.96% stability、1.25% AFL bitmap、6 variable paths、0 unique crash/hang。六个 variable paths 并没有对应低 stability；与 #72 的 1 variable path、19.81% stability 对照，两个字段不能互相替代或简化成单一 pass/fail。自动框架需保留原始计数、位图稳定百分比、campaign 与预检来源，并按 profile 门槛独立判定。扩展 `AFLNET-STABILITY-GATE-01` 与 `COV-01`。
- **回放须区分网络无响应与进程异常。** 48/48 正式 queue 样本都启动全新服务、输入后存活、可控退出并释放 listener；其中 33 个静默、1 个返回 Initial、7 个返回 short-header、7 个返回 Version Negotiation，AFLNet unique hangs/crashes 为 0。自动分类应单独记录 protocol response、目标健康、退出方式和 listener 回收；不能把静默直接标成 hang。扩展 `REPLAY-02`、`TRIAGE-03` 与 `QUIC-SCOPE-01`。
- **候选包通过完整性校验后再按 image ID 回收。** 第一次失败预检和无效的 155 MB 专用 image 均保留了可追踪记录，失败 image 无容器引用后按确切 ID 删除；最终正式轮候选 ZIP CRC 与 SHA-256 通过、引用计数为零后，再删除 155 MB 成功测试 image，并复核 tag/ID 已消失。Ubuntu base 与共享 build cache 保留。自动化应把第一次失败、修复后的正式构建、candidate ZIP 摘要、删除前后 image 状态分开记录，并清掉本 profile 临时 candidate 文件。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `HOST-SCRIPT-EXEC-BIT-01`，并再次验证 `AFLNET-RUNTIME-ELF-CLOSURE-01`，扩展 `BUILD-SCRIPT-MODE-01`、`QUIC-SCOPE-01`、`READY-01`、`AFLNET-STABILITY-GATE-01`、`COV-01`、`REPLAY-02`、`TRIAGE-03`、`PACK-03` 与 `CLEANUP-01`。这些是自动基准化框架的检查项、字段和决策经验，不表示规则已实现或跨更多目标验证。Picoquic 源码、补丁、profile、正式结果与失败预检只在 `73-Picoquic-QUIC-v2026.11.12.36f49b7.zip`；本经验只维护在中央经验库。


### 推荐顺序第 74 项：quic-go QUIC parser（v0.65.0）

- **先按目标语义选择 fuzz backend，不强造 AFLNet 指标。** 该实现的上游 `internal/wire.FuzzHeaderParser` 是 Go testing 原生、进程内 fuzz target，没有 UDP 服务端，也没有 AFLNet stability 或 bitmap。自动化 profile 应允许声明 native backend、测试函数和覆盖范围；对该 backend 只采集 Go 原生日志中的 elapsed、execs、new interesting、total、退出状态与失败标记。未提供的 stability、bitmap、readiness、listener 与网络队列回放字段应标为“不适用/未提供”，不能生成代理数字或把静默当成健康证据。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01` 与 `SCOPE-01`。
- **把 fuzz 时长与外层命令耗时分开校验。** 正式 Go fuzz 显示 1,800.015 秒，但外层包含初始化和收尾的实测跨度为 1,819 秒；预检目标 fuzz 时长 60.092 秒，外层运行跨度 79 秒。自动验收应同时保留命令参数、引擎自身的最终 progress elapsed 和真实 start/end timestamp，使用引擎 elapsed 判断 fuzz 时长、wall-clock span 证明任务完整运行；不能因包编译 `ok ... Ns` 或收尾时间把实际 fuzz 时间算错。扩展 `DURATION-EVIDENCE-01`。
- **隔离并清理每轮 Go cache，同时保留 fuzz 语料。** 使用每个 run 独立的 `GOCACHE`，避免预检语料隐式改变正式轮起点；结束时只把 `GOCACHE/fuzz` 复制为可交付 corpus，再删除临时 build cache。自动框架应将语料保存和临时缓存生命周期作为不同产物策略，并在打包前断言 transient cache 已清空。扩展 `CORPUS-PRESERVE-01` 与 `CLEANUP-01`。
- **按原生 backend 的失败信号验收。** 本次预检 2,253,899 execs、50 new interesting/67 total；正式轮 63,490,835 execs、51 new interesting/68 total，`PASS`、`ok`、退出码 0 且无失败标记。自动化须把 `PASS`/成功包结果、退出码、panic/FAIL/fatal marker 和 native corpus 数分别保存；阈值与指标应由 backend profile 指定，而不是套用 AFLNet 的 stability gate。新增 candidate `NATIVE-FUZZ-ACCEPTANCE-01`。
- **交付包校验后只删除精确目标镜像。** 先生成含 source/toolchain hashes、预检/正式日志、metrics 与 corpus 的候选 ZIP，过 CRC/SHA 校验并确认无容器引用后，才按 image ID 删除 quic-go 专用镜像。共享 Ubuntu base 和 build cache 应保留；自动流程要把候选包摘要、精确 image ID/大小、删除前后引用状态及 tag 消失结果写进清理证据，并删除临时候选 ZIP。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `NATIVE-FUZZ-ACCEPTANCE-01`，并扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01`、`DURATION-EVIDENCE-01`、`CORPUS-PRESERVE-01`、`PACK-03` 与 `CLEANUP-01`。以上是供自动基准化框架参考的采集字段、证据和 gate，不表示框架代码已实现或已跨目标验证。quic-go 源码、脚本、锁文件、运行日志、metrics 与 corpus 只在 `74-quic-go-QUIC-v0.65.0.zip`；本条经验只保存在中央经验库。


### 推荐顺序第 75 项：PJSIP SIP parser（2.17）

- **尊重上游原生 fuzz target 和真实执行范围。** 使用 `tests/fuzz/fuzz-sip.c:LLVMFuzzerTestOneInput` 的 in-process libFuzzer/ASan target；本 profile 不启动 SIP listener，也不提供 AFLNet stability、bitmap 或网络队列 replay。自动框架的 backend profile 应容纳原生函数级 fuzz target，并将不适用的服务端字段留空，不能伪造服务 readiness 或覆盖数据。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01` 与 `SCOPE-01`。
- **把目标执行和报告收集器分别验收。** 首次 60 秒预检中 fuzz 本身完成，但包装脚本因容器缺少 Python 3 而在汇总步骤失败；补齐运行时后重新执行并通过。自动框架应单独记录 fuzzer exit、summarizer exit、指标文件完整性和最终 wrapper 状态；不能把有效 fuzz 误判为目标异常，也不能忽略报告阶段失败。扩展 `RUNTIME-ELF-CLOSURE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **区分引擎 elapsed 和外层 wall time。** 正式轮请求 1,800 秒，libFuzzer 报告 1,865 秒、外层实际跨度 1,872 秒；以引擎原始进度/Done 行作为 fuzz 时长证据，同时保存外层开始结束时间，并解释计时和信号处理容差。若 final_stats 缺少 cov/ft，保存原始日志并从最终进度行提取对应计数，明确其来源。扩展 `DURATION-EVIDENCE-01` 与 `METRICS-SOURCE-01`。
- **包与镜像清理保持先后关系可审计。** ZIP CRC 与 SHA-256 通过后，确认无容器引用，再按精确 image ID 删除 PJSIP 项目镜像并复核 ID/tag 消失；保留构建与日志证据，不执行全局 prune。自动化应在清理记录中保留 candidate archive 摘要、校验状态、镜像大小/引用状态和删除结果。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例的规则线索用于指导自动基准化框架，不表示框架功能已实现或跨目标验证。PJSIP 源码锁、原始 fuzz 日志、预检 wrapper 失败与修复记录、正式运行及最终镜像 smoke 证据只在 `75-PJSIP-SIP-2.17.zip`；经验只汇总于本中央经验库。

### 推荐顺序第 76 项：Impacket SMB2/3 parser（0.13.1）

- **Harness 的命令分发必须受真实结构边界约束。** 初始 harness 在 SMB 命令解析之外尝试广泛递归调用嵌套结构解析器，触发 harness 自身的 `SRV_COPYCHUNK_COPY` `NameError`，并非 Impacket 目标崩溃。移除这条越界调用，只在命令类型、偏移和声明长度均匹配时进入对应 parser 后，预检和正式轮才可接受。自动框架应从协议头的 command/offset/length 建立 dispatch 表；每条 dispatch 都做有效种子对照、边界截断测试和异常归因。Harness 自身未捕获异常必须单独分类为 profile 缺陷，禁止误报成目标 crash。新增 candidate `PY-HARNESS-BOUNDARY-01`，扩展 `TARGET-SCOPE-01` 与 `TRIAGE-03`。
- **Python native backend 的指标应保留原始来源和名称。** Atheris/libFuzzer 报告 1,801 秒、555,056 次执行、304 new units、`cov=184`、`ft=1,071`、50 MB 峰值及 153 个 corpus 文件。这里的 `cov` 是 Atheris 暴露的 Python coverage-edge 计数，`ft` 是 libFuzzer feature 数；二者都不能改写成 AFL bitmap 或源码行百分比。该目标无监听服务，不填 AFLNet stability、server readiness、listener 或 queue network replay。自动框架要让 backend schema 声明可用指标与字段来源，其余值标 `not_applicable`，不可补造。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **日志 marker 分类应基于准确规则，而非子串命中。** 正式日志有三条 libFuzzer 启动告警，提示若干可选 `__sanitizer_*` callback 符号缺失；机器指标 failure marker 为空，进程退出码为 0，没有 traceback、sanitizer report 或 libFuzzer failure。自动化需保留 raw warning、区分告警与 failure，并用锚定的诊断规则或结构化 exit/metrics 分类；简单搜索 `crash` 会误命中 `crash_state` 告警，搜索 `hang` 会误命中 libFuzzer 的 `Change*` mutation 名称。profile 未构建 ASan 时不得把 callback 告警解释成 ASan 报错，也不得宣称 sanitizer 覆盖。新增 candidate `FUZZ-LOG-CLASSIFIER-01`，扩展 `NATIVE-FUZZ-ACCEPTANCE-01` 与 `TRIAGE-03`。
- **解释器 ABI 与离线 wheel 必须整体锁定。** Atheris 3.1.0 wheel 针对 CPython 3.13、manylinux x86_64；profile 将该 wheel、`six` wheel、源档案及基础镜像分别锁 SHA-256，容器运行阶段无网络。自动框架应先读取 Python 实现/版本/ABI/平台标签，再匹配并验 wheel；预检必须在最终镜像、同一资源限制和同一启动入口内执行。任何 ABI 不符或运行时下载都阻断正式 campaign。新增 candidate `PYTHON-WHEEL-ABI-01`，扩展 `SOURCE-LOCK-01` 与 `RUNTIME-ELF-CLOSURE-01`。
- **时长按引擎 `Done` 行验收并同时保存外层跨度。** 本轮请求 1,800 秒，libFuzzer 报告 1,801 秒，外层 UTC span 为 21:11:00–21:41:01；两个证据一致支持正式运行完成。自动框架应保留 requested duration、engine duration、outer start/end 和 wrapper exit，按 backend 定义容差，不使用单一壁钟值代替引擎统计。扩展 `DURATION-EVIDENCE-01`。
- **候选包校验是目标镜像清理的前置 gate。** 38,347,780-byte candidate ZIP CRC 与 SHA-256 `2d299652f6b67b74bbc55cf4bf64a3f472bb8fcf73e90c73901108b076964364` 校验通过，且检查到零容器引用后，才按 exact image ID 删除 319,371,732-byte Impacket 镜像；最终 ZIP 加入清理 JSON 后再次通过 CRC/SHA-256。自动框架应分开记录 candidate/final package digest、容器引用、image ID、字节数和删除前后状态，只回收 profile 专用镜像并清理临时候选包。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `PY-HARNESS-BOUNDARY-01`、`FUZZ-LOG-CLASSIFIER-01` 与 `PYTHON-WHEEL-ABI-01`，并扩展 `TARGET-SCOPE-01`、`TRIAGE-03`、`BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`SOURCE-LOCK-01`、`RUNTIME-ELF-CLOSURE-01`、`DURATION-EVIDENCE-01`、`PACK-03` 和 `CLEANUP-01`。这些是供自动基准化框架参考的触发条件、分类字段和验收 gate，不表示代码已经实现或已跨实现验证。Impacket 源码、harness、种子、日志和 corpus 仅在 `76-Impacket-SMB-0.13.1.zip`；经验集中维护于本库。


### 推荐顺序第 77 项：SMTP / Postfix 3.11.7

- **先识别 AFLNet queue 与 `-E` replay 文件的 framing，再交给协议重放器。** 本轮 8 个原始 SMTP queue 输入为 raw byte stream，另 12 个 `-E` 输出文件由每条请求前置 u32 little-endian 长度。初始 replay harness 将后者的长度字节当作 SMTP 命令，导致报告错误分类；根据 AFLNet 实际输出格式实现自动判型/解帧后，全 20 个样本均能建立连接并获得 SMTP greeting。自动框架应将 fuzzer 导出格式、文件 framing 和协议 payload 分层检测，对未知或矛盾格式拒绝回放并保留原字节；不能把“脚本读到文件”视为“原样协议回放”。新增 candidate `AFLNET-REPLAY-FRAMING-01`。
- **SMTP DATA 是跨多阶段事务，不能按一条命令统计为已覆盖。** 有效事务需先送 `DATA`，确认服务端 `354` 后才发送正文与 dot terminator，并检查最终完成响应（此轮为 `250`）。本次 3 笔 DATA 均完成这一路径。自动框架应在事务 profile 中表达预期服务端中间状态和终止状态，并对截断 body、缺 dot、重复 terminator 分别保留结果。新增 candidate `SMTP-DATA-TRANSACTION-01`，扩展 `REPLAY-02` 与 `READY-01`。
- **区分 AFLNet feedback、目标源码覆盖和初始化延迟。** 正式轮的 0.01% 是 AFLNet helper bitmap，gcov 才是 Postfix target 的 line/function/branch 覆盖；两类指标不得互换。AFLNet `-D` 是 target 初始化等待，不是逐请求 delay；服务 readiness 与协议有效响应要由独立 smoke 断言。自动化报告需保存指标来源/插桩对象和 startup timing semantics，缺失字段标 `not_applicable`，不能将 helper bitmap 宣称为源码覆盖。扩展 `METRICS-SOURCE-01`、`BACKEND-PROFILE-01` 与 `READY-01`。
- **回放 harness 的修复要留下原报告、纠正依据和可重复复验。** 修复前的未解帧报告作为 `queue-replay-initial-unframed-harness.json` 保留并明确标为 superseded；最终 20/20 的 JSON、实际响应字节与覆盖结果来自修复后的离线 replay-only run。自动框架应支持报告 supersession 元数据和 profile/harness hash，避免修正后覆盖历史证据、也避免把旧错误结果继续当验收结果。扩展 `EVIDENCE-PROVENANCE-01` 与 `PACK-03`。
- **删除最终 tag 后还要盘点本轮产生的未标记镜像。** Postfix 初始 final image 清理完成后，历史检查仍找到两张由 rebuild 留下的 976 MB untagged images。确认它们均为同一 Postfix profile 且无容器引用后，才按精确 ID 删除并追加到 cleanup evidence。自动框架应在 build 前给镜像加可查询的项目/run label；清理时枚举该 label 下全部 tagged/untagged IDs、核对历史与容器引用，逐 ID 删除并复查，不能只移除最后的 tag，也不能用全局 prune 代替项目级清理。新增 candidate `CLEANUP-UNTAGGED-01`，扩展 `CLEANUP-01`。
- **经验仍集中于中央库，单协议 ZIP 只承载该实现的可复现源码、profile 和结果。** 本案例的 framing 与事务规则只写入本文件；Postfix ZIP 收录修正后的实现与证据，不复制经验库条目。扩展 `EXPERIENCE-CENTRAL-01`。

本案例新增 candidate `AFLNET-REPLAY-FRAMING-01`、`SMTP-DATA-TRANSACTION-01`、`CLEANUP-UNTAGGED-01` 与 `EXPERIENCE-CENTRAL-01`，并扩展 `REPLAY-02`、`READY-01`、`METRICS-SOURCE-01`、`BACKEND-PROFILE-01`、`EVIDENCE-PROVENANCE-01`、`CLEANUP-01` 与 `PACK-03`。以上是供自动基准化框架参考的触发条件、字段和验收 gate，不表示框架能力已实现或已跨目标验证。Postfix 源码、build profile、framing 修正与逐样本证据仅在 `77-Postfix-SMTP-3.11.7.zip`；经验只汇总于本中央经验库。

### 推荐顺序第 78 项：SSH / libssh 0.12.2

- **优先使用上游协议态 fuzz target，并准确建模它运行的边界。** `ssh_server_fuzzer` 通过本地 socketpair 将变异 SSH peer 数据送入 server 状态机；它不是 TCP daemon。正式轮 1,801 秒、1,242,579 executions、5,297 new units、`cov=3,278`、`ft=10,056`、689 exec/s、526 MB RSS，退出码0且无 ASan/UBSan 错误。自动框架应记录 target 的 reset/transport/协议阶段，区分 libFuzzer coverage counters 与源码覆盖，并将 AFLNet stability、listener readiness、网络回放字段标为不适用。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01` 与 `SCOPE-01`。
- **上游测试选项会改变库目标类型和输出路径。** libssh 的 `UNIT_TESTING=ON` 在 `DefineOptions.cmake` 中强制启用 `BUILD_STATIC_LIB`；同时关闭 `BUILD_SHARED_LIBS` 会令主 `ssh` 与 `ssh-static` 两个目标争用 `src/libssh.a`，Ninja 报 duplicate output rule。profile 保持 `UNIT_TESTING=ON`，并用 `BUILD_SHARED_LIBS=ON` 让主库输出 `.so`、测试专用静态库输出 `.a`，避免冲突。自动框架应在设置缓存变量后解析上游选项副作用，生成图时发现相同产物路径要在 build 前失败并指出目标名。新增 candidate `CMAKE-OUTPUT-COLLISION-01`。
- **Clang sanitizer runtime 是独立构建依赖，不能只检查 compiler binary。** Ubuntu 24.04 的 Clang 18 可启动，但启用 `-fsanitize=address,undefined` 时 CMake compiler check 因缺少 `libclang_rt.asan*` runtime 失败；安装 `libclang-rt-18-dev` 后编译器探针和 target 均通过。自动框架应在 preflight 前验证所需 sanitizer runtimes 可链接，或直接运行最小 sanitizer probe；将 `compiler available` 与 `sanitizer runtime available` 分开记录。新增 candidate `SANITIZER-RUNTIME-01`，扩展 `RUNTIME-ELF-CLOSURE-01`。
- **上游 fuzz 模式要求的弱化协议安全检查和危险开关要显式锁定。** 本 profile 固定 `WITH_INSECURE_NONE=ON` 以让 SSH 协议流程通过 KEX，并设 `WITH_EXEC=OFF` 防止 fuzz 输入触发外部命令；报告说明测试配置，不将其解释为生产加密策略或网络服务结果。自动 profile 应将协议测试所需选项与生产选项分开记录，禁止把 fuzz-only target 配置回用于生产。扩展 `BACKEND-PROFILE-01` 与 `SCOPE-01`。
- **用两层时长证据和最终进度行验收 libFuzzer。** 本轮引擎 `Done` 报 1,801 秒，外层 UTC span 也是1,801秒，exit=0；`final_stats` 未提供结构化 cov/ft 时，从 `#… DONE cov/ft/exec/s/rss` 最终进度行抽取并保留来源。自动框架需保存 engine elapsed、outer start/end、wrapper exit 和 final progress line，不能把封装层的整秒差异当作失败。扩展 `DURATION-EVIDENCE-01`、`METRICS-SOURCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **ZIP 先验后按精确 image ID 清理。** 2.2 MB 交付 ZIP CRC/SHA-256通过、零容器引用后，才删除709,301,225-byte专用镜像并复核 ID/tag 消失；共享基础镜像保留，没有全局 prune。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `CMAKE-OUTPUT-COLLISION-01` 与 `SANITIZER-RUNTIME-01`，并扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01`、`RUNTIME-ELF-CLOSURE-01`、`DURATION-EVIDENCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`PACK-03` 与 `CLEANUP-01`。这些是供自动基准化框架使用的 profile 规则、检查点与证据字段，不表示框架功能已经实现或完成跨实现验证。libssh 源码、profile、日志、lock 和语料仅在 `78-libssh-SSH-0.12.2.zip`；经验只汇总在中央经验库。


### 推荐顺序第 79 项：BoringSSL TLS server fuzzer（0.20261105.0）

- **`FUZZ=1` 构建必须携带安全语义限制，不能当作生产 TLS 配置。** BoringSSL 官方 `FUZZING.md` 说明该模式会放宽若干加密安全检查，以便模糊测试探索解析与状态机路径。报告需显式列出 fuzz-only 构建开关、范围和限制；自动化不得将该 profile 生成的库或服务器直接用于生产，也不能把变异输入接受度解释成生产连接安全性。新增 candidate `BORINGSSL-FUZZ-MODE-01`，扩展 `SCOPE-01` 与 `BACKEND-PROFILE-01`。
- **上游建议的输入上限与实际 harness 参数都应留证。** 上游服务器 target 建议 max_len=4096；本案例使用原生 `fuzz/server.cc` target 和上游 `fuzz/server_corpus`，报告分别保存建议值、实际命令/参数与 corpus 锁定信息。自动框架应从上游 fuzz 文档抽取建议并在 profile 复核，未采用时要求明确说明，不能把文档建议悄悄当成实际配置。新增 candidate `FUZZ-LIMIT-PROVENANCE-01`。
- **按 target/backend 语义挑选验收指标。** `fuzz/server.cc` 是 libFuzzer 进程内 parser/state-machine target，不监听 TCP/TLS 端口。正式轮 1,805 秒、4,110,930 executions、10,059 new units、`cov=9,859`、`ft=34,011`、2,277 exec/s、484 MB peak RSS，退出码0且无 ASan artifact。自动化需把 cov/ft 标为 libFuzzer 指标，不能补出 AFLNet stability、bitmap、readiness、listener 或 network replay；所有不适用字段要显式标 `not_applicable`。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **可复现身份需要同时锁 tag peeled commit 和实下载源档案。** GitHub release tag 解析到 commit `3dc4b63808921e914a3fb1fa61869abc3938781b`；官方仓库自动生成的源归档另保存 SHA-256 `87345c7dc8530f2135bea2e60b11f447474d36668e019b0cef4c57693c063422`。自动框架应区分 release/tag、peeled commit、archive digest 与本地工作树状态；如果平台生成的归档内容与 Git tree 不同，manifest 要记录实际 archive 身份。扩展 `SOURCE-LOCK-01` 与 `EVIDENCE-PROVENANCE-01`。
- **镜像回收应使用包的最终摘要和完整项目镜像清单。** 最终 ZIP CRC/SHA-256通过且容器引用数为0之后，才按精确 ID 删除 1,351,931,312-byte 专用镜像并复核 ID/tag 消失；没有运行全局 prune。自动化在移除镜像前应封存最终包、摘要与清理记录，删除后再更新包及最终 sidecar，并重新校验；若构建遗留 untagged images，还应通过项目/run label 和镜像历史逐一确认归属后清理。扩展 `PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。

本案例新增 candidate `BORINGSSL-FUZZ-MODE-01`、`FUZZ-LIMIT-PROVENANCE-01`，并扩展 `SCOPE-01`、`BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`SOURCE-LOCK-01`、`EVIDENCE-PROVENANCE-01`、`PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。这些是自动基准化框架的 profile 约束、验收字段和清理 gate，不表示框架已实现或已跨目标验证。BoringSSL 源码、fuzz 配置、语料、日志与清理证据仅在 `79-BoringSSL-TLS-0.20261105.0.zip`；经验只汇总在本中央经验库。


### 推荐顺序第 80 项：Mbed TLS TLS parser（4.2.0）

- **识别并优先采用上游原生 harness。** `programs/fuzz/fuzz_server.c` 是 libFuzzer 进程内 TLS server 状态机/握手解析目标，不是可接收网络流量的服务端。框架应读取上游 fuzz target 和构建入口，按 target 类型选择 native backend，并把 listener、readiness、AFLNet stability/bitmap 与网络队列回放标为不适用；不能为了套统一指标而另造一个语义不同的网络服务。扩展 `BACKEND-PROFILE-01`、`SCOPE-01` 与 `METRICS-SOURCE-01`。
- **保留上游语料及其来源证据。** 官方 `programs/fuzz/corpuses/server` 种子原样复制，记录 release archive 与 seed 的 SHA-256；输入上限遵从 upstream `.options` 的 1,048,575 字节建议。自动框架应同时保存原始种子、逐文件摘要、来源路径和变异后的 corpus，避免把自制输入误标为官方有效握手。扩展 `SEED-PROVENANCE-01` 与 `CORPUS-PRESERVE-01`。
- **分别记录 harness 计数和真实时长。** 30 分钟正式轮由 libFuzzer 报告 1,801 秒、3,692,856 execs、2,050 exec/s、1,587 new units、`cov=1984`、`ft=4004`、680 MiB peak RSS；外层容器退出码为 0。自动报告应把最后 progress 的 cov/ft 与 `stat::` final statistics 的来源分开标注，不将 libFuzzer counters 写成源码行覆盖率、AFL bitmap 或稳定性。扩展 `DURATION-EVIDENCE-01` 与 `METRICS-SOURCE-01`。
- **把 sanitizer 可用性和符号化告警分层。** 本轮没有 ASan/UBSan 报告或 crash artifact，但日志有外部 `llvm-symbolizer` 路径无效警告。框架不应把这类可诊断性 warning 误判成目标崩溃，也不能静默丢弃；应保留日志并将 sanitizer outcome、artifact 数量和 symbolizer 状态分字段记录，以便 future crash 的堆栈质量可判读。扩展 `NATIVE-FUZZ-ACCEPTANCE-01` 与 `TRIAGE-03`。
- **正式语料要做只读复验。** 对 569 个最终输入执行独立 libFuzzer merge/replay，所有输入处理完且退出码 0；复验写入独立目录并把正式 corpus 只读挂载，避免验收步骤改变正式结果。merge 输出计数不与正式轮 cov/ft 横向比较。扩展 `REPLAY-02` 与 `CORPUS-PRESERVE-01`。
- **将容器锁定边界说清楚。** 本次记录了精确 image ID、rootfs layer digest、Dockerfile、源码和 vendored Python wheel 哈希，但 Ubuntu APT 包没有通过日期快照锁定。自动交付应区分“精确记录本次镜像”与“可从源完全重建的锁定环境”；后者需要 package snapshot/版本清单，不能仅凭 Dockerfile 宣称完全可复现。扩展 `BUILD-LOCK-01`。

- **移除正式 tag 后仍要检查匿名 buildkit image。** 后续 Docker 盘点发现两张无容器引用的 1.2 GB Mbed TLS `fuzz_server` BuildKit 镜像；配置和构建历史均能追溯到 4.2.0。保存 inspect/history 后按精确 ID 删除，复核 Ubuntu 基础镜像仍在，更新包和 SHA-256；不使用全局 prune。该案例再次验证 `CLEANUP-UNTAGGED-01`、`CLEANUP-01` 与 `PACK-03`。

本案例扩展 `BACKEND-PROFILE-01`、`SCOPE-01`、`METRICS-SOURCE-01`、`SEED-PROVENANCE-01`、`CORPUS-PRESERVE-01`、`DURATION-EVIDENCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`TRIAGE-03`、`REPLAY-02` 与 `BUILD-LOCK-01`、`CLEANUP-UNTAGGED-01`、`CLEANUP-01` 和 `PACK-03`。这些内容是供自动基准化框架设计的证据规则和决策经验，不表示这些能力已经在框架代码中实现。完整源码、种子、正式结果和复验记录只在 `80-Mbed-TLS-TLS-4.2.0.zip`；经验只汇总在中央经验库。


### 推荐顺序第 81 项：Libreswan IKEv2/UDP parser（5.4.1）

- **按传输层选择可执行的 fuzz backend。** Pluto 暴露 IKEv2/UDP:500，而 AFLNet 的 TCP 会话接口不匹配该目标；本 profile 依据 Libreswan 官方 fuzzer-ikev2-01 scanner 改为确定性 UDP 输入生成/送包循环，不虚构 coverage、AFLNet stability、bitmap 或队列指标。框架应允许声明协议 transport、输入驱动器、反馈能力和不适用字段，而不是强套统一后端。扩展 BACKEND-PROFILE-01、SCOPE-01 与 METRICS-SOURCE-01。
- **服务 readiness 要直接检查 socket。** 初版脚本仅观察 Pluto PID；最终 runner 在每次发包前以 ss 确认 UDP/500 正在监听。正式轮 1,367/1,367 ready 与存活、0 crash；预检 45/45 ready 与存活。自动化需将 PID、socket listener、输入后健康分别留作字段；不能用单一 PID 文件替代真正服务就绪。新增 candidate UDP-SOCKET-READINESS-01，并扩展 READY-01 与 REPLAY-02。
- **每个生成的网络输入都要可复现。** 种子依据官方 scanner 的 IKE_SA_INIT 28-byte header template，body 有意保持畸形解析探针；变异仅改 body 并重新计算 declared length。每个输入 sidecar 都记录固定 campaign seed、轮次、源种子/hash、packet hash、header 与变异操作。1367 个包的内容哈希、种子来源、header 模板和 length 全部复核通过。框架应保存生成器版本、seed、变异序列与原始包，不把畸形 probes 描述成有效握手。新增 PACKET-PROVENANCE-01，扩展 SEED-PROVENANCE-01、CORPUS-PRESERVE-01 与 REPLAY-02。
- **容器内核权限与网络边界要一起描述。** 测试只用隔离网络内的 loopback alias，容器有 NET_ADMIN/NET_RAW 以配置和驱动目标接口，外部网络关闭。自动 profile 应记录 capabilities、network mode 与目标地址/端口；只给容器加 capability，不等同给宿主机开权限。扩展 CONTAINER-ISOLATION-01 与 READY-01。
- **区分构建器失败和目标失败，并对 init system 做 profile 配置。** 首次安装失败在 INITSYSTEM=systemd 模式缺少 unit dir；选用上游 INITSYSTEM= 直接启动路径后构建成功。另一次构建失败是 Docker 默认网络拉取 Ubuntu index 不完整，host network 重试成功。自动化应分别归类 source compile、package install、network fetch、harness build、preflight 与 formal 状态，并保存失败轮证据；不将 apt 网络或 systemd 安装错误归因于被测协议。新增 BUILD-INIT-SYSTEM-01 与 BUILD-NETWORK-RETRY-01，扩展 BUILD-LOCK-01。

- **最终 tag 删除后仍要盘点失败构建的匿名镜像。** 后续检查发现一个退出码 2 的 Libreswan 构建容器仍引用 545,617,758-byte 未标记镜像。保存完整 inspect 后按精确容器和镜像 ID 删除，Docker 清理了无引用父层；复核确认 `ubuntu:24.04` 标签仍在，且不运行全局 prune。自动框架应把构建失败产生的容器/中间镜像与正式镜像一起纳入项目级清单，保存清理前引用和清理后存在性证据，并在更新交付包后重校验摘要。再次验证 `CLEANUP-UNTAGGED-01`、`CLEANUP-01` 与 `PACK-03`。

本案例新增 UDP-SOCKET-READINESS-01、PACKET-PROVENANCE-01、BUILD-INIT-SYSTEM-01 与 BUILD-NETWORK-RETRY-01，扩展 BACKEND-PROFILE-01、SCOPE-01、METRICS-SOURCE-01、READY-01、REPLAY-02、SEED-PROVENANCE-01、CORPUS-PRESERVE-01、CONTAINER-ISOLATION-01 、CLEANUP-UNTAGGED-01 与 BUILD-LOCK-01。这些是供自动基准化框架采用的执行条件、字段与证据策略，不代表框架已实现这些能力。Libreswan 源码、脚本、正式结果、种子与侧录仅在 81-Libreswan-IKEv2-5.4.1.zip；经验只汇总于中央经验库。


### 推荐顺序第 82 项：strongSwan IKEv2 parser（6.1.0）

- **正式 corpus 只应含协议样本，不能把说明和校验清单当成 seed。** 初轮 runner 对 seed 目录执行递归全量复制，导致 README 与 `SHA256SUMS.txt` 被 libFuzzer 当作输入；该轮运行 542 秒后停止，材料保存在 diagnostics 并明确排除。最终 runner 按 `*.bin` allowlist 装载四个 IKEv2 样本，预检确认四个种子哈希都在 corpus 中，正式日志明确显示 `4 files found`。自动框架应把 seed manifest、说明与可执行输入分开存放或按扩展名 allowlist 复制，并在正式启动前记录初始 corpus 文件数/总字节数/摘要。新增 candidate `SEED-FILE-FILTER-01`，扩展 `SEED-PROVENANCE-01` 与 `CORPUS-PRESERVE-01`。
- **上游 harness 可能不在发布源包内。** strongSwan 6.1.0 官方 source archive 缺少构建入口引用的 `fuzz/fuzz_ike.c`；从完全相同的 6.1.0 tag 补充该文件，单独锁定其 SHA-256，并把补充来源与 archive hash 同时写入 build lock。自动化应把 release archive 与 harness 补件分别校验，不要默默从当前主分支下载并混入旧版本构建。扩展 `SOURCE-LOCK-01` 与 `EVIDENCE-PROVENANCE-01`。
- **原生 parser target 的验收指标必须和网络服务指标分开。** 上游 `fuzz_ike` 在进程内解析 IKEv2，不启动 Pluto/charon 服务；正式 1,801 秒、83,372,078 executions、46,292 exec/s、6,256 new units、825 MiB peak RSS、exit 0。最终 corpus merge/replay 对 1,051 项全部处理并退出 0，留存848项，得到3,239 features 与810 coverage edges。报告应把 libFuzzer cov/ft 与源码行覆盖、AFLNet bitmap/stability、listener readiness、网络回放区分；没有网络服务时标记 not applicable。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01` 与 `REPLAY-02`。
- **符号化可用性要在最终镜像中探测。** 本镜像设定 `ASAN_SYMBOLIZER_PATH=/usr/bin/llvm-symbolizer-17`，但安装的 `llvm-17-tools` 不含该可执行文件；ASan instrumentation 仍在，无 ASan error 或 crash artifact，但 future stack trace 可能缺少函数名。自动框架应在 image smoke 阶段检查 `test -x "$ASAN_SYMBOLIZER_PATH"`，并分别报告 sanitizer instrumented、symbolizer available、sanitizer findings；不能把 printf interceptor/path warning 误判为 target crash，也不能隐去。新增 candidate `SYMBOLIZER-PATH-CHECK-01`，扩展 `TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **先封存并校验独立包，再精确回收本轮镜像。** ZIP CRC 和 SHA-256 校验通过、容器引用归零后，按四个本任务 image ID 删除 strongSwan 专用镜像并复核 ID/tag 均不存在；未运行全局 prune。自动清理记录要保留被删 ID、清理前 tag/容器引用和清理后状态；写入清理证据后重建 ZIP 并再次校验 sidecar。扩展 `PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。

本案例新增 candidate `SEED-FILE-FILTER-01`、`SYMBOLIZER-PATH-CHECK-01`，并扩展 `SEED-PROVENANCE-01`、`CORPUS-PRESERVE-01`、`SOURCE-LOCK-01`、`EVIDENCE-PROVENANCE-01`、`BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`REPLAY-02`、`TRIAGE-03`、`PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。这些是面向自动基准化框架的触发条件、判定与证据经验，不表示对应规则已在框架代码中实现或跨实现验证。strongSwan 源码、harness 补件、种子、日志和清理证据仅在 `82-strongSwan-IKEv2-6.1.0.zip`；经验只汇总在中央经验库。


### 推荐顺序第 83 项：Apache Kerby Kerberos message parser（2.1.2）

- **协议种子要保留上游测试实际交给 decoder 的字节。** 初始 corpus 使用 Kerby 2.1.2 codec tests 的 8 个 DER fixture，另有 1 个单独标记的已知 AS-REQ finding；其中 4 个 `.token` 原样复制，4 个上游以 ASCII hex 保存的 fixture 仅解码为测试原本传入的字节。逐项哈希和长度均留档。自动框架应区分原样复制与必要格式解码，保存转换依据、上游路径和转换前后摘要；已知 finding 必须显式标记，不能混作普通有效协议种子。扩展 `SEED-PROVENANCE-01` 与 `CORPUS-PRESERVE-01`。
- **已知异常只允许按可复现的精确条件过滤，并逐类计数。** 独立分析保存了 5 类 finding：空输入 NPE、3 种 GeneralizedTime 格式异常、以及 `Asn1Flags.value2Flags` 的越界异常。正式 Jazzer harness 只过滤对应异常类型与调用点，输出分类计数；任何其他异常仍 fail-fast。正式轮退出码为 0，但出现大量已知过滤事件，因此结论必须写成“通过且带有明确计数的已知异常过滤”，不能写“无崩溃”。新增 candidate `KNOWN-FINDING-FILTER-01`，扩展 `TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **样本 timeout 要由单独复放校准，且重试过程作为诊断证据保留。** 一秒 per-input timeout 的首轮在 739 秒停止；触发输入在 10 次独立进程复放中均于 741 ms 完成，说明该阈值留给 JVM/解析抖动的余量不足。第二轮在 777 秒发现并保存 ASN.1 flags 越界 finding；这些尝试归入 diagnostics，不并入最终指标。最终改用 5 秒 timeout 后完成 1,801 engine seconds、1,805 秒外层跨度。自动框架应把单样本 timeout 与总 campaign deadline 分开配置；按复放耗时留余量，并保留被替代轮次及其排除理由。扩展 `LIBFUZZER-01`、`TIMEOUT-02` 与 `DURATION-EVIDENCE-01`。
- **Java 进程内 decoder 应走 native coverage backend，并把过滤、覆盖与 merge 指标分开。** Jazzer v0.30.0 单 CPU 正式轮为 141,803,002 executions、5,814 new units、`cov=797`、`ft=2,858`、78,735 exec/s、841 MiB 峰值 RSS；399 个磁盘 corpus 输入 merge 到 315 项，merge 结果 `cov=801`、`ft=2,865`。这是 `KrbCodec.decodeMessage(ByteBuffer.wrap(data))` 的进程内调用，没有 KDC listener，因此 readiness、AFLNet bitmap/stability 和网络 replay 不适用。框架应分别记录 campaign counters、known-finding filter counters 和 post-run merge/replay；不得把 cov/ft 报成源码行覆盖或服务反馈。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`REPLAY-02` 与 `SCOPE-01`。
- **打包后要继续核查同项目失败构建留下的匿名镜像。** Kerby 完成包校验后，除最终镜像外，还按精确 ID 清理了 5 张中间镜像及 3 个退出容器，并保留清理前后的引用证据。自动清理应按 profile/run 标签或完整 build history 汇总 tagged/untagged 镜像和容器，校验 ZIP 与摘要后逐 ID 删除并复查；不能只删最终 tag，也不能全局 prune。扩展 `PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。

本案例新增 candidate `KNOWN-FINDING-FILTER-01`，并扩展 `SEED-PROVENANCE-01`、`CORPUS-PRESERVE-01`、`TRIAGE-03`、`NATIVE-FUZZ-ACCEPTANCE-01`、`LIBFUZZER-01`、`TIMEOUT-02`、`DURATION-EVIDENCE-01`、`BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`REPLAY-02`、`SCOPE-01`、`PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。以上为自动基准化框架的 profile、验收和证据规则输入，不表示实现已在框架代码中落地或跨协议验证。Kerby 源码、harness、原始种子、known-finding 复现、日志、语料和清理证据仅在 `83-Apache-Kerby-Kerberos-2.1.2.zip`；经验集中维护于本库。


### 推荐顺序第 84 项：Heimdal Kerberos KDC request parser（7.8.0）

- **兼容实现可以提供协议样本，但必须追踪到被测 decoder 实际收到的字节。** Heimdal 本轮没有足够的现成 KDC request corpus，因此选取 Apache Kerby 2.1.2 官方 codec tests 中的 AS-REQ、TGS-REQ 和 PKINIT AS-REQ fixture。两个 ASCII-hex fixture 按 Kerby 测试 helper 的既有行为解码为原始 DER；其余字节原样复制。清单记录来源路径、转换方式、长度与 SHA-256。自动框架应验证消息方向与目标 parser 入口匹配，并保存转换前后哈希；跨实现来源只说明样本出处，不代表 Heimdal 对该样本的语义接受结论。新增 candidate `SEED-CROSS-IMPLEMENTATION-01`，扩展 `SEED-PROVENANCE-01` 与 `CORPUS-PRESERVE-01`。
- **全量构建失败时，按实际 harness 证明最小依赖闭包。** Heimdal 顶层构建遇到可选 `libkrb5` 的 `rk_getpwnam_r` 链接错误；目标 harness 实际调用 `decode_AS_REQ`/`decode_TGS_REQ`，因此从符号和链接依赖构建 `roken`、`vers`、`com_err`、生成的 `asn1` 与所需 headers。代码生成步骤的 leak suppression 只用于构建命令，正式 fuzz 仍使用默认 ASan runtime。框架必须逐一说明直接依赖、被排除组件和 sanitizer 设置边界，不能把无分析的“裁剪构建”判为通过。该实践验证 `BUILD-TARGET-CLOSURE-01`。
- **以独立容器承载长测，并把早停轮排除在正式结果之外。** 两次前台轮都在约 999 秒因会话时限提前停止，原始证据标记为 incomplete；正式结果改由 detached 容器执行，记录容器 ID、起止时间、engine elapsed、退出码和 OOM 状态。正式轮完成 1,801 秒、230,773,685 executions、1,714 new units、`cov=663`、`ft=1127`、612 MiB、exit 0。自动框架需要用完整运行时与终态联合验收；缺终态或时间不足的轮次不能被正式报告引用。扩展 `LIFECYCLE-03` 与 `DURATION-EVIDENCE-01`。
- **parser 型目标不填网络服务指标。** harness 在进程内调用两个 ASN.1 request decoder，不启动 KDC；因此 listener/readiness、AFLNet stability/bitmap 与网络队列 replay 不适用。`cov/ft` 是 libFuzzer 的 feedback counters/features，不是源代码行覆盖。另做独立 merge/replay：361 个磁盘输入全量处理并退出 0，保留 291 项；正式 corpus 不被改写。扩展 `BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01`、`REPLAY-02` 与 `CORPUS-PRESERVE-01`。
- **磁盘清理要保存证据，也要坦白部分缓存仍在。** ZIP 候选通过 CRC/SHA 后，按准确容器 ID 与 image ID 删除 Heimdal 对象，并确认共享 Ubuntu 24.04 镜像保留；一条描述过滤的 BuildKit prune 回收四条缓存记录、报告 79.95 MB。后续更精确的缓存清理未执行，因自动审批遇到账户 usage limit；仍有相关私有缓存记录。自动化应把容器/镜像和 build cache 分别盘点，保留前后清单并在包内说明未清完的部分；不要用全局 prune 代替，也不要声称缓存已全部清除。扩展 `CLEANUP-01`、`CLEANUP-UNTAGGED-01` 与 `PACK-03`。

本案例新增 candidate `SEED-CROSS-IMPLEMENTATION-01`，并扩展 `SEED-PROVENANCE-01`、`CORPUS-PRESERVE-01`、`BUILD-TARGET-CLOSURE-01`、`LIFECYCLE-03`、`DURATION-EVIDENCE-01`、`BACKEND-PROFILE-01`、`METRICS-SOURCE-01`、`SCOPE-01`、`REPLAY-02`、`CLEANUP-01`、`CLEANUP-UNTAGGED-01` 与 `PACK-03`。这些是为后续自动基准化框架提供的决策条件、证据字段和验收经验，不表示框架已经实现这些能力。Heimdal 源码、harness、种子、运行日志、语料及清理证据仅在 `84-Heimdal-Kerberos-7.8.0.zip`；经验只汇总于本中央经验库。


### 推荐顺序第 85 项：MIT Kerberos ASN.1 parser（1.22.3）

- **先从上游 fuzz harness 确认被测边界。** 选用 MIT 发布包内 `src/tests/fuzzing/fuzz_asn.c`，它在进程内调用 ASN.1 编解码函数，不启动 KDC。自动框架应先识别 target 的调用路径和输入单位，再决定使用 native libFuzzer 还是网络服务后端；不能仅因项目名是 Kerberos 就自动启动 KDC 或报告 listener/AFLNet 指标。扩展 `BACKEND-PROFILE-01`、`SCOPE-01` 与 `METRICS-SOURCE-01`。
- **保留官方语料的原始字节与出处。** 初始 corpus 为 MIT release 中的 72 个种子，逐项原样复制并保存相对路径与 SHA-256。种子覆盖多类 ASN.1 encode/decode routine，但不是完整 Kerberos client/server exchange；自动报告应描述实际编码层和消息范围，不能将 decoder vector 说成有效线上会话。扩展 `SEED-PROVENANCE-01` 与 `CORPUS-PRESERVE-01`。
- **一个 timeout artifact 只能先算待分类事件。** 首轮因单个 timeout 以 exit 70 结束，因此保留为 incomplete 诊断、不能并入正式结果。对应 artifact 在相同 per-input timeout 下的五次独立复放均于 1–2 ms 完成，没有复现；随后在无并行构建/模糊测试的条件下重新完整运行 1,801 秒并通过。证据不能证明首次事件一定由资源竞争造成，所以报告只说明未复现、不将它定性为缺陷。框架应把 campaign timeout 与单输入 timeout 分开，并提供 `incomplete / reproduced / not-reproduced` 等可审计分类；保留原始日志、输入、复放次数与正式轮排除理由。扩展 `TIMEOUT-02`、`TRIAGE-03`、`DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **campaign 语料和复验输出要分开统计。** 正式轮从 72 个官方种子起步，结束时运行 corpus 为 401 个文件；独立 merge/replay 全部处理 401 项后留存 318 项，退出码 0。报告应分别记录初始 seeds、campaign corpus、merge 输入/输出与各自 counters；merge 后的 `cov=1328, ft=2789` 不能覆盖正式轮的 `cov=1328, ft=2790`，也不能把保留文件数误写成 fuzz 新增数。扩展 `REPLAY-02`、`CORPUS-PRESERVE-01` 与 `METRICS-SOURCE-01`。
- **版本锁、签名和最终结论必须互相对应。** 1.22.3 的 archive SHA-256、MIT detached signature、发布指纹、Clang 21、libFuzzer/ASan、seed manifest、正式和诊断结果均写入证据；仅隔离重跑是正式 campaign。自动交付应将每个结论链接到相应 run ID/source hash，不能只保存一个最终 exit code。扩展 `SOURCE-LOCK-01`、`BUILD-LOCK-01`、`EVIDENCE-PROVENANCE-01` 与 `PACK-03`。

本案例扩展 `BACKEND-PROFILE-01`、`SCOPE-01`、`METRICS-SOURCE-01`、`SEED-PROVENANCE-01`、`CORPUS-PRESERVE-01`、`TIMEOUT-02`、`TRIAGE-03`、`DURATION-EVIDENCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`REPLAY-02`、`SOURCE-LOCK-01`、`BUILD-LOCK-01`、`EVIDENCE-PROVENANCE-01` 与 `PACK-03`。这些是为自动基准化框架提供的判定和证据经验，不表示规则已在框架代码中落地或跨目标验证。MIT Kerberos 源码、原始种子、诊断与正式运行证据只在 `85-MIT-Kerberos-ASN1-1.22.3.zip`；经验仅集中维护于本库。


### 推荐顺序第 86 项：libwebsockets WebSocket server（5.0.0）

- **先分清 parser、网络服务与应用处理范围。** 本目标是上游 `test-server` 的 `dumb-increment-protocol`，需要真实 loopback TCP 连接、HTTP Upgrade 和随后的 WebSocket frames；AFLNet 的 HTTP response-state feedback 可用，但 dumb mode 没有目标代码 bitmap。报告应逐项说明应用处理器、传输和反馈范围，并把 0% helper bitmap 标为非源码覆盖；框架应避免因为项目被称作 WebSocket 库就默认将其当作进程内 parser。扩展 `BACKEND-PROFILE-01`、`SCOPE-01` 与 `METRICS-SOURCE-01`。
- **配置阶段的 sanitizer crash 要与输入触发缺陷分开。** 使用数值接口 `-i 127.0.0.1` 时，上游 sockaddr 转换在接收输入之前发生 stack-buffer-overflow，五次全新进程复放均重现。最终在隔离容器内使用 `-i lo`，未改上游代码。自动化应记录命令行/接口选择、监听器启动阶段和是否已送入输入；配置阶段的可复现 sanitizer 事件应独立分流，不能计作 fuzz corpus finding，也不能因更换配置而从诊断材料中删掉。新增 candidate `PREINPUT-SANITIZER-TRIAGE-01`，扩展 `TRIAGE-03`、`READY-01` 与 `EVIDENCE-PROVENANCE-01`。
- **协议 smoke 应解析完整 frame 序列。** 首版检查器假设 Close 是第一个响应 frame，实际上游先回 text frame 再发 code 1001 的 Close。修正后按 length/opcode 解析 frame 序列，并独立检查握手 Accept header、子协议和 Close code。自动 smoke 不应只匹配响应前缀或固定 frame 顺序；校验失败要区分 verifier 假设错误与目标协议缺陷，并保存被纠正的初轮证据。扩展 `READY-01` 与 `PROTOCOL-SMOKE-01`。
- **用原始 queue 做新进程存活复验，不把响应字节数当协议正确性。** 13 个 queue 文件逐项在全新服务进程中到达 listener、完整送入，目标均保持存活；共收到 2,548 response bytes、0 transport error。此验收只证明进程存活和传输回放可行，不能说明 malformed frames 都应获特定协议响应。框架应保留逐文件 SHA、readiness、sent、response bytes 与 process exit 字段，并明确判定边界。扩展 `REPLAY-02`、`READY-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **不完整计时必须剔出正式轮，定时器退出码要解释清楚。** 首次 1,800 秒请求只持续 1,518 秒，外层会话结束时缺失 end epoch/run status，作为 incomplete attempt 留存。完整重试实际 active seconds 为 1,800，fuzzer exit 0、target survived，runner 的 `wrapper_status=124` 是到时发送 SIGINT 后使用的完成标记。自动验收应检查 active elapsed、开始/结束 epoch、target state 和 fuzzer exit 的组合；不能仅看 shell status，也不能用部分运行指标填满正式轮。扩展 `DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **Docker 拉取环境和最终环境锁要分别留痕。** Ubuntu APT 通过 Docker 默认网络拉取不稳定，改用 host network 构建后成功；最终包记录镜像 ID、实际 Debian 包版本与 source/patch hashes，但 Ubuntu APT 未用快照锁定。框架应保留首次 fetch 错误和成功重试方式，同时区分“本次精确镜像可识别”和“从当前仓库完全重建可保证一致”，不能把前者写成后者。扩展 `BUILD-NETWORK-RETRY-01` 与 `BUILD-LOCK-01`。
- **精确清理要在最终 ZIP 校验后执行。** 正式镜像为 `sha256:075aaa4e2ef7e4ec32a340bb2229c928edd192cdd174af22761a5cb375c46a87`，正式容器 ID、退出码和时长已封存。自动清理应先完成包 CRC/SHA、检查镜像引用容器归零，再按确切容器与镜像 ID 删除，并在清理后更新清理记录及重验 ZIP；禁止以全局 prune 代替项目级清点。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `PREINPUT-SANITIZER-TRIAGE-01`、`PROTOCOL-SMOKE-01`、`BUILD-NETWORK-RETRY-01`，并扩展 `BACKEND-PROFILE-01`、`SCOPE-01`、`METRICS-SOURCE-01`、`TRIAGE-03`、`READY-01`、`EVIDENCE-PROVENANCE-01`、`REPLAY-02`、`NATIVE-FUZZ-ACCEPTANCE-01`、`DURATION-EVIDENCE-01`、`BUILD-LOCK-01`、`PACK-03` 与 `CLEANUP-01`。这些是为自动基准化框架设计的判定条件、字段和证据要求，不表示框架代码已经实现或跨实现验证。libwebsockets 源码、适配器、种子和完整运行证据只在 `86-libwebsockets-WebSocket-5.0.0.zip`；经验只集中于本中央经验库。


### 推荐顺序第 87 项：uWebSockets WebSocket frame parser（v20.81.0）

- **先读上游输入转换 helper，再按 target 实际收到的字节构造种子。** 上游 `makeChunked()` 把输入首字节当作 chunk 长度控制符，后续数据才交给 `WebSocketProtocol::consume()`。第一版直接写 RFC 6455 frame 会把 frame 首字节吞掉。修正后每个 manifest 同时记录 fuzz-file 摘要、解码后的 parser-payload 摘要及长度，并用 round-trip 校验。自动框架应把 harness 的 framing/wrapper 作为显式 input adapter；报告要能追溯“文件字节 → 解包后 parser 字节”，不能只把样本标签当成输入语义。新增 candidate `SEED-ENCODING-BOUNDARY-01`，扩展 `SEED-PROVENANCE-01` 与 `SCOPE-01`。
- **烟测语料必须和正式初始种子隔离。** 首次 build smoke 将变异文件写回正式 `seeds/`，使后续 90 个文件而非预期 13 个被误认为初始 corpus。受影响的 preflight 与约 159 秒正式尝试留在 diagnostics，不计正式数据；修正后 smoke 使用独立目录，正式 runner 只复制 manifest allowlist 并逐项核对 SHA。自动框架应在每个阶段记录初始文件数及摘要，并阻止 smoke、preflight 或 replay 改写 canonical seed set。新增 candidate `SMOKE-CORPUS-ISOLATION-01`，扩展 `CORPUS-PRESERVE-01` 与 `SEED-FILE-FILTER-01`。
- **正式轮要以干净 corpus 和 run 终态联合验收。** 修正后 13 个初始 seeds 的 60 秒预检通过；隔离后的正式轮完成 1,801 秒、517,733,331 executions，exit 0，无 sanitizer/crash artifact。另行处理 607 项 merge/replay corpus，独立目录留存，跑后 1,000-run smoke 也通过。自动规则应把 seed-integrity gate 放在计时启动前，初始数目不符就拒绝正式轮；被污染或早停轮保留为诊断并明确排除理由。扩展 `DURATION-EVIDENCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`REPLAY-02` 与 `EVIDENCE-PROVENANCE-01`。
- **成功清理仍要经过封包前后两次校验。** 最终 ZIP 含源码、adapter、种子、原生 binary、正式/排除运行和 Docker 清理证据；CRC/SHA 通过后按精确容器 ID 和 image ID 删除两个容器及 858,131,121-byte 专用镜像，写入清理证据后重新封包并重验 SHA。自动流程应把“删除前的包验证”和“把清理证据写入后的最终包验证”设为两个门槛，避免最终记录变动使 sidecar 过时。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `SEED-ENCODING-BOUNDARY-01`、`SMOKE-CORPUS-ISOLATION-01`，并扩展 `SEED-PROVENANCE-01`、`SCOPE-01`、`CORPUS-PRESERVE-01`、`SEED-FILE-FILTER-01`、`DURATION-EVIDENCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`REPLAY-02`、`EVIDENCE-PROVENANCE-01`、`PACK-03` 与 `CLEANUP-01`。这些是供自动基准化框架使用的判定条件和证据要求，不代表框架代码已经实现这些能力。uWebSockets 源码、harness、种子与运行证据只放在 `87-uWebSockets-WebSocket-v20.81.0.zip`；经验仅集中维护于本库。


### 推荐顺序第 88 项：WebSocket++ HTTP Upgrade 与 WebSocket parser（0.8.2）

- **正常的协议拒绝异常应在目标 parser 边界分类，不能直接算作 crash。** 首轮 smoke 在第 14 次变异时制造了非法 HTTP header name；上游 `request.consume()` 明确会为畸形语法抛 `websocketpp::http::exception`。首版 harness 没接住，导致异常退出。修正仅在 HTTP request parse 调用处捕获此具体异常；ASan、UBSan 或其他异常仍传播并使运行失败。保留原始输入、日志、修复前 harness 与二进制；该诊断轮不进入 campaign 指标。自动框架应允许 profile 声明“预期解析拒绝”的异常类型/调用边界，同时拒绝宽泛 `catch (...)` 或隐藏 sanitizer 事件。新增 candidate `EXPECTED-PARSER-EXCEPTION-01`，扩展 `TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **每个阶段的 corpus 要有自己的写目录。** build smoke 在副本中工作，正式轮根据 manifest allowlist 复制 12 个固定种子，merge 与 post-smoke 各有独立输出目录；正式 corpus 的 SHA-256 inventory 在后置验收前后完全一致。自动化应对 canonical seed directory 实施只读/哈希门禁，记录 initial file count 并使用 manifest 过滤输入；说明文件不应被顺手送给 fuzzer。扩展 `SMOKE-CORPUS-ISOLATION-01`、`CORPUS-PRESERVE-01`、`SEED-FILE-FILTER-01` 与 `REPLAY-02`。
- **缺少 symbolizer 是诊断能力警告，不是 sanitizer finding。** 即便装了 Clang tools，正式 Ubuntu image 内也没有 `llvm-symbolizer` 可执行文件，日志因此出现一次外部路径 warning；campaign exit 0，没有 ASan 报告或 artifact。框架应在构建/预检阶段探测 symbolizer 可执行路径，并分开报告符号化可用性、sanitizer outcome 和 crash artifact 数；不得把 warning 误报成目标 crash，也不应静默抹掉。新增 candidate `SYMBOLIZER-AVAILABLE-01`，扩展 `BUILD-LOCK-01`、`NATIVE-FUZZ-ACCEPTANCE-01` 与 `TRIAGE-03`。
- **以 run 终态、时间和回放一起决定是否接受。** 预检 61 秒/2,089,389 runs 通过；正式 libFuzzer `Done` 为 1,801 秒、33,213,955 executions、`cov=784`、`ft=3498`、exit 0。893 个 campaign corpus 输入 merge/replay 后保留 625；另一个 1,000-run smoke 退出 0。自动报告应分开列 preflight、campaign、merge 和 post-smoke 的计数及 exit 状态。该目标是进程内 parser，AFLNet stability、bitmap、listener readiness 和网络队列回放不适用；`cov/ft` 不能写成源码行覆盖。扩展 `DURATION-EVIDENCE-01`、`REPLAY-02`、`METRICS-SOURCE-01`、`BACKEND-PROFILE-01` 与 `SCOPE-01`。
- **最终摘要应在容器清理后重新生成并验包。** 初验通过后按精确正式容器 ID 和唯一 `websocketpp-benchmark:0.8.2` image ID 删除容器与 1,013,681,468-byte 镜像；把清理记录加入 profile 后重建 ZIP、重验 CRC/SHA。自动流程应识别最后写入会改变 package hash，不能沿用清理前摘要；禁止用全局 prune 替代。扩展 `PACK-03` 与 `CLEANUP-01`。

本案例新增 candidate `EXPECTED-PARSER-EXCEPTION-01`、`SYMBOLIZER-AVAILABLE-01`，并扩展 `TRIAGE-03`、`NATIVE-FUZZ-ACCEPTANCE-01`、`SMOKE-CORPUS-ISOLATION-01`、`CORPUS-PRESERVE-01`、`SEED-FILE-FILTER-01`、`REPLAY-02`、`BUILD-LOCK-01`、`DURATION-EVIDENCE-01`、`METRICS-SOURCE-01`、`BACKEND-PROFILE-01`、`SCOPE-01`、`PACK-03` 与 `CLEANUP-01`。这些是服务于后续自动基准化框架的判定与证据输入，不表示相关能力已在框架代码中实现。WebSocket++ 源码、adapter、seed、正式结果和诊断只在 `88-WebSocketPP-WebSocket-0.8.2.zip`；经验仅汇总于本中央经验库。


### 推荐顺序第 89 项：Python websockets Frame parser（17.4）

- **种子生成器、校验器和 fuzz target 必须使用同一锁定解释器及模块路径。** 本地宿主机的 Python 导入了系统自带的另一版 `websockets`，无法验证 17.4 的符号；该命令没有改动种子，也没有启动正式运行。正式 seed verifier 后续在 profile venv 中以锁定源码目录设置 `PYTHONPATH`，确认 14 个 manifest 文件、尺寸和 SHA-256 完全匹配。自动框架应让 seed generation/verification 明确绑定目标 profile interpreter，并在结果中记录解释器、模块实际导入路径和包版本，防止“命令成功但检查错对象”。扩展 `SEED-PROVENANCE-01`、`BUILD-LOCK-01` 与 `ENV-LOCK-01`。
- **基于目标的 serializer 造种子时，要把非确定性输入固定下来。** 14 个 WebSocket 帧样本中，有效帧通过目标版本 `Frame.serialize(mask=True)` 编码；固定 mask key 后逐字节可复现。其余 raw 样本针对 reserved opcode/RSV、未 mask 的客户端帧、截断的 extended length/mask 和控制帧边界。自动框架应将“真实 serializer 产出”与“手工非法编码”分别记入 provenance，固定随机源，并让 manifest 精确约束种子集合、摘要和解释说明。新增 candidate `SEED-DETERMINISM-01`，扩展 `SEED-PROVENANCE-01`、`SEED-COVERAGE-BASIS-01` 与 `SEED-MANIFEST-01`。
- **merge 的退出码不足以证明回放成功。** Atheris 正式 fuzz 由 venv Python 启动；libFuzzer merge 会直接通过脚本 shebang 重新运行 target。首轮 harness 不可执行，第二轮虽设成可执行但子进程的 `/usr/bin/env python3` 找不到 venv 中 Atheris；两次 merge 都写了状态码 0，却逐项回放失败并产生 0 个文件。正确运行需将 harness 设为可执行，并在 merge 时把 profile venv 放在 `PATH` 前端；验收同时要求无 `Permission denied`、无 traceback/`ModuleNotFoundError`、有 `MERGE-OUTER: successful`、处理数符合输入数且输出 corpus 非空。修正后 111 项实际处理，合并为 55 项。自动框架应从日志核对子进程执行结果与产物，不可只信 wrapper 状态码。新增 candidate `MERGE-SUBPROCESS-ENV-01`，扩展 `REPLAY-02`、`EVIDENCE-PROVENANCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。两次无效日志保留为排除诊断，未计入正式结果。
- **把 preflight、正式轮、merge、post-smoke 的输入目录分开，并证明正式语料不变。** build smoke 使用副本，正式轮从 14 个锁定种子开始；campaign 产出的 111 个文件进入独立 merge 输出目录，1,000-run post-smoke 又从 canonical seeds 的独立副本启动。formal corpus 的 before/after SHA-256 inventory 相同。自动框架应防止 seed verification、merge 和 post-smoke 修改正式输入目录，分别保存 corpus inventory。扩展 `SMOKE-CORPUS-ISOLATION-01`、`CORPUS-PRESERVE-01`、`SEED-FILE-FILTER-01` 与 `REPLAY-02`。
- **Python 扩展 fuzz engine 的 ABI 和子进程环境都属于 build contract。** Atheris 3.1.0 wheel 锁为 CPython 3.14 manylinux x86-64，并记录精确 wheel SHA-256；正式报告锁定 Ubuntu、CPython、包版本和源档案 SHA-256。框架应校验 wheel 标签与 Python ABI，并在 merge 子进程中保留相同 venv `PATH`/`PYTHONPATH`，不把宿主机包路径偷偷引入运行环境。扩展 `BUILD-LOCK-01`、`ENV-LOCK-01` 与 `REPLAY-02`。

本案例新增 candidate `SEED-DETERMINISM-01`、`MERGE-SUBPROCESS-ENV-01`，并扩展 `SEED-PROVENANCE-01`、`SEED-COVERAGE-BASIS-01`、`SEED-MANIFEST-01`、`BUILD-LOCK-01`、`ENV-LOCK-01`、`REPLAY-02`、`EVIDENCE-PROVENANCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`SMOKE-CORPUS-ISOLATION-01`、`CORPUS-PRESERVE-01` 与 `SEED-FILE-FILTER-01`。这些规则用于指导未来自动基准化框架，不能据此声称框架代码已经实现对应能力。协议源码、adapter、seed、运行结果、诊断和 cleanup evidence 只放在 `89-python-websockets-WebSocket-17.4.zip`；经验条目统一集中于本库。


### 推荐顺序第 90 项：GNU Inetutils Telnet server（2.8）

- **网络服务 ready 与队列 replay 是两个独立验收点。** Telnet 2.8 完成 1,801 秒 AFLNet/TCP 轮后，要对最终 357 个 queue 样本逐项重新送入新服务实例；只验证端口监听或 fuzz 进程退出，不能替代 replay。结果为 357/357 已 replay、349 个样本能继续产生目标反馈、零传输错误，服务存活。自动框架应把 testcase 计数、成功发送数、有效响应/状态数与服务存活状态分列，不能把“连接成功”写成“所有输入已验证”。扩展 `REPLAY-02`、`PROTOCOL-SMOKE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **协议传输类型必须进入 replay profile。** Telnet 输入运行在 TCP byte stream 上；不能复用 UDP 的“一 testcase 一 datagram”假设。框架应按 profile 选择 framing、连接复用/重建策略和回放记录字段，并在结果里注明回放边界。扩展 `BACKEND-PROFILE-01`、`SCOPE-01` 与 `REPLAY-02`。

本案例扩展 `REPLAY-02`、`PROTOCOL-SMOKE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`BACKEND-PROFILE-01` 与 `SCOPE-01`。这是供自动基准化框架使用的验收经验，不代表框架已经自动实现 Telnet 的 TCP replay。实现、种子和正式证据只在 `90-GNU-Inetutils-Telnet-2.8.zip`。


### 推荐顺序第 91 项：telnetlib3 Telnet server（5.0.2）

- **Python 异步实现可以直接测 parser，但执行边界必须按真实调用链核实。** telnetlib3 目标通过真实 `TelnetServer` 和 asyncio transport 喂入协议字节；transport 用内存实现，不启动外部 TCP listener。自动框架应从 harness 识别目标到底是进程内 parser、内存 transport 还是监听服务，并只启用适合该边界的 readiness 与 replay 检查。扩展 `BACKEND-PROFILE-01`、`SCOPE-01` 与 `PROTOCOL-SMOKE-01`。
- **把 timeout 与 crash/OOM 分开治理。** Atheris 3.1.0 的 fork 模式可用 `-ignore_timeouts=1` 让长轮次继续，但每个 timeout 仍应单独保存并用普通模式复放；不得把 crash、OOM 或其他非 timeout 错误一起忽略。37 个 timeout 候选均做了独立复放，语料检查通过。自动框架要把被忽略的候选计数、分类重放和父进程终态一并纳入正式验收。扩展 `LIBFUZZER-01`、`DURATION-EVIDENCE-01`、`TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例扩展 `BACKEND-PROFILE-01`、`SCOPE-01`、`PROTOCOL-SMOKE-01`、`LIBFUZZER-01`、`DURATION-EVIDENCE-01`、`TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。对应代码和结果只放在 `91-telnetlib3-Telnet-5.0.2.zip`；经验只集中于本库。


### 推荐顺序第 92 项：LibVNCServer RFB parser（0.9.15）

- **初始种子数量必须来自只读 manifest，而不是可变 corpus 目录。** libFuzzer 运行和语料合并会新增/改写输入；若事后从 campaign 目录倒推“最初有多少种子”，数字不可靠。此项以 RFB seed manifest 保存 12 个原始输入的文件名与哈希，并在 fuzz 前复制成只读来源；正式语料及后续 merge/replay 分目录。自动框架应保存阶段开始时的 manifest/hash inventory，并阻止 smoke、merge 或 fuzz 输出污染 canonical seeds。扩展 `SEED-MANIFEST-01`、`SEED-FILE-FILTER-01`、`CORPUS-PRESERVE-01` 与 `SMOKE-CORPUS-ISOLATION-01`。
- **目标日志可以限流，但应使用上游提供的控制 API。** RFB parser 测试中错误消息大量刷屏会拖慢并填满 formal log；在 harness 初始化时调用上游 `rfbLogEnable(0)` 后，保留了 sanitizer 与 fuzzer 输出，同时避免无关协议日志。自动框架应把日志策略写成 target adapter 的显式配置，不能用重定向 `/dev/null` 把 sanitizer 错误一并隐藏。扩展 `LOG-CONTROL-01` 与 `EVIDENCE-PROVENANCE-01`。
- **依赖按 fuzz target 的真实链接闭包安装。** 上游完整构建并非本次 parser 基准的必要前提；LibVNCServer 使用上游 `test/fuzz_server.c` 与 libFuzzer/ASan，镜像仅安装该 target 需要的 Clang runtime 和库。框架可以按 target link closure 降低镜像体积，但必须在 build lock 里列明省略的可选组件，并通过干净构建、target smoke 和 sanitizer 检查证明二进制可复现。扩展 `BUILD-TARGET-CLOSURE-01`、`BUILD-LOCK-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `LOG-CONTROL-01`，并扩展 `SEED-MANIFEST-01`、`SEED-FILE-FILTER-01`、`CORPUS-PRESERVE-01`、`SMOKE-CORPUS-ISOLATION-01`、`EVIDENCE-PROVENANCE-01`、`BUILD-TARGET-CLOSURE-01`、`BUILD-LOCK-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些是框架规则输入，不是已实现能力的声明。LibVNCServer profile、12 个种子与正式证据只在 `92-LibVNCServer-RFB-0.9.15.zip`。


### 推荐顺序第 93 项：dnsmasq TFTP server（2.93）

- **一份 UDP testcase 不能超过传输层可发送上限。** AFLNet queue 产生一个 78,272-byte 样本，大于 IPv4 UDP 的 65,507-byte 最大 payload。初版 replay 在 `sendto()` 收到 `EMSGSIZE` 后直接退出，导致剩余输入没有记录。修正后先按长度将其分类为 transport rejection，继续回放余下输入，并分别报告总数、已发送、超限拒绝、其他传输错误、响应错误和服务存活。最终 195/195 输入都有明确分类：194 个发送、1 个超限拒绝、零其他传输错误，目标存活。自动框架不得把本机 socket 的可发送限制误报为 target crash，也不得因单个样本的传输错误中断整个队列。新增 candidate `UDP-DATAGRAM-LIMIT-01`，扩展 `REPLAY-02` 与 `TRIAGE-03`。
- **TFTP replay 必须记录应答 TID 和无响应原因边界。** dnsmasq 的 `--tftp-single-port` 让应答仍来自 69 端口；标准 tftp-hpa 则会选择动态 transfer-ID 端口。通用 helper 必须接受来自动态端口的合法 reply 并记录 peer port，不能只允许回到 69。ACK/DATA/OACK 等孤立数据包可能缺少已建立的 TFTP 传输状态，或按 RFC 1350 使用新的 transfer-ID，因此单包 replay 的 timeout 不应自动归为目标故障；需要保留逐样本结果并用合法 RRQ smoke 证明服务可用。新增 candidate `TFTP-TID-REPLAY-01`，扩展 `BACKEND-PROFILE-01`、`REPLAY-02`、`PROTOCOL-SMOKE-01` 与 `TRIAGE-03`。
- **计时阈值用单调时钟，正式记录同时保留绝对时间。** 墙钟秒数受取整和停止信号清理影响；runner 已采用 `monotonic_ns()` 计算耗时，epoch 只用于关联日志时间。#93 AFLNet 的 `start_time` 到 `last_update` 为 1,796 秒，用户确认足以接受；runner 墙钟区间为 1,797 秒（含 graceful stop）。自动验收应分开记录 fuzzer 活跃区间、wrapper wall interval、停止方式和退出码，并用数值阈值比较，不能把取整差异触发成无意义重跑。扩展 `DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `UDP-DATAGRAM-LIMIT-01` 与 `TFTP-TID-REPLAY-01`，并扩展 `REPLAY-02`、`TRIAGE-03`、`BACKEND-PROFILE-01`、`PROTOCOL-SMOKE-01`、`DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些是给自动基准化框架的判定和证据要求，不表示框架已实现相应能力。dnsmasq 源码、AFLNet adapter、11 个种子、正式结果和 post-run replay 修正只在 `93-dnsmasq-TFTP-2.93.zip`；经验仅汇总在本库。


### 推荐顺序第 94 项：tftp-hpa TFTP server（7.2）

- **裁剪上游构建时仍要执行根目录生成目标。** tftp-hpa 的 `tftpd` 子目录构建需要根目录生成的 `version.h`；profile 直接调用 `make -C tftpd` 时漏掉了这个依赖，导致一次纯构建失败。依据上游顶层 Makefile 在子目录构建前补跑 `make version.h` 后，镜像构建和 parser 单元检查通过。自动框架裁剪子目录依赖闭包时，应先读取上游顶层 target/prerequisite，而不是只根据组件目录单独发起 make。新增 candidate `BUILD-GENERATED-PREREQ-01`，扩展 `BUILD-TARGET-CLOSURE-01` 与 `BUILD-LOCK-01`。
- **同一协议不同 server 的 TFTP TID 端口行为要参数化。** dnsmasq 的单包 profile 可让回复留在 69 端口；tftp-hpa 会为合法 RRQ 选择动态 transfer-ID 端口。通用回放器要记录 responder peer port，并通过目标有效 RRQ smoke 验证 DATA，而不能把端口固定等于 69 当作成功条件。扩展 `TFTP-TID-REPLAY-01`、`BACKEND-PROFILE-01` 与 `PROTOCOL-SMOKE-01`。
- **UDP 回放要对超长项逐个分类并继续。** 本轮 119 个 queue 项中，两个 170,699-byte 和 341,567-byte datagram 超出 IPv4 UDP payload 上限；原 replay helper 因 `EMSGSIZE` 提前退出。更新后全部 119 项均分类：117 个发送、2 个传输层拒绝、目标存活，之后的 smoke 与种子哈希检查均完成。自动框架应把 testcase transport rejection 单独存证并继续剩余样本，不把它统计为目标崩溃。扩展 `UDP-DATAGRAM-LIMIT-01` 与 `REPLAY-02`。
- **正式轮的 variable behavior 要进入诊断证据，不能只留一个总稳定度。** AFLNet 记录 86.58% stability 和 91 个 `variable_behavior` queue link；本轮没有证明其根因。自动框架应保存具体样本 ID/哈希和分层 replay 状态，在根因未查明时报告“未解释的变异行为”，既不自动判作 target bug，也不因无 crash/hang 就隐藏。新增 candidate `AFLNET-VARIABLE-BEHAVIOR-TRIAGE-01`，扩展 `DURATION-EVIDENCE-01`、`TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `BUILD-GENERATED-PREREQ-01` 与 `AFLNET-VARIABLE-BEHAVIOR-TRIAGE-01`，并扩展 `BUILD-TARGET-CLOSURE-01`、`BUILD-LOCK-01`、`TFTP-TID-REPLAY-01`、`BACKEND-PROFILE-01`、`PROTOCOL-SMOKE-01`、`UDP-DATAGRAM-LIMIT-01`、`REPLAY-02`、`DURATION-EVIDENCE-01`、`TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些是给后续自动基准化框架使用的规则和证据要求，不表示框架已实现对应能力。tftp-hpa 源码、AFLNet adapter、11 个种子、正式运行和后处理结果只在 `94-tftp-hpa-TFTP-7.2.zip`；经验仅汇总在本库。

### 推荐顺序第 95 项：UFTPD FTP server（v2.17）

- **TCP 控制命令要按目标实际读取方式发，不要靠粘包省事。** UFTPD 的 FTP 控制路径按一次 `recv` 读取/派发命令；smoke 和 seeds 因而每次单独发送一条 CRLF 命令并等待读取回复。自动框架应先校准目标的 TCP 消息处理方式，使用有效 transcript 区分命令序列问题与 TCP 分片/粘连边界测试。扩展 `TCP-COMMAND-PACING-01` 与 `PROTOCOL-SMOKE-01`。
- **FTP data endpoint 要按一次传输重新协商。** 主动/被动 endpoint 在 LIST、STOR、RETR 等一次传输后不可假设仍有效；后续传输前重新执行 PORT/EPRT 或 PASV/EPSV。seeds 中的 STOR/RETR 序列若复用旧端点会产生 LeakSanitizer/超时前置失败，不应把这类种子构造错误记为正式 fuzz finding。新增 candidate `FTP-DATA-CHANNEL-RESET-01`，扩展 `SEED-COVERAGE-BASIS-01` 与 `PROTOCOL-SMOKE-01`。
- **queue 文件扩展名不一定代表内容格式。** AFLNet 变异文件名保留了原 seed 的 `.raw` 后缀，但内容实际为多个带小端长度前缀的 TCP packet。第一版 replay helper 因按后缀选择 raw transcript 而没生成队列报告。自动框架应以 fuzzer 的 queue 编码契约或显式来源 manifest 解析；对原 seed 与变异输入分别验证 framing，不应单凭后缀推断。新增 candidate `QUEUE-ENCODING-01`，扩展 `SEED-ENCODING-BOUNDARY-01` 与 `REPLAY-02`。
- **辅助 data-channel 设置失败不应丢弃变异控制流。** 35 个变异 PORT/EPRT 地址无法在本地绑定；修正后的回放器把本地 endpoint 错误单独记录后，仍将原始命令交给目标。自动回放应把“无法模拟数据端点”与“样本未发送”分开统计，让目标处理畸形字段，并继续处理余下队列。新增 candidate `REPLAY-FORWARD-MALFORMED-01`，扩展 `REPLAY-02` 与 `TRIAGE-03`。
- **常驻服务的退出时 sanitizer 发现要在独立回放中找。** AFLNet 正式轮 1,800.043 秒，16,045 executions、201 paths、70.30% stability、0.87% AFLNet feedback bitmap、0 in-run unique crash/hang；但对保存队列逐例启动新进程后，19 次退出出现 LeakSanitizer 报告（12 种 stack/size signature），另有一次 SIGPIPE。因而“campaign crash counter 为零”不等于“目标无 sanitizer findings”。框架应把服务是否存活、fuzzer counters、逐例退出码与退出时 sanitizer 日志分开验收；低 stability 也须作为限制保留。新增 candidate `PERSISTENT-SANITIZER-REPLAY-01`，扩展 `REPLAY-01`、`REPLAY-02`、`EXIT-01`、`STABILITY-01` 与 `TRIAGE-03`。
- **停止码只有与实测时长一起看才有意义。** 该轮的外层 `timeout` 返回 124，但单调时钟为 1,800.043 秒，AFLNet stats 的 `start_time` 到 `last_update` 也覆盖目标期限；这是期限停止标记，不是目标异常退出，也不需要重跑。扩展 `DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`，要求同时保留 monotonic elapsed、fuzzer stats、wrapper code 和 stop signal。

本案例新增 candidate `FTP-DATA-CHANNEL-RESET-01`、`QUEUE-ENCODING-01`、`REPLAY-FORWARD-MALFORMED-01` 与 `PERSISTENT-SANITIZER-REPLAY-01`，并扩展 `TCP-COMMAND-PACING-01`、`PROTOCOL-SMOKE-01`、`SEED-COVERAGE-BASIS-01`、`SEED-ENCODING-BOUNDARY-01`、`REPLAY-01`、`REPLAY-02`、`EXIT-01`、`STABILITY-01`、`TRIAGE-03`、`DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些规则是为自动基准化框架提供的判定与证据设计，不表示框架已实现或跨协议验证。UFTPD 源码构建配方、AFLNet patch、8 个 FTP transcript seeds、正式队列、20 个复现输入和清理证据只在 `95-troglobit-UFTPD-FTP-2.17.zip`；经验条目仅集中汇总于本库。


### 推荐顺序第 96 项：AMQP / Apache Qpid Proton C connection-driver（0.41.1）

- **编译成功不代表 sanitizer 目标能启动。** Proton 的 CMake fuzz target 在 Clang/ASan 构建中需要 Clang 版本匹配的 ASan runtime；镜像显式安装 `libclang-rt-18-dev`，并对实际 fuzz binary 做启动检查和种子回放。自动框架应把 compiler driver、版本化 runtime 包和执行期链接检查写入 build lock，不能只以 CMake/链接退出码判定构建完成。新增 candidate `FUZZ-RUNTIME-PACKAGE-01`，扩展 `BUILD-LOCK-01`、`BUILD-TARGET-CLOSURE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **CMake 的 archiver 工具链要与所选编译器显式对齐。** Proton C fuzz target 使用 Clang 插桩，但本次配置将 `CMAKE_C_COMPILER_AR/RANLIB` 与 C++ 对应变量明确指向容器中可用的 `/usr/bin/ar`、`/usr/bin/ranlib`。自动框架应记录并检查 compiler、archiver、ranlib 的实际路径，避免仅根据 `CC=clang` 推断 CMake 一定找到可用的 LLVM binutils。新增 candidate `CMAKE-TOOLCHAIN-COMPONENT-01`，扩展 `BUILD-LOCK-01`。
- **报告的 corpus 数应由目标语料目录实际枚举并独立复放。** 本轮 replay 对 4,521 项正式语料逐个运行，0 失败；coverage counter、输入数和 replay 通过数分开保存。自动框架应把“fuzzer 没报 crash”与“所有保存输入都能复现/回放”拆成独立门禁，并在 replay 结果中落盘实际文件计数。扩展 `REPLAY-02`、`CORPUS-PRESERVE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **清理镜像必须跟在可复核交付之后，并按本次构建的精确 ID 执行。** Qpid ZIP 的 CRC 与 SHA-256 校验后，才删除 `qpid-proton-amqp-benchmark:0.41.1` 对应镜像；随后用精确 ID 查询确认镜像及其容器均不存在。自动框架应把归档校验结果、image ID、删除命令结果和删除后查询结果写进 cleanup evidence，再删空间占用物；不能用全局 prune 替代归属判定。新增 candidate `IMAGE-CLEANUP-01`，扩展 `ARTIFACT-INTEGRITY-01` 与 `CLEANUP-01`。

本案例新增 candidate `FUZZ-RUNTIME-PACKAGE-01`、`CMAKE-TOOLCHAIN-COMPONENT-01` 与 `IMAGE-CLEANUP-01`，并扩展 `BUILD-LOCK-01`、`BUILD-TARGET-CLOSURE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`REPLAY-02`、`CORPUS-PRESERVE-01`、`ARTIFACT-INTEGRITY-01` 与 `CLEANUP-01`。这些是自动基准化框架的经验规则，不表示框架已经实现相应能力。Qpid profile、8 个种子、formal corpus、日志、replay 与 cleanup evidence 只在 `96-Apache-Qpid-Proton-AMQP-0.41.1.zip`；经验条目只集中于本库。

### 推荐顺序第 97 项：CoAP / aiocoap `Message.decode` parser（0.4.17）

- **协议拒绝异常要按目标语义精确分类。** 第一次短预检遇到 `UnicodeDecodeError`：aiocoap 将文本选项中的非法 UTF-8 作为内建解码异常抛出，而其他 malformed CoAP 输入使用 `aiocoap.error.Error`。最终 target 只处理这两类已验证的输入拒绝，其他异常继续 fail-fast。自动框架应从目标文档和复放证据建立 allowlist，并记录异常类型与命中次数；不能以 `except Exception` 把潜在缺陷吞掉。扩展 `TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **容器内存上限与 libFuzzer 自身 RSS 门槛是两个独立设置。** 4 GiB cgroup 下，Atheris/libFuzzer 默认 2,048 MiB watchdog 在 1,130.862 秒触发；OOM artifact 和 133 项当轮语料独立复放均未发现 parser 异常。显式提高为 `-rss_limit_mb=3500` 后，1,817 engine seconds 完成，峰值 RSS 2,061 MiB。自动框架要同时保存 cgroup、swap 与 fuzzer RSS 配置/峰值；应根据宿主机可用内存设置有余量的 fuzzer 阈值，不能把内部 watchdog 停止误标为目标 OOM，也不能简单无限关闭内存保护。新增 candidate `ATHERIS-RSS-LIMIT-01`，扩展 `BUILD-LOCK-01`、`DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **slow-unit 先保留并定时复放，再判定是否为稳定慢路径。** 正式日志产生4个 slow-unit，观察到单次10、21、27、50秒；每个文件在独立容器中以5秒/输入限时重复5次，20次都成功，最大实测0.000126秒。原慢时延未在复放中重现，因此记录为未复现候选，不报告为确认缺陷，也不把环境原因说成已证明。自动验收应保存 slow-unit 文件、首次时延、重复次数、每次耗时、timeout 与最终分类，并将慢路径候选与 crash/OOM 分开。新增 candidate `SLOW-UNIT-REPLAY-01`，扩展 `TRIAGE-03`、`REPLAY-02` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **大语料复放可避免每个输入重启解释器，但仍要给每项设限。** 旧的逐文件子进程方式复放99项用时174.162秒；单解释器加载一次 target、逐输入调用并用 `SIGALRM` 限时后，121项正式语料复放约0.027秒。自动框架可为进程内 parser 采用此模式以避免启动开销，同时记录它复用相同进程状态的限制、异常和单项 timeout；若目标依赖进程隔离或会跨输入累积状态，应改用独立进程模式。扩展 `REPLAY-02` 与 `CORPUS-PRESERVE-01`。
- **诊断轮和匿名构建镜像应随正式交付一起留证。** 本项将输入解码异常预检、会话中断轮、默认 RSS 限制失败轮、最终成功轮、源/wheel 摘要和最终重放统一封装。最终 ZIP CRC/SHA 复核后，按 workdir/entrypoint 与历史确认并精确删除4个 aiocoap 镜像 ID及2个退出容器。自动框架应把未计入的诊断轮明确标注、保留在交付包内；将交付校验、对象归属证据、删除后不存在检查绑定到清理记录，不做全局 prune。扩展 `PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。

本案例新增 candidate `ATHERIS-RSS-LIMIT-01` 与 `SLOW-UNIT-REPLAY-01`，并扩展 `TRIAGE-03`、`NATIVE-FUZZ-ACCEPTANCE-01`、`BUILD-LOCK-01`、`DURATION-EVIDENCE-01`、`REPLAY-02`、`CORPUS-PRESERVE-01`、`PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。这些是供自动基准化框架采用的触发条件、判定与证据经验，不表示框架代码已实现或跨实现验证。aiocoap profile、8 个种子、正式语料、slow-unit 复放和失败诊断轮只在 `97-aiocoap-CoAP-0.4.17.zip`；经验只集中于本库。


### 推荐顺序第 98 项：CoAP / Eclipse Californium UDP parser（3.14.0）

- **先确定 fuzz target 的真实协议边界，再选择验收项。** 本项用 Jazzer 在进程内调用 `UdpDataParser.parseMessage(byte[])`，测的是 UDP CoAP datagram parser；没有启动 client/server、socket、DTLS 或 CoAP-over-TCP/TLS。自动框架应从 harness 和实际调用链归类为原生 parser，并将不属于目标的 listener/readiness、AFLNet 网络回放标为不适用，而不是把这些指标填成零。扩展 `BACKEND-PROFILE-01`、`SCOPE-01` 与 `METRICS-SOURCE-01`。
- **预期输入拒绝要按精确类型和输入条件分类，未知异常继续 fail-fast。** 本轮明确复现了 Code=0 带 payload、Block1/Block2 声明长度小于实际 payload 两种 parser rejection；分类器只接纳这两种已验证形态，其他 unchecked exception 仍让 target 失败。自动框架应保存原样输入、重复复放次数、分类器条件与命中数，禁止用宽泛 `catch` 掩盖异常。扩展 `TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **正式镜像的实际来源要与可移植构建配方分开记录。** Ubuntu 软件包下载在当前环境卡住，正式 image 是从相同目标版本的已构建 base image 增量构建；包内保留精确 source、依赖、target class 和 image hashes，并明确 portable Dockerfile 仍需在稳定网络中 clean-room 验证。自动框架不得把“配方文件存在”写成“从头干净重建已通过”；应分别报告正式执行镜像来源和独立重建状态。扩展 `BUILD-LOCK-01`、`SOURCE-LOCK-01` 与 `EVIDENCE-PROVENANCE-01`。

本案例扩展 `BACKEND-PROFILE-01`、`SCOPE-01`、`METRICS-SOURCE-01`、`TRIAGE-03`、`NATIVE-FUZZ-ACCEPTANCE-01`、`BUILD-LOCK-01`、`SOURCE-LOCK-01` 与 `EVIDENCE-PROVENANCE-01`。这是供自动基准化框架使用的目标选择、异常分类和构建来源规则，不表示框架已实现这些能力。实现、种子和完整验收只在 `98-Eclipse-Californium-CoAP-3.14.0.zip`。


### 推荐顺序第 99 项：CoAP / libcoap UDP PDU parser（4.3.5）

- **插桩必须覆盖实际 parser 库，而不只是 fuzz harness。** 首次构建虽启用了 libFuzzer，却没有把 sanitizer coverage 插桩传进 libcoap 共享库，无法产生目标 parser 覆盖。修正后用 `-fsanitize=fuzzer-no-link,address,undefined` 编译库，链接 harness 时使用 `-fsanitize=fuzzer,address,undefined`；再用共享库 coverage symbols 检查和 60 秒预检的非零反馈共同确认实际插桩。正式 1,801 秒轮完成 15,530,863 次执行、`cov=546`、`ft=2122`、4,954 new units、峰值 506 MiB、exit 0。自动框架应检查依赖库的动态 coverage symbols 并在短轮观察反馈变化，不能仅检查 harness 的编译参数或 ELF symbol。新增 candidate `FUZZER-DEPENDENCY-INSTRUMENTATION-01`，扩展 `BUILD-LOCK-01`、`METRICS-SOURCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **目标诊断日志可能比语料增长得快几个数量级。** libcoap 对畸形 PDU 在 stderr 产生高频 warning，正式日志迅速膨胀到十几 GB 的 apparent size，而有效 corpus 仍只有数 MB。为防止磁盘耗尽，本轮保留语料不动，受控截断高频日志，并另行保存最终 2 MiB 尾部和精确 final stats；完整日志因此不再可用。自动框架应把 target stderr 与 fuzzer metrics 分离，优先做限速/轮转，持续采集结构化最终计数；若被迫截断，应记录丢弃策略和范围，不能把删掉的日志说成完整证据。新增 candidate `LOG-VOLUME-CONTROL-01`，扩展 `DURATION-EVIDENCE-01`、`EVIDENCE-PROVENANCE-01` 与 `ARTIFACT-INTEGRITY-01`。
- **离线 datagram parser 的 replay 边界要与网络 queue replay 分开。** 8/8 初始种子通过；686 个最终 corpus 输入全部回放且无失败，0 个 crash artifact。该入口直接解析 UDP CoAP PDU，没有外部网络；这些回放验证的是 parser 对固定输入可重现，不是客户端/服务端状态机或网络互操作。报告还须把 libFuzzer `cov/ft` 标成反馈计数，不能写成源码行覆盖。扩展 `BACKEND-PROFILE-01`、`REPLAY-02`、`SCOPE-01` 与 `METRICS-SOURCE-01`。
- **清理也要纳入最终包哈希的生命周期。** 正式包初次 CRC/SHA 验证后才按精确 ID 删除 formal/preflight/失败诊断容器及专用、匿名失败镜像；新增 cleanup evidence 后又重新压包、CRC 测试并校验 SHA sidecar。自动框架应把“清理前的包验证”和“写入清理记录后的最终包验证”设置为两个独立门槛，并逐 ID 核对，不使用全局 prune。扩展 `PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。

本案例新增 candidate `FUZZER-DEPENDENCY-INSTRUMENTATION-01`、`LOG-VOLUME-CONTROL-01`，并扩展 `BUILD-LOCK-01`、`METRICS-SOURCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`DURATION-EVIDENCE-01`、`EVIDENCE-PROVENANCE-01`、`ARTIFACT-INTEGRITY-01`、`BACKEND-PROFILE-01`、`REPLAY-02`、`SCOPE-01`、`PACK-03`、`CLEANUP-01` 与 `CLEANUP-UNTAGGED-01`。这些是供自动化框架判断、验收和留证的经验输入，不表示框架代码已实现或跨协议验证。libcoap profile、8 个 CoAP seeds、目标库、formal run、回放与日志保留说明只在 `99-libcoap-CoAP-4.3.5.zip`；经验仅汇总于本中央经验库。


### 推荐顺序第 100 项：DHCPv4 / dnsmasq server（2.93）

- **启动权限要表达为 profile 能力，root 身份不能代替 Linux capability。** dnsmasq 在容器以 root 运行仍会因缺少 `NET_ADMIN` 提前退出；该诊断被保留，正式配置仅向 `--network none` 容器添加 `NET_ADMIN`，loopback smoke 随后收到 DHCPACK。自动框架应把每个目标所需的 capability 与运行 UID 分开建模，并验证该 capability 仅作用在无外网的 namespace；不应默认放开全部 capabilities 或把启动失败误判成 parser crash。新增 candidate `CONTAINER-CAPABILITY-01`，扩展 `BACKEND-PROFILE-01`、`PROTOCOL-SMOKE-01` 与 `EVIDENCE-PROVENANCE-01`。
- **DHCP seeds 可用标准 BOOTP 字段和选项构造，再通过有效交互验证烟测。** 本轮 10 个可复现输入按 RFC 2131 固定字段、option 53 类型和 TLV 边界生成，覆盖 Discover、Selecting Request、Inform、Release、Decline、option overload、截断选项、缺 magic cookie 与短 BOOTP。预检使用 DHCPINFORM 并断言 live server 返回 DHCPACK，而不是仅检查 UDP listener。自动框架应保存每类种子的协议依据、生成器版本、哈希和至少一个有效请求/响应烟测。扩展 `SEED-COVERAGE-BASIS-01`、`SEED-DETERMINISM-01`、`SEED-MANIFEST-01` 与 `PROTOCOL-SMOKE-01`。
- **UDP queue replay 要明确区分未发送、无响应和目标崩溃。** 正式轮的 154 项全部得到记录：152 个在 IPv4 UDP payload 上限内并已发送，2 个超长样本在传输层以明确分类拒绝，0 transport error；其中 22 项收到回复、130 项在等待窗内无回复，目标对全部输入仍存活。AFLNet 报告 0 crash/hang。自动验收要逐项核对 `all_inputs_accounted`，单独统计 UDP 过长、timeout、response 与 server survival；回复 timeout 不能被写成服务崩溃。新增 candidate `UDP-OVERSIZE-REPLAY-01`，扩展 `REPLAY-02`、`TRIAGE-03` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **同一 daemon 不同协议 profile 必须分开计数、适配和封包。** #93 是 dnsmasq TFTP；#100 是 dnsmasq DHCPv4，虽然同为 2.93、UDP 且共用进程，但端口、状态提取、种子与 smoke 全不同。自动框架的身份键应至少包含 implementation/version/protocol/profile，而不能只按二进制或项目名合并结果。扩展 `TARGET-PROFILE-01`、`SEED-MANIFEST-01`、`SCOPE-01` 与 `PACK-03`。

本案例新增 candidate `CONTAINER-CAPABILITY-01`、`UDP-OVERSIZE-REPLAY-01`，并扩展 `BACKEND-PROFILE-01`、`PROTOCOL-SMOKE-01`、`EVIDENCE-PROVENANCE-01`、`SEED-COVERAGE-BASIS-01`、`SEED-DETERMINISM-01`、`SEED-MANIFEST-01`、`REPLAY-02`、`TRIAGE-03`、`NATIVE-FUZZ-ACCEPTANCE-01`、`TARGET-PROFILE-01`、`SCOPE-01` 与 `PACK-03`。这些经验用于未来自动化框架的 profile、种子和 replay 判定，不表示框架已实现对应功能。dnsmasq DHCPv4 seed、adapter、正式与诊断结果只在 `100-dnsmasq-DHCPv4-2.93.zip`；经验仅集中维护于本中央库。


### 推荐顺序第 101 项：Redis/RESP / Dragonfly v2.1

- **构建版本必须一路核对到运行时标识。** 本轮按官方 v2.1 release tag 和 commit 构建；Dragonfly 的 `ENABLE_GIT_VERSION` 默认可生成 `df-dev-0000000` 标识，所以 profile 显式开启 Git 版本信息，并在最终二进制中断言 `df-v2.1`。自动框架应把上游 tag、commit、构建选项、构建锁和运行时版本断言关联为一条证据链；只有 Docker tag 或源码目录名不能证明运行目标身份。扩展 `BUILD-LOCK-01`、`RUNTIME-VERSION-01`。
- **同一源码可能有不同运行入口，smoke 与 fuzz 入口要分别声明。** Dragonfly 上游 `USE_AFL` adapter 会在一次输入后退出，直接拿它做常规长驻 server smoke 会得到错误结论；本 profile 保留上游 AFL adapter 作为唯一 fuzz target，另用同源码构建的普通 server entrypoint 验证 PING、SET/GET 和 RESP3 HELLO。自动框架应允许 profile 声明用途不同的 target binary，并验证 fuzz/replay 使用插桩入口、协议 smoke 使用真实服务入口，不能把两者悄悄替换或混报。新增 candidate `ADAPTER-ENTRYPOINT-01`，扩展 `PROTOCOL-SMOKE-01`、`SCOPE-01`、`BUILD-LOCK-01`。
- **续跑的有效时长要按引擎日志和最终统计对账，不能把快照重复相加。** 本轮同一 AFL 输出目录分四段续跑，四份 log 报告 481、970、252、120 秒，合计 1,823 秒，与最终 `fuzzer_stats.run_time` 相符；每次 `-i -` 恢复还要重新校准保存的 queue，墙钟会明显长于 fuzz elapsed。自动框架应为每段保存启动参数、最终 Statistics 行、前后 stats 快照、resume 状态和墙钟区间；只累计彼此独立的引擎段落，并用最终 run_time 交叉核验。恢复校准时间不应冒充变异时长，外层 deadline 也需为重校准和正常收尾留余量。新增 candidate `AFL-RESUME-TIMER-01`、`AFL-RESUME-STAT-01`，扩展 `DURATION-EVIDENCE-01`、`CAMPAIGN-TIMER-01`、`EVIDENCE-PROVENANCE-01`。
- **达到时长且没有 crash，仍不能掩盖严重反馈不稳定。** 最终队列 502 项全部被 AFL 标记为 variable，stability 为 39.21%，`cycles_done=0`；尽管无保存 crash/hang、502/502 replay 和协议 smoke 通过，本项仍只能称为探索性基线，不能用于稳定覆盖比较。框架应独立保留 stability、variable paths、cycle、反馈类型与 replay 结果；低于 profile 阈值时转 `unstable`/`needs_review`，并让报告说明“原因未确定”，不从现象猜根因。扩展 `STABILITY-01`、`STABILITY-02`、`AFLNET-STABILITY-GATE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `ADAPTER-ENTRYPOINT-01`、`AFL-RESUME-TIMER-01`、`AFL-RESUME-STAT-01`，并扩展 `BUILD-LOCK-01`、`RUNTIME-VERSION-01`、`PROTOCOL-SMOKE-01`、`SCOPE-01`、`DURATION-EVIDENCE-01`、`CAMPAIGN-TIMER-01`、`EVIDENCE-PROVENANCE-01`、`STABILITY-01`、`STABILITY-02`、`AFLNET-STABILITY-GATE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些是为自动基准化框架提供的身份判定、续跑计时和不稳定结果分流经验，不表示框架功能已实现或已跨实现验证。Dragonfly 源码锁、适配 profile、种子和运行证据只在 `101-Dragonfly-RESP-v2.1.zip`；经验只集中维护于本中央库。


### 推荐顺序第 102 项：Redis/RESP / Microsoft Garnet v2.2.13

- **正式计时必须锚定“开始变异”事件，而不是把进程启动当作有效 fuzz 时长。** Garnet 运行器先做目标校准和种子回放，再进入 AFLNet state-aware `-n -E` 循环；本次两者相差约 187 秒。AFLNet 在该循环不输出常规 queue-cycle 文本，因此 profile 给实际首次 `fuzz_one` 加了可检测的 marker，wrapper 使用单调时钟，从 marker 起累计 1,800 秒，并在日志中同时记录总墙钟、停机原因和退出码。自动框架必须把 `startup/calibration`、`mutation`、`replay` 分成阶段，保存各自起止和正式计时锚点；不能用 `fuzzer_stats.start_time` 或 `run-start-utc` 直接冒充有效 fuzz 时长。新增 candidate `CAMPAIGN-TIMER-ANCHOR-01`，扩展 `CAMPAIGN-TIMER-01`、`DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **AFLNet dumb mode 的目标清理要等父进程回收，而不能忙轮询 PID 是否存在。** AFLNet `-n -K` 退出目标后，子进程在父进程 `waitpid()` 前会以 zombie 状态保留；旧循环用 `kill(pid, 0)` 忙等 ESRCH，导致父进程永远到不了已有的回收逻辑。适配补丁移除该循环后，短时计时预检和正式轮都能干净退出。框架应把 fuzzer 模式与目标终止策略作为联合配置，检测僵尸回收/退出码，并在正式轮前以短时实际进程验证，不应只做脚本语法检查。新增 candidate `DUMB-MODE-CHILD-REAP-01`，扩展 `BACKEND-PROFILE-01`、`PROCESS-RESET-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **无响应候选要和服务进程崩溃分开。** AFLNet 记下 43 个 hang 候选；按完整 6 秒窗口在新进程中逐个复放后，43 个均未收到响应，但 Garnet 进程 43/43 仍存活。40 个首个请求不能解析成完整 RESP 帧，另外 3 个是 response-shaped 或格式错误数据。完整 134 个队列样本复放也没有目标进程退出：25 项在 6 秒内无响应，29 项遇到连接关闭/重置。自动框架应保存每个样本的请求帧边界、等待窗、目标存活状态和连接结果；`timeout`/`EOF`/`reset` 是传输或协议现象，不能直接计成 crash 或已证实的漏洞。新增 candidate `AFLNET-NORESPONSE-TRIAGE-01`，扩展 `REPLAY-02`、`TRIAGE-03`、`PROCESS-RESET-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **回放等待时间应不短于正式 fuzzer 的单样本超时。** 首轮通用队列回放使用 1.5 秒接收窗口，短于 AFLNet 的 5 秒 testcase timeout；随后使用 6 秒窗口重放全部 134 项，才将 25 个无响应样本作为“6 秒仍无响应”记录。自动框架应从 campaign 参数继承 replay deadline，或者明确采用更长的诊断窗口，并在 summary 中保存 timeout 值；不同超时下的结果应并列保留，不能把短窗口漏答写成服务卡死。新增 candidate `REPLAY-TIMEOUT-ALIGN-01`，扩展 `REPLAY-02`、`TRIAGE-03` 与 `EVIDENCE-PROVENANCE-01`。
- **RESP seeds 要区分可解析请求、畸形边界和只适用于响应的类型。** 17 个固定种子由生成器构造，覆盖 RESP2/3、常用命令、inline 与截断输入；正式 AFLNet 输入目录只收哈希核验的 `.raw` 文件，不混入 README/manifest。回放验证显示，某些完整编码的 RESP server reply 类型并不是客户端命令，某些截断请求则合理地收不到 reply。框架应为每个 seed 保存生成依据、预期角色、格式边界、hash 和有效协议 smoke，而不是只按字节数或“看起来像 RESP”判断有效种子。扩展 `SEED-COVERAGE-BASIS-01`、`SEED-DETERMINISM-01`、`SEED-MANIFEST-01` 与 `SEED-FILE-FILTER-01`。
- **黑盒响应状态计数不能伪称目标源码覆盖。** Garnet 没有 AFL instrumentation；本次使用响应状态新路径，`bitmap_cvg=0%` 不代表源代码覆盖，`paths_total` 和 stability 也只是 fuzzer feedback 统计。框架应在 target/profile 层绑定 metric provenance，并让报告按“source coverage / response-state paths / engine bitmap”分栏；未插桩目标不应展示源码覆盖率百分比。扩展 `METRICS-SOURCE-01`、`BACKEND-PROFILE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **预检通过必须同时证明输入确实被消费、队列有结果、fuzzer 正常退出。** Garnet 的早期诊断曾因使用目标不支持的 CLI 选项和未检查空队列而产生错误的“通过”信号；最终门禁要求前置 smoke 和种子校验成功、队列非空且有新状态、计时 marker 到达、返回码为 0。自动框架应把命令行能力探测、最小执行数、队列样本数和退出码设为硬门槛，任何单项缺失都转 `preflight_failed`，不要靠空目录或旧结果通过。新增 candidate `PREFLIGHT-OUTPUT-GATE-01`，扩展 `CLI-CAPABILITY-01`、`PREFLIGHT-01`、`QUEUE-NONEMPTY-01` 与 `EVIDENCE-PROVENANCE-01`。

本案例新增 candidate `CAMPAIGN-TIMER-ANCHOR-01`、`DUMB-MODE-CHILD-REAP-01`、`AFLNET-NORESPONSE-TRIAGE-01`、`REPLAY-TIMEOUT-ALIGN-01` 与 `PREFLIGHT-OUTPUT-GATE-01`，并扩展 `CAMPAIGN-TIMER-01`、`DURATION-EVIDENCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`BACKEND-PROFILE-01`、`PROCESS-RESET-01`、`REPLAY-02`、`TRIAGE-03`、`EVIDENCE-PROVENANCE-01`、`SEED-COVERAGE-BASIS-01`、`SEED-DETERMINISM-01`、`SEED-MANIFEST-01`、`SEED-FILE-FILTER-01`、`METRICS-SOURCE-01`、`CLI-CAPABILITY-01`、`PREFLIGHT-01` 与 `QUEUE-NONEMPTY-01`。这些经验用于未来自动化框架的计时、隔离、分类和门禁设计，不表示相应能力已实现或已跨协议验证。Garnet 的源码锁、profile、17 个种子和运行证据只在 `102-Garnet-RESP-v2.2.13.zip`；经验仅汇总在本中央库。
### 推荐顺序第 103 项：Redis/RESP / KeyDB v6.3.4

- **依赖修复要区分头文件依赖与最终链接依赖。** KeyDB 首次构建分别暴露了 Graphviz 开发包命名差异和缺少 `-lz` 的链接依赖；映射到 Ubuntu 的 `libgraphviz-dev`、`zlib1g-dev` 与 runtime `zlib1g` 后，目标和 AFLNet 均成功链接。把依赖安装拆层还保留了前面 apt 层的缓存，使后续构建迭代只重跑新增层。自动框架应收集 configure/compiler/linker 错误，区分 build-time 与 runtime shared library，并保存最终包版本和 `ldd` 锁；单纯补装后不能把未复验的构建标为通过。新增 candidate `BUILD-LINK-DEPENDENCY-01`，扩展 `BUILD-LOCK-01`、`RUNTIME-DEPENDENCY-01`。
- **状态反馈下的 hang 候选必须用真实目标进程复核。** AFLNet 保存 29 个 hang candidates；对每个样本启动全新的 KeyDB 进程并等待 6 秒后，29 个都没有收到响应，但进程 29/29 存活、会话错误为 0。框架应将“fuzzer hang 候选”“响应 timeout/EOF”“目标进程存活/退出”分字段记录；无响应不能自动变成 confirmed crash 或漏洞。扩展 `AFLNET-NORESPONSE-TRIAGE-01`、`REPLAY-02`、`TRIAGE-03` 与 `PROCESS-RESET-01`。
- **长批量后处理脚本要先做一例端到端试跑。** 首次 hang-triage helper 成功复放 29 项，却在汇总阶段因未导入 replay timeout 常量而失败；静态 `py_compile` 没有发现这个运行时名称错误。修正后再次完整复放才产生有效 JSON。自动框架应在正式 campaign 前对每个 post-run helper 做至少一例真实输入的端到端校验，并检查机器可读 summary 已生成、计数与输入数相符；不得因逐样本日志存在就把失败的批量后处理判为成功。新增 candidate `POSTRUN-HELPER-SMOKE-01`，扩展 `PREFLIGHT-OUTPUT-GATE-01`、`REPLAY-02`、`TRIAGE-03` 与 `EVIDENCE-PROVENANCE-01`。
- **有效 fuzz 时长应记录 marker、wrapper 和外层单调时钟三类边界。** KeyDB 正式轮以 patched AFLNet 的 `AFLNET_MUTATION_START` marker 计满 1,800.085 秒；wrapper 报告 1,987.885 秒，外层单调计时报告 1,987.924 秒，两者均包含校准/启动和结束开销，且边界相差 0.039 秒。自动验收应指定唯一的 mutation-duration 来源，同时保留外围 wall-time 与退出状态作交叉证据；不能把容器启动时间当作有效 fuzz 时间。扩展 `CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01`、`EVIDENCE-PROVENANCE-01`。
- **“无 crash”与低执行速率都要连同反馈类型报告。** 本轮 709 executions、0.42 exec/s、60 response-state paths、0 AFLNet crash；这是 fresh-process Redis RESP 的黑盒状态反馈，`bitmap_cvg=0%` 并不是 KeyDB source coverage，29 hang candidates 也不能忽略。自动报告应并列列出 campaign time、exec rate、paths、crash/hang counters、replay classification 和 metric provenance，避免只给一个“通过”状态。扩展 `METRICS-SOURCE-01`、`NATIVE-FUZZ-ACCEPTANCE-01` 与 `TRIAGE-03`。

本案例新增 candidate `BUILD-LINK-DEPENDENCY-01`、`POSTRUN-HELPER-SMOKE-01`，并扩展 `BUILD-LOCK-01`、`RUNTIME-DEPENDENCY-01`、`AFLNET-NORESPONSE-TRIAGE-01`、`REPLAY-02`、`TRIAGE-03`、`PROCESS-RESET-01`、`PREFLIGHT-OUTPUT-GATE-01`、`EVIDENCE-PROVENANCE-01`、`CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01`、`METRICS-SOURCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些条目为自动基准化框架提供依赖识别、后处理验证、计时和异常分类规则，不表示功能已落入框架代码或已跨协议验证。KeyDB profile、种子、adapter、正式运行和复放材料只在 `103-KeyDB-RESP-v6.3.4.zip`；经验条目仅集中于本中央库。


### 推荐顺序第 104 项：Redis/RESP / Valkey 9.1.3

- **空候选集是有效的分类结果，不等于 triage 失败。** 首次 30 秒预检完成了 mutation，AFLNet 退出码为 0，回放 44 个样本后没有 hang candidate，也没有 triage session error；但 helper 把 `candidate_count == 0` 当作失败，让总脚本以 24 退出，导致验收被中断。修复后，空候选且零会话错误会生成合法 summary 并通过，随后完整预检也完成了后置 smoke 和种子校验。自动化框架应将“输入为空”“分类结果为空”“后处理异常”拆成独立字段；空集只有在逐项处理无遗漏、session_errors 为 0、机器可读 summary 已写出时才算成功。不得因为 0 条 candidate 自动报错，也不得用旧的零字节/空目录输出伪装成功。新增 candidate `EMPTY-TRIAGE-RESULT-01`，扩展 `TRIAGE-03`、`PREFLIGHT-OUTPUT-GATE-01`、`POSTRUN-HELPER-SMOKE-01` 与 `EVIDENCE-PROVENANCE-01`。
- **目标标识、输出目录与报告编号要在启动前交叉校验。** 预检发现运行器默认结果目录仍带着前一项 `103` 编号；在构建和正式轮前纠正为 `104`，避免证据落入错误协议。自动框架应从唯一 profile ID 派生镜像标签、run name、输出目录、manifest 与报告中的 recommendation ID，并在启动时相互断言；若编号或协议实现不一致就阻断，而非等到 ZIP 阶段再人工猜测。新增 candidate `PROFILE-IDENTITY-CONSISTENCY-01`，扩展 `TARGET-PROFILE-01`、`BUILD-LOCK-01`、`EVIDENCE-PROVENANCE-01` 与 `PACK-03`。
- **response-state hang 候选仍须和目标退出分开判定。** 正式轮记录 60 个候选；每个都在新 Valkey 进程中用 6 秒响应窗复放，59 个窗口内无响应、1 个收到响应，60 个进程均存活且 0 session error。报告只把 59 个归为 `no_response_within_replay_timeout`，不能据此写成 crash、目标 hang 或已证实漏洞。自动框架应保留候选身份、原始输入、发送状态、响应事件、等待窗、进程存活和测试会话错误，并从正式运行参数继承或明确声明复放超时。扩展 `AFLNET-NORESPONSE-TRIAGE-01`、`REPLAY-02`、`TRIAGE-03`、`PROCESS-RESET-01` 与 `EVIDENCE-PROVENANCE-01`。
- **计时报告需要同时保留 mutation 时长和完整墙钟边界。** 本轮从 patched AFLNet 的 `AFLNET_MUTATION_START` marker 起计 1,800.160 秒；wrapper 墙钟为 1,986.468 秒，外层 monotonic 区间为 1,986.507 秒。前者是有效变异时长，后两者包含启动校准和收尾，并用于边界交叉检查。自动框架应把阶段 timer 锚点和完整 run wall time 分开存档，且验证外层停止原因、engine 退出码和预期时长相符。扩展 `CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01`、`EVIDENCE-PROVENANCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `EMPTY-TRIAGE-RESULT-01`、`PROFILE-IDENTITY-CONSISTENCY-01`，并扩展 `TRIAGE-03`、`PREFLIGHT-OUTPUT-GATE-01`、`POSTRUN-HELPER-SMOKE-01`、`TARGET-PROFILE-01`、`BUILD-LOCK-01`、`PACK-03`、`AFLNET-NORESPONSE-TRIAGE-01`、`REPLAY-02`、`PROCESS-RESET-01`、`EVIDENCE-PROVENANCE-01`、`CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些经验为未来自动化框架提供空结果建模、profile 一致性、response-state triage 和阶段计时规则，不表示框架代码已实现或已跨实现验证。Valkey profile、17 个 RESP seeds、正式/预检及回放日志只在 `104-Valkey-RESP-9.1.3.zip`；经验仅集中在本中央库。


### 推荐顺序第 105 项：Memcached binary KV / Couchbase Server 8.0.3

- **服务进程和 fuzzer 子进程要分开描述。** Couchbase 是多服务进程数据库；正式轮中的 `/bin/sleep` 是 AFLNet `-K` 所需的生命周期占位目标，真正被测服务是同一隔离 network namespace 中长期运行的 Couchbase 容器。自动框架应把 `target_service_lifecycle` 与 `fuzzer_child_lifecycle` 分成独立 profile 字段，检查 socket 实际连到哪个服务，并禁止仅因占位 child 退出/重启就宣称目标进程已重置。新增 candidate `SERVICE-AND-FUZZER-LIFECYCLE-01`，扩展 `BACKEND-PROFILE-01`、`TARGET-PROFILE-01`、`PROCESS-RESET-01` 与 `EVIDENCE-PROVENANCE-01`。
- **服务状态清理应调用目标支持的管理接口，并独立验证它确实重置了数据。** Couchbase Server 8.0 不支持旧版 Memcached binary FLUSH；profile 改为用认证后的 Couchbase REST bucket-flush endpoint 清空 ephemeral bucket，且 smoke 通过写入、删除、flush 后 GET missing key 证明 reset 语义。正式轮 420 次 reset 全成功，但 p95 4.601 秒、最长 43.446 秒，显示慢 reset 会显著压低执行速率。自动框架应记录 reset hook 类型、认证依赖、状态前后断言、每次延迟和上限；不得仅因 hook 返回 0 推断状态清空有效。新增 candidate `STATE-RESET-SEMANTIC-CHECK-01`，扩展 `RESET-HOOK-01`、`PROCESS-RESET-01`、`PROTOCOL-SMOKE-01` 与 `CAMPAIGN-TIMER-01`。
- **二进制 protocol seeds 要依据 framing 规则构造并逐字段检查。** 该 profile 的种子按 24-byte big-endian header 构建，校验 key length、extras length 与 body length 一致，再以 SASL PLAIN、bucket selection 和常用 KV 操作串成 session；种子是确定性协议输入，不是抓包。APPEND 没有 extras，TOUCH 有四字节 expiration extras，这类命令级差异不能只靠通用模板填充。自动框架应为每种 opcode 声明字段约束、种子意图与 hash，并用真实目标 smoke 验证有效序列。扩展 `SEED-COVERAGE-BASIS-01`、`SEED-VALIDATION-01`、`SEED-DETERMINISM-01` 与 `PROTOCOL-SMOKE-01`。
- **计时器停止和后处理要分别对账。** AFLNet 的 reset hook 通过 `system()` 调用，单次 SIGINT 可能在其子命令期间被忽略。本轮 wrapper 在首个 stop request 固定变异截止时间后，每 250 ms 重试 SIGINT，最终精确得到 1,800.249 秒 mutation time，AFLNet exit 0；420 reset 均低于 90 秒 testcase timeout。自动框架应按 mutation marker 开始计时，单独记录 shutdown 和完整墙钟，并对 cleanup 阶段信号重试设有限时/最大次数。不得把 shutdown 延迟算入 fuzz 时长，也不得只看外层退出码。新增 candidate `INTERRUPT-DURING-SYSTEM-HOOK-01`，扩展 `CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01` 与 `PROCESS-RESET-01`。
- **回放的协议错误、连接结束和目标崩溃是不同结果。** 144 个 queue/response-state 样本全部有结果，559 requests、2,257 responses；250 个是非零 Memcached status，72 项有 EOF/timeout（61 EOF、11 timeout），而 Couchbase 对 144 项均存活。AFLNet formal counters 为零 crash/hang，但 `cycles_done=0`；反馈 stability 100% 且 bitmap 0% 不能当源码覆盖或完整遍历。自动门禁应逐项保存 requests sent、protocol status、EOF、timeout、target alive、engine crash/hang 与 cycles/stability，保留低执行数及 reset 长尾作为质量限制。扩展 `REPLAY-02`、`TRIAGE-03`、`METRICS-SOURCE-01`、`STABILITY-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `SERVICE-AND-FUZZER-LIFECYCLE-01`、`STATE-RESET-SEMANTIC-CHECK-01` 与 `INTERRUPT-DURING-SYSTEM-HOOK-01`，并扩展 `BACKEND-PROFILE-01`、`TARGET-PROFILE-01`、`PROCESS-RESET-01`、`EVIDENCE-PROVENANCE-01`、`RESET-HOOK-01`、`PROTOCOL-SMOKE-01`、`CAMPAIGN-TIMER-01`、`SEED-COVERAGE-BASIS-01`、`SEED-VALIDATION-01`、`SEED-DETERMINISM-01`、`CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01`、`REPLAY-02`、`TRIAGE-03`、`METRICS-SOURCE-01`、`STABILITY-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些规则供未来自动基准化框架参考，不表示框架已实现或跨实现验证。Couchbase profile、五个 Memcached binary seeds、正式/预检结果与逐项 replay 只在 `105-Couchbase-Memcached-8.0.3.zip`；经验仅集中维护于本库。


### 推荐顺序第 106 项：Memcached ASCII / Dragonfly v2.1

- **服务启动监听与被测协议监听必须分开建模。** Dragonfly v2.1 在 `--port=0` 时关闭 TCP listeners，启动 Memcached listener 需要本地 RESP listener 同时启用；基准把二者都绑定 loopback，并仅将 AFL 输入指向 Memcached TCP/11211、网络设为 `none`。自动 profile 应分别声明 `bootstrap_listener` 与 `fuzz_listener`，并检查实际 fuzz port，避免服务启动要求把另一个协议误纳入测试范围。
- **Memcached ASCII 种子按命令字段和字节长度构造。** storage 命令的 `bytes` 只计算 value 字节，不包括 header 或结束 CRLF；完整 seed 逐帧检查长度和 CRLF，malformed/truncated 输入单独标识。框架应保存每个 seed 的意图、有效性类别和 hash，并以目标 smoke 确认完整命令序列。
- **预检和队列复放要把目标发现与工具失败分开。** 11 个初始输入全部完成复放，其中 7 个触发可复现 ASan；正式队列 314/314 完成、其中 52 个重现 ASan，14 个正式 crash 也 14/14 在新进程重现。复放工具失败数为 0 不等于目标无异常。自动 triage 应记录每项输入、退出码、ASan 诊断、是否消费输入以及新进程复现结果；matrix 可标记基准化完成，但报告必须标出发现。
- **低稳定性要降低结论强度。** 正式轮 1,800 秒、26,016 executions、17.38% AFL++ stability、`cycles_done=0`，`bitmap_cvg=1.04%` 只是引擎反馈，不是源码行覆盖。框架应并列保留 stability、cycles、feedback 来源和计时证据，将此类结果归为探索性，不能把固定时长等同于可比较的稳定覆盖。

这些是基于本次证据形成的 candidate 框架规则，尚不表示自动框架已实现或在其他实现上验证。协议 ZIP 只保存本协议 profile、种子和证据；经验集中维护在本文件。

### 推荐顺序第 107 项：Memcached ASCII / Twemproxy 0.5.0

- **代理协议 smoke 应验证通过真实后端可完成的命令序列。** #107 将 Twemproxy 0.5.0 配成单 Memcached backend，首个 smoke 把 STATS 当作必须支持的响应，代理关闭该请求连接，导致预检退出；这发生在正式 fuzzer 启动之前。将 smoke 改为 SET/GET/INCR/DELETE 后，固定预检与正式轮前后均通过。自动框架应以 profile 声明实现支持的命令和预期响应，分开记录 unsupported/EOF 与启动故障；不能让一个非核心命令的假设使整项预检误报目标不可用。扩展 `PROTOCOL-SMOKE-01`、`BACKEND-PROFILE-01` 与 `PREFLIGHT-01`。
- **代理与后端必须作为一对重置并分别观察。** 每个 testcase 都重新启动 Twemproxy 和 Memcached backend，正式轮记录 1,331/1,331 次 reset 成功，延迟中位数 412 ms、p95 927 ms、最大 1,190 ms。正式轮 1,800.243 秒完成 1,309 次执行、11 条状态路径；重启成本需要纳入吞吐解释，但执行数不能替代固定计时或路径反馈。自动框架应把 proxy/backend 拓扑、两个进程的 PID 和 reset 计时放入同一个 profile，并分别验证各自监听端口。新增 candidate `PROXY-BACKEND-PAIR-01`、`SERVICE-RESET-COST-01`，扩展 `TARGET-PROFILE-01`、`PROCESS-RESET-01`、`RESET-HOOK-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **EOF、timeout 与进程退出必须逐项分开。** 11 个初始 seed 和 11 个正式 queue item 均复放成功；结果有 7 response、3 EOF、1 timeout，修正 PID 观测后所有 22 个样本处理后 Twemproxy 仍存活。尤其 malformed、unsupported 或 truncated 请求的 EOF/timeout 不能自动算 crash。自动 triage 应逐项保存发送结果、响应事件、独立 target-alive 观测和 fuzzer crash/hang 计数；进程检查自身失效时不能把“字段为 false”当作目标退出结论。扩展 `REPLAY-02`、`TRIAGE-03` 与 `PROCESS-RESET-01`。
- **回放遥测路径必须跟随实际输出目录。** 首份报告把 PID 文件路径写死为 `/results/target-runtime`，而实际 campaign 在 `/results/formal/target-runtime`，因此尽管请求已有响应，全部 alive 值都错误地记为 false。将 PID 与日志目录改为读取导出的 `WORKDIR`、`TARGET_LOG_DIR` 后，种子和队列报告都为 11/11 alive；只重做了回放，没有重跑 1,800 秒 formal。自动框架应从运行上下文传递 artifact paths，并在批量回放前用一个样本断言“收到回复且目标存活”；检测到路径不存在应记为 `telemetry_error`，不能静默转换为 `target_exited`。新增 candidate `REPLAY-PID-PATH-01`，扩展 `EVIDENCE-PROVENANCE-01`、`REPLAY-02` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。
- **黑盒状态指标要标出来源和可比较限制。** AFLNet 报告 100% stability、0.00% bitmap、11 paths、`cycles_done=0`；本目标未插桩，0% bitmap 不是源码覆盖，单一 30 分钟轮也不足以声称稳定覆盖。报告应显示 feedback 类型为 response-state，把稳定性、cycles、总执行数与复放结果并列解释。扩展 `METRICS-SOURCE-01`、`STABILITY-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。

本案例新增 candidate `PROXY-BACKEND-PAIR-01`、`SERVICE-RESET-COST-01` 与 `REPLAY-PID-PATH-01`，并扩展 `PROTOCOL-SMOKE-01`、`BACKEND-PROFILE-01`、`PREFLIGHT-01`、`TARGET-PROFILE-01`、`PROCESS-RESET-01`、`RESET-HOOK-01`、`NATIVE-FUZZ-ACCEPTANCE-01`、`REPLAY-02`、`TRIAGE-03`、`EVIDENCE-PROVENANCE-01`、`METRICS-SOURCE-01` 与 `STABILITY-01`。这些是供后续自动化框架使用的候选判定规则，不表示框架已经实现。Twemproxy profile、11 个 seed、正式运行与修正后的 replay 只在 `107-Twemproxy-Memcached-0.5.0.zip`；经验仅汇总在本中央经验库。ZIP SHA-256：`363901161b61e5e9d18fce4025953477add86182876c30253203e4c7634ee35d`。

### 推荐顺序第 108 项：SSDB 原生协议 / SSDB 1.9.9

- **版本应同时核对上游发布身份和运行时自报版本。** 官方最新稳定 tag 为 `1.9.9`，构建锁记录完整 tag commit；该源码构建的 `ssdb-server --help` 仍显示 `1.9.8`。包与矩阵按可复验的官方源码发布身份写 `1.9.9`，并在版本核验清单和 acceptance 中披露运行时字符串差异，不把两者悄悄合并。扩展 `RELEASE-IDENTITY-01`。
- **SSDB seed 依据长度前缀和记录终止符逐字节生成。** 请求块以二进制长度前缀声明各字段字节数，并以空行结束；值内容允许包含 LF，不能用“按换行拆分整条请求”的文本解析器推导边界。seed manifest 应记录每个请求意图、长度/终止符校验及 hash；真实服务 smoke 用有效命令确认 framing 和响应。
- **先让通用 AFLNet parser 安全处理零 region，再判断目标行为。** 首次正式尝试在 LF-only 输入上被 `region_count==0` 路径提前终止，故不计作正式轮。修复后对空输入和 LF-only 输入做 parser 单测，60 秒固定 preflight 确认 AFLNet 持续运行；正式轮才作为有效基准。框架应把 harness/parser 退出和服务 crash 分开归因，扩展 `AFLNET-ZERO-REGION-01`。
- **逐 testcase 状态重置与静默输入需单独测量。** 通过新 LevelDB 工作目录重启 SSDB 完成 2,255 次 reset，全部成功；延迟中位数 181 ms、p95 259 ms、最大 359 ms。正式轮 1,800.228 秒、2,229 executions、12 response-state paths、100% stability、9 cycles、0 unique crash/0 hang。12 个初始 seed 和 12 个最终 queue 项均成功复放，事件为 10 response、2 timeout，且处理后目标 12/12 存活；两个 timeout 是单样本无完整响应，不代表 crash/hang。AFLNet bitmap 为 0，profile 是黑盒状态反馈，不报告源码覆盖。

本案例新增 candidate `AFLNET-ZERO-REGION-01`，并扩展 `RELEASE-IDENTITY-01`、`SEED-COVERAGE-BASIS-01`、`SEED-VALIDATION-01`、`RESET-HOOK-01`、`REPLAY-02`、`TRIAGE-03` 与 `METRICS-SOURCE-01`。这些规则服务于未来自动基准化框架，尚不表示框架已实现或跨实现验证。SSDB profile、12 个种子、正式与失败尝试证据只在 `108-SSDB-native-1.9.9.zip`；协议包不含经验条目，经验只集中维护在本库。ZIP SHA-256：`b82db86868c0d4cec46a60008aead427074c57efda6361378403dd43aef6c116`。

### 推荐顺序第 109 项：Modbus/TCP / libmodbus 3.2.0

- **先做 bind mount 写入预检，失败时不要启动 fuzz。** #109 第一次 60 秒预检在创建结果前因 Docker 容器 UID 无法写入宿主卷而退出；target 和 AFLNet 均未启动，这属于环境准备失败。显式传入宿主 UID/GID 后再次预检通过。自动框架应在服务和 fuzzer 启动前创建、读取并删除一个 probe 文件；失败时报告 `infrastructure_setup_failed`，保留错误并停止当前 profile，而不是记为目标崩溃或继续生成不可读结果。扩展 `RESULT-PERM-01`。
- **MBAP 长度决定 Modbus/TCP ADU 边界，TCP 读边界不能代替协议帧边界。** 14 个种子从 FC01/02/03/04/05/06/0F/10/16/17 请求、两条 pipeline 和明确标注的 unsupported function、错误长度、截断 ADU 构造；完整帧校验 Protocol ID、Length 与字节数，负例不伪装为有效 live 请求。parser 单测覆盖零长度输入，队列回放逐项记录响应、静默和服务存活。自动框架应把 `valid_live_seed` 与 `parser_fixture` 分开，并分别解析半帧、粘连 ADU 和负例。形成 candidate `MODBUS-MBAP-BOUNDARY-01`。
- **库代码的基准目标可以通过最小服务器 harness 暴露，但交付要明确“测到了什么”。** 本项 fuzz target 是链接上游 libmodbus 3.2.0 的单客户端 TCP server harness；结果只代表该 harness 路径上的 Modbus/TCP 行为，不代表 RTU、串口或全部库 API。AFLNet 提供黑盒响应状态反馈，0% bitmap 不代表源码覆盖；框架应在 profile 中分别记录 library-under-test、harness、传输范围和反馈来源。
- **AFLNet 的外部图依赖需同时验证链接与运行时解析。** 首次构建暴露 `-lgvc`/`-lcgraph` 缺少开发链接依赖；补入 Graphviz 开发依赖及运行时共享库后，再以目标构建、AFLNet 启动和 `ldd` 检查验证。框架应将错误分类到具体二进制和阶段，记录 build-time/runtime 包名及最终共享库解析，不因补包成功就直接放行。扩展 candidate `BUILD-LINK-DEPENDENCY-01`、`BUILD-LOCK-01` 和 `RUNTIME-DEPENDENCY-01`。
- **正式结果。** active timer 1,800.168 秒，3,376 executions、14 response-state paths、5 cycles、100% stability、0 unique crash/hang。3,406/3,406 resets 成功，median 37 ms、p95 50 ms、max 327 ms。14/14 初始 seed 与 14/14 final queue replay 均完成：每组 11 response、3 no-response、0 infrastructure failure、0 sanitizer finding，所有目标进程存活。静默的 unsupported/畸形样本不是 hang。前后 FC03、FC06 与 illegal-function smoke 通过，listener 关闭。正式轮保存证据在独立 ZIP；经验条目只存本库。正式轮之后的 r1 只改为把确定性 seed 写入结果挂载，预检 60.085 秒/150 executions/14 paths，14/14 seed 与 queue replay 通过且分类与正式轮一致；该正式轮仍明确绑定旧 image ID，未把 r1 预检冒充 30 分钟正式结果。

本案例扩展 candidate `RESULT-PERM-01`、`MODBUS-MBAP-BOUNDARY-01`、`BUILD-LINK-DEPENDENCY-01`、`AFLNET-ZERO-REGION-01`、`SEED-VALIDATION-01`、`CAMPAIGN-TIMER-01`、`RESET-HOOK-01`、`REPLAY-02`、`TRIAGE-03` 与 `METRICS-SOURCE-01`。规则面向未来自动化框架，尚不表示已经实现或跨协议验证。协议 ZIP `109-libmodbus-Modbus-TCP-3.2.0.zip` 保存 libmodbus profile、seed、构建和运行证据，不包含经验条目；SHA-256 `d5e989830451ea7d3f1cf2496807893b1c9eab4d6e6dd011c62368c1866485d3`。

### 推荐顺序第 110 项：Modbus/TCP / modbus-tk 1.1.5

- **运行身份与生成语料要解耦。** 首次短预检将 Docker effective UID 映射为宿主 UID 1000，但运行脚本仍试图把生成种子写回镜像安装路径 `/opt/modbus/seeds`（由 UID 1001 拥有），在 target 和 AFLNet 启动前以权限错误退出。修正后保持安装路径只读，把生成种子写入结果目录 `seed-source/`，再与镜像捆绑的 `SHA256SUMS` 逐字比较；#109/#110 的 r1 预检都通过，生成的 14 个 hash 与锁定语料一致。自动框架应把 immutable profile 和 writable artifacts 分开配置。扩展 candidate `PROFILE-IMMUTABLE-01`。
- **Modbus seeds 应从功能码和 MBAP 长度构造，不以任意字节代替协议语料。** 这套 14 个确定性输入覆盖 FC01/02/03/04/05/06/0F/10/16/17、两条粘连 ADU、unsupported function、错误长度和截断 ADU；完整帧校验 Protocol ID 与 Length，两个负例单独标记。初始 seed 与最终 queue 回放均完整留存。种子对 TCP fragmentation 的覆盖要看 server/harness 的实际 recv 模式；本案例不将“单次 seed 是完整 ADU”夸大成已验证了任意分片读取。
- **reset 成本可能主导执行吞吐。** 每次 testcase 重启 Python `modbus-tk` server；正式轮 895/895 reset 成功，耗时中位数 1,133 ms、p95 1,155 ms、最大 1,184 ms。正式 1,800.003 秒只有 865 executions、14 response-state paths、5 cycles。框架应把服务启动/重置时间、mutation active time、exec rate 与状态路径并列；不能用单一 exec 数替代协议覆盖，也不能忽略 reset 在比较不同语言实现时造成的吞吐差异。
- **正式验收与静默结果。** AFLNet 退出码 0，reported stability 100%、0 unique crash/0 hang；bitmap 0% 仅表示该 profile 没有源码覆盖。14/14 初始 seed 与 14/14 final queue replay 均无基础设施失败、目标退出或 sanitizer finding；每组 13 response、1 no-response，静默项为 `14-truncated-adu.raw`，且 14/14 目标实例处理后仍存活，因此不归类为 hang。前后 FC03、FC06 与 illegal-function smoke 通过，listener 清理完成。

本案例扩展 candidate `PROFILE-IMMUTABLE-01`、`MODBUS-MBAP-BOUNDARY-01`、`RESULT-PERM-01`、`CAMPAIGN-TIMER-01`、`RESET-HOOK-01`、`REPLAY-02`、`TRIAGE-03`、`METRICS-SOURCE-01` 与 `NATIVE-FUZZ-ACCEPTANCE-01`。这些经验供未来自动基准化框架形成 profile 选择、写入权限门槛、reset 成本模型和报告分类规则，尚不表示框架已实现或跨协议验证。modbus-tk profile、种子、正式运行及预检失败/修复证据只放在独立 ZIP；此经验条目仅在中央经验库。ZIP `110-modbus-tk-Modbus-TCP-1.1.5.zip` SHA-256 `8908b8f4d6a6af7653d907b599fa89ed3e0baccbfa49a124a37734baedcb5165`。

### 推荐顺序第 111 项：Modbus/TCP / PyModbus 3.16.2

- **Modbus/TCP 种子要按 MBAP 与功能码设计，并区分有效请求和解析器负例。** 本项使用 14 个种子，覆盖常见读取/写入功能码、pipeline、unsupported function、错误长度与截断 ADU；回放逐项记录响应、无响应、基础设施失败和目标存活。14 个种子及最终队列全部回放，12 个有响应、2 个无响应，且目标均存活；这两条负例不误报为 hang。
- **解释黑盒结果时要说清测量边界。** 正式 active mutation time 为 1,800.042 秒，1,595 executions、14 state paths、10 cycles、100% AFLNet stability、0 crash/hang。`bitmap_cvg=0%` 不代表覆盖了目标源码；该 profile 使用 AFLNet 响应状态反馈，不具备源码插桩覆盖。reset 共 1,625/1,625 成功（中位数 103 ms，p95 118 ms，最大 215 ms）；前后协议烟雾测试和 listener 清理均通过。
- **Python 协议服务也需通过真实网络请求验证。** 运行以 PyModbus 3.16.2 上游实现和 TCP 服务为目标，固定 smoke 用例验证 FC03/FC06/FC01 与 unsupported function；正式测试前后分别执行，避免只靠“进程能启动”判定目标可用。

本案例扩展 `MODBUS-MBAP-BOUNDARY-01`、`SEED-VALIDATION-01`、`CAMPAIGN-TIMER-01`、`RESET-HOOK-01`、`REPLAY-02`、`TRIAGE-03` 与 `METRICS-SOURCE-01`。这些经验服务于后续自动基准化框架，尚不表示规则已自动实现或跨协议验证。独立协议包 `111-PyModbus-Modbus-TCP-3.16.2.zip` 的 SHA-256 为 `9930f88333ab5589d5c7e65be35e4db673f4de351c64c72a9b141cddf92b8504`；协议包不含本经验条目，条目仅集中保存在经验库。

### 推荐顺序第 112 项：OPC UA/TCP / asyncua 2.1.0

- **从另一实现移植 OPC UA 种子前，必须重建目标 SecureChannel 状态。** 本项 38 个确定性流来自官方 open62541 fuzz corpus，其中服务消息和 CloseSecureChannel 帧原本使用 ChannelId/TokenId 1；asyncua 2.1.0 首次握手实际分配 ChannelId 6、TokenId 13。直接照搬会让有效请求在目标会话状态检查处被拒绝。生成器只改目标状态字段并据此重算 UACP 消息长度，逐项保留源/输出 SHA-256；修正后 38/38 seed 在新进程中完成回放。自动框架应从目标源码或一次真实握手提取动态 channel/token 状态，并在种子重写后重算长度/哈希，不把不同实现的会话 ID 当成通用常量。新增 candidate `OPCUA-SESSION-SEED-RETARGET-01`。
- **Smoke 测试要动态发现 Namespace 与 NodeId。** 首轮客户端写死 namespace index 和 NodeId，与服务实际地址空间不匹配；通过 `NamespaceArray` 查找 profile namespace、再按实际节点标识读写后，HEL/ACK、无安全策略的 OpenSecureChannel、GetEndpoints 以及真实客户端读写事务均通过。自动框架应将“服务可启动”“原始协议握手”和“高层业务读写”分开验收；不要把其他服务地址空间里的 index 直接用于新目标。新增 candidate `OPCUA-DYNAMIC-NAMESPACE-SMOKE-01`。
- **将 EOF 与基础设施失败、目标退出分开分类。** 两个显式 parser-negative UACP 输入在 2 秒窗口内得到 EOF；初始种子与最终 queue 均为 36 response、2 EOF，0 基础设施错误、0 目标退出，重放后目标仍存活。它们不属于 crash/hang。自动框架需要保存每项的输入意图、接收事件、目标进程状态与诊断日志，只有目标退出、sanitizer 证据或独立复现才可升级为故障候选。
- **大语料的 seed dry-run 会把容器启动墙钟拉长，正式时间应锚定 mutation marker。** 成功预检的 mutation time 是 60.055 秒，但总墙钟为 388.556 秒；正式运行计时 1,800.007 秒、完整墙钟 2,127.983 秒。固定重启目标每次中位数 1,500 ms、p95 1,833 ms、最大 2,812 ms，正式记录 796 次重启、718 次执行。自动框架应分别报告 seed 校准、有效 mutation、停止/后处理与总墙钟，结束判定按 `AFLNET_MUTATION_START` 计时记录，不按容器启动时刻推算。
- **正式结果的反馈类型必须明确。** 正式轮 718 executions、38 response-state paths、2 cycles、100% AFLNet stability、0 crash/hang；`bitmap_cvg=0%` 是该黑盒响应状态 profile 的反馈边界，不是 asyncua 源码覆盖率。自动报告应记录指标来源、版本和目标/harness/adapter 身份，不将稳定度、状态路径数或零位图改写成代码覆盖结论。

本案例新增 candidate `OPCUA-SESSION-SEED-RETARGET-01` 与 `OPCUA-DYNAMIC-NAMESPACE-SMOKE-01`，并扩展 `SEED-VALIDATION-01`、`PROTOCOL-SMOKE-01`、`REPLAY-02`、`TRIAGE-03`、`CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01`、`RESET-HOOK-01` 与 `METRICS-SOURCE-01`。这些条目面向未来自动基准化框架，不表示规则已自动实现或跨实现验证。`112-asyncua-OPC-UA-TCP-2.1.0.zip` 保存协议 profile、38 个种子、构建锁与完整运行/预检证据；经验条目只集中在本库，不随协议包重复。


### 推荐顺序第 113 项：OPC UA/TCP / node-opcua 2.187.3

- **跨实现移植种子时要同时校正通道 ID、token 与序列号。** 上游 open62541 语料的 MSG/CLO 使用 ChannelId=1，原序列号也不是新 SecureChannel 的起始序号；锁定的 node-opcua 2.187.3 在实测 OPN 响应里返回 ChannelId=2、TokenId=1。生成器把 OPN→MSG/CLO 序列重置为 1→2，且只改这些状态字段、保留请求体和 RequestId。自动框架应把目标响应协商出的值和目标重置策略作为 seed adapter 输入，记录被改字段和源/输出哈希；不要把 asyncua 的 ChannelId=6/TokenId=13、node-opcua 的 2/1 或源语料的 1/1 混成通用 OPC UA 常量。扩展 candidate `OPCUA-SESSION-SEED-RETARGET-01`、`SEED-MANIFEST-01` 与 `SEED-DETERMINISM-01`。
- **预检的网络发送节奏要和实际 fuzzer 相同。** 初版回放器把 HEL+OPN+MSG 一次 `sendall`，node-opcua 会在异步 SecureChannel 状态建立前拒绝后续 MSG，返回 `ERR: cannot find security token`。AFLNet 的 `send_over_network` 则按 OPC UA adapter 切出的 UACP 帧逐帧发送，并在帧间收集响应；按相同语义回放后，38 个初始种子全部通过（服务请求收到 ACK/OPN/MSG）。自动框架应让 protocol adapter 同时定义消息边界、每帧收发/等待语义，预检、队列回放和引擎执行共用该描述；单一 TCP `sendall` 不能替代对状态协议的真实回放。新增 candidate `AFLNET-EXCHANGE-SEMANTICS-01`，扩展 `BACKEND-PROFILE-01`、`REPLAY-02` 与 `PROTOCOL-SMOKE-01`。
- **关闭型消息和 parser 负例需要按响应序列而非最终 socket 事件验收。** 初始种子与最终 queue 都是 38/38 完成回放，35 个 response、3 个 EOF；其中 CloseSecureChannel 在已收到 ACK/OPN 后按协议关闭连接，两条 parser 负例也触发 EOF/ERR，但目标进程始终存活。自动框架应检查预期帧前缀、目标存活和输入类别，并保留 response 后 EOF 这一组合；只看 EOF 会把正常关闭误报为失败，或把一个 ERR 与崩溃混为一谈。扩展 `REPLAY-02`、`TRIAGE-03`、`SEED-VALIDATION-01`。
- **正式完成结果。** 官方 release 页面在 2026-11-20 标记 v2.187.3 为 latest。AFLNet mutation timer 为 1,800.179 秒，总墙钟 2,053.567 秒，exit 0；1,144 executions、38 response-state paths、4 cycles、100% stability、0 crash/hang。`bitmap_cvg=0%` 是黑盒响应状态 profile 的反馈边界，不是源码覆盖。reset-hook 共 1,222 次成功（中位数 874 ms、p95 913 ms、最大 1,036 ms）；正式前后协议烟测、真实 session 读写和 listener 关闭均通过。自动报告应把 seed 校准/重放墙钟、有效 mutation timer、响应状态指标和源码覆盖边界分别保存，不用容器总运行时间替代有效测试时间。

本案例新增 candidate `AFLNET-EXCHANGE-SEMANTICS-01`，并扩展 `OPCUA-SESSION-SEED-RETARGET-01`、`SEED-MANIFEST-01`、`SEED-DETERMINISM-01`、`BACKEND-PROFILE-01`、`REPLAY-02`、`PROTOCOL-SMOKE-01`、`TRIAGE-03`、`SEED-VALIDATION-01`、`CAMPAIGN-TIMER-ANCHOR-01`、`DURATION-EVIDENCE-01`、`RESET-HOOK-01` 与 `METRICS-SOURCE-01`。这些是为自动基准化框架提供的适配与验收经验，不表示框架功能已经实现或已跨实现验证。`113-node-opcua-OPC-UA-TCP-2.187.3.zip` 保存独立协议 profile、38 个种子、构建锁、预检和完整 formal 证据；SHA-256 `e1509d9415159328bae63776af5caad3eb8f6717daf9c0cd1f5cd5b9c0a0e483`。经验条目只在中央经验库。

### 推荐顺序第 114 项：DNP3 / OpenDNP3 3.1.2

- **先搜索版本匹配的上游 fuzz 入口和 corpus，再决定是否自建 harness。** OpenDNP3 3.1.2 自带 `tests/fuzz/fuzzoutstation.cpp` 与 93 个 `tests/fuzz/corpus` 输入；上游入口每次调用都会新建 outstation test object，输入单位是一段 DNP3 link-layer 字节流。93 个输入原样复制后逐个哈希/回放均通过，因此本项没有自行补 CRC、改地址或重编码种子。自动框架应先盘点同一源码版本的 fuzz target、构建选项和语料；若其输入边界与计划范围一致，优先原样复用并记录 SHA-256。新增 candidate `UPSTREAM-FUZZ-ASSET-01`。
- **协议输入队列不能按原始种子扩展名筛选。** libFuzzer 保存的新样本使用内容哈希文件名，不沿用 `.dnp` 或 `.raw` 后缀。第一次 queue replay 只看 `.raw` 漏掉了发现语料；按文件类型筛为“常规文件”后，预检队列 1,107/1,107、正式队列 3,392/3,392 全部逐条回放。自动框架应分开识别带语义的初始种子与 fuzzer 生成队列，完整扫描正式输出目录，并用预检新增长的队列样本验证回放器确实覆盖了新增文件。新增 candidate `LIBFUZZER-QUEUE-SCAN-01`，扩展 `REPLAY-02` 与 `SEED-MANIFEST-01`。
- **构建前检查每个依赖归档的实际目录层级。** 首次构建假定 Asio 头文件位于归档根下一层，编译失败；检查锁定 ZIP 的目录树后才发现多一层 `asio/`，改用实际目录链接后完整构建。自动构建应先解包并核对 include、source、CMake 入口的真实路径，再生成统一变量或映射；保留首次失败和修复方式，避免把归档布局猜测写进通用模板。新增 candidate `ARCHIVE-ROOT-INSPECT-01`。
- **计时与反馈报告要按引擎和目标范围分别标注。** 正式请求 1,800 秒，monotonic wrapper 实测 1,805.108 秒；libFuzzer 记录 11,913,764 runs / 1,801 秒、平均 6,615 exec/s、`cov=7786`、`ft=28998`、3,266 个 corpus 项、峰值 473 MiB，exit 0。93 个初始种子、3,392 个最终队列样本均完整回放，0 崩溃产物、0 ASan/UBSan 报告。`cov/ft` 是该插桩入口的 libFuzzer 反馈计数，不是行覆盖率；该 profile 是进程内 outstation/link-frame 测试，不覆盖 TCP listener 或完整 master/outstation 会话。自动报告应固定记录输入单位、harness 身份、计时起止点、引擎指标语义和网络状态。

本案例新增 `UPSTREAM-FUZZ-ASSET-01`、`LIBFUZZER-QUEUE-SCAN-01` 与 `ARCHIVE-ROOT-INSPECT-01`，并扩展 `REPLAY-02`、`SEED-MANIFEST-01`、`DURATION-EVIDENCE-01` 与 `METRICS-SOURCE-01`。这些是给未来自动基准化框架的资产发现、队列枚举、构建和验收经验；不表示规则已经自动实现或跨实现验证。`114-OpenDNP3-DNP3-3.1.2.zip` 含 93 个上游种子、同版本源码/依赖、预检和正式证据，SHA-256 `58463f7adf32ea043302d6689aa19e61acf3038e51e80377853032644dd7b3c8`。经验仅汇总在中央经验库，不进入协议 ZIP。

### 推荐顺序第 115 项：IEC 60870-5-104 ASDU / lib60870-C 2.4.1

- **上游没有 fuzz target/语料时，按锁定版本的解析分支设计种子，并把“能进入解析分支”和“语义完全有效”分开描述。** 本项从 v2.4.1 的固定长度 TypeID 解码表、上游测试默认 COT/CA/IOA 宽度和调用 API 生成83个确定性 ASDU：67个类型路径（含 release 修复涉及的 S_IT_TC_1/type 41）、序列/多对象路径、F_SG_NA_1 文件段 LOS 边界和负例。文件段数据长度236对应默认249字节 ASDU上限；这些是合成 parser-driving 输入，不是抓包，也不声称文件传输字段具有完整业务语义。自动框架应从目标版本源码解析 TypeID 与长度校验，按分支和边界生成并校验 manifest，不要把字段长度写成跨版本常量。新增 candidate `ASDU-TYPE-SEED-MATRIX-01` 与 `VARIABLE-LENGTH-PARSER-SEED-01`，扩展 `SEED-MANIFEST-01`、`SEED-DETERMINISM-01`。
- **CMake 源文件选项要落在拥有目标的目录作用域。** 首次全量种子回放中，76/83输入触发 UBSan `function` 检查：上游 `InformationObject` 虚表把不同具体析构函数强转成通用回调类型。把 `-fno-sanitize=function` 写在父目录未生效；确认 compile flags 后，改为对 `lib60870` 目标目录中的单个 `cs101_information_objects.c` 设置源属性，保留 ASan、libFuzzer 覆盖及其余 UBSan 检查。自动框架需验证最终编译命令确实含预期选项，并对 sanitizer 例外记录文件、规则和理由，不能静默全局关闭检测。新增 candidate `CMAKE-SOURCE-PROPERTY-SCOPE-01` 与 `SANITIZER-EXCLUSION-SCOPE-01`。
- **正式运行被中断时不能算完成。** 第一次正式轮约20分钟被打断，未达到30分钟门槛；该轮单独保留为 incomplete。重跑以容器后台执行并从容器退出状态、正式开始/结束 UTC、monotonic 时长、fuzzer exit code 及最终队列重放共同验收，不能把中断轮的迭代数和重跑结果拼成一个通过结果。自动框架应识别人工中断、保存部分证据并强制标记 incomplete。新增 candidate `CAMPAIGN-INTERRUPTION-STATE-01`，扩展 `DURATION-EVIDENCE-01` 与 `REPLAY-02`。
- **正式验收。** 完成轮为1,801.271秒、291,503,895次迭代、平均161,856 exec/s、peak RSS 592 MiB，libFuzzer反馈 `cov=3520`、`ft=17403`；83/83初始种子与784/784最终队列回放通过，0崩溃产物和0 ASan/UBSan诊断。该数字是本插桩解析器入口的 libFuzzer 反馈，不是源代码行覆盖率；不覆盖 TCP/APCI 或端到端会话。正式轮之前的中断尝试不计入通过结果。

本案例扩展 `ASDU-TYPE-SEED-MATRIX-01`、`VARIABLE-LENGTH-PARSER-SEED-01`、`CMAKE-SOURCE-PROPERTY-SCOPE-01`、`SANITIZER-EXCLUSION-SCOPE-01` 与 `CAMPAIGN-INTERRUPTION-STATE-01`，并扩展 `SEED-MANIFEST-01`、`SEED-DETERMINISM-01`、`DURATION-EVIDENCE-01`、`REPLAY-02` 与 `METRICS-SOURCE-01`。这些经验供未来自动基准化框架指导 profile 发现、版本化语料、sanitizer 配置审计与运行状态验收，尚不表示框架已自动实现或跨协议验证。独立交付包 `115-lib60870-C-IEC-104-2.4.1.zip` 的 SHA-256 为 `4608ff6ef4a840ff0e9f7ac8f56269a4410e67517bcfd5606774b5637c0d9a37`；经验条目仅集中在本库，不随协议包重复。

### 推荐顺序第 116 项：IEC 60870-5-104 ASDU / lib60870.NET 2.3.0

- **Managed AFL harness 需要把 launcher、被测 DLL 和 AFL 检查分别配置。** SharpFuzz 官方 AFL 示例不插桩 fuzz 项目自身，只插桩依赖库，并设置 `AFL_SKIP_BIN_CHECK=1`，因为启动命令是 `dotnet <assembly>`、dotnet host 本身没有 native AFL instrumentation。本项把 `lib60870.dll` 插桩、保持 `FuzzTarget.dll` launcher 未插桩，并使用 `Fuzzer.OutOfProcess.Run`；初版把 launcher 也插桩，独立种子回放触发 `AccessViolationException`，另一轮则因 AFL host instrumentation check 提前终止。自动框架应从引擎 profile 自动生成匹配的 SharpFuzz 启动配置，初始回放使用未插桩构建，正式 fuzz 才加载插桩库；不得把 AFL 前置检查失败误报为目标缺陷。新增 candidate `SHARPFUZZ-LAUNCHER-ONLY-01`、`SHARPFUZZ-AFL-HOST-CHECK-01` 与 `MANAGED-REPLAY-BINARY-01`。参考：[SharpFuzz README](https://github.com/Metalnem/sharpfuzz) 与其 [AFL 启动脚本](https://github.com/Metalnem/sharpfuzz/blob/master/scripts/fuzz.ps1)。
- **从压缩包和构建输出确认真正生效的 target framework。** v2.3.0 release archive 同时带 `.net8/lib60870.csproj` 与 `lib60870/lib60870.csproj`；两者都列出相同64个源文件，但分别是 `net8.0`/`System.IO.Ports 8.0.0` 与 `netstandard2.0`/`System.IO.Ports 6.0.0`。源码树与项目清单分开放置；把库源码复制进 `.net8/` 时会连同 canonical project 文件一起覆盖同名文件。本次正式构建的日志输出实际为 `netstandard2.0`，但 harness/runtime 是 .NET 8；库源码没有条件编译分支且两套编译清单相同，因此测试仍对应同一 v2.3.0 parser source。自动框架必须解析 `dotnet msbuild -getProperty:TargetFramework` 或等价构建产物，并锁定实际依赖版本，不能从 `.net8` 目录名推断目标框架。新增 candidate `DOTNET-EFFECTIVE-TFM-01` 与 `ARCHIVE-ROOT-INSPECT-01`。
- **TypeID 种子要从版本化枚举和 `GetElement` 解码 switch 生成。** 本项81个确定性输入由66条支持的类型解码路径、枚举但不支持的 type 127、11个双元素 sequence 形态和 F_SG_NA_1 LOS 0/1/236 边界构成；236字节数据加上 ASDU固定开销后达到249字节上限。每个输入的类型、形状、字节数和SHA-256记录在 manifest，容器内重新生成后与交付语料逐字节比较。79个输入成功解码、2个预期拒绝；自动框架应把“覆盖分支”和“合法协议语义”分列，避免用全零 payload 就宣称每个 TypeID 都是有效业务报文。新增 candidate `DOTNET-SEED-TYPE-MATRIX-01`，扩展 `SEED-MANIFEST-01` 与 `SEED-DETERMINISM-01`。
- **SIGINT crash artifact 必须保留并独立复现后再分类。** 30分钟 AFL++正式轮 exit 0，48,693,310 executions，898/898最终队列回放通过，报告1个 `sig:02` 候选、0个 hang。候选的未插桩 parser 回放以 exit 0 正常拒绝；同一插桩 harness 的独立1秒复现完成21,070 executions、exit 0、0 crashes/0 timeouts。没有证据确认是 parser defect，所以作为“未复现的进程级候选”留在结果包，不删除也不包装成已确认漏洞。自动 triage 应并列保存 signal、原始输入 hash、单样本 replay 类型/exit、instrumented reproducer 结果和最终判定。新增 candidate `MANAGED-CRASH-TRIAGE-01`，扩展 `TRIAGE-03`、`REPLAY-02` 与 `METRICS-SOURCE-01`。

本案例新增 `SHARPFUZZ-LAUNCHER-ONLY-01`、`SHARPFUZZ-AFL-HOST-CHECK-01`、`MANAGED-REPLAY-BINARY-01`、`DOTNET-EFFECTIVE-TFM-01`、`DOTNET-SEED-TYPE-MATRIX-01` 与 `MANAGED-CRASH-TRIAGE-01`，并扩展 `ARCHIVE-ROOT-INSPECT-01`、`SEED-MANIFEST-01`、`SEED-DETERMINISM-01`、`TRIAGE-03`、`REPLAY-02` 与 `METRICS-SOURCE-01`。正式轮1,800.161秒，81/81初始种子和898/898 final queue replay 成功；AFL++ bitmap 反馈1.93%、stability 99.76%，不是源码行覆盖率。该 managed profile 不提供 ASan/UBSan 证据。经验用于指导未来框架的 .NET profile、构建元数据核验、适配种子和候选 triage，不表示对应自动能力已经实现或跨实现验证。独立交付包 `116-lib60870.NET-IEC-104-2.3.0.zip` 的 SHA-256 为 `53c4357478766e32b18550c0ae867691448a494de6689918a066be535fa2c3fc`；经验条目仅集中保存在本库，不随协议 ZIP 重复。

### 推荐顺序第 117 项：IEC 60870-5-104 / OpenMUC j60870 1.8.0

- **跨实现复用种子时先适配外层 framing，再保留输入来源。** 本项复用了 #115 lib60870-C 2.4.1 的83个 ASDU parser-driving 样本，逐个包成 j60870 实际接收的 APDU I-format 帧，并另加 STARTDT/STOPDT/TESTFR、S-format、截断帧、长度边界、前导噪声与粘连帧，共96条确定性输入。每条输出都有来源/构造依据和 SHA-256；这些是合成 parser fixtures，不是网络抓包。自动框架应把 `ASDU -> APDU` 表述为显式 seed adapter，保留源 hash、目标 hash、边界和格式变换；不能把不同实现的相同“ASDU”字节直接当成可回放的相同线速输入。候选规则 `UPSTREAM-CORPUS-ADAPTER-01`，并扩展 `SEED-MANIFEST-01` 与 `SEED-DETERMINISM-01`。
- **直接测试库内 parser 时要标清入口和未覆盖的会话层。** 为让同包可见的 APDU/ASDU decoder 作为 Jazzer target，本项在 `org.openmuc.j60870` 包内构建 parser harness；每个输入最多解码8个 APDU，只对 I-format 继续调用 ASDU decoder。此 profile 覆盖 APCI/ASDU 解码，不覆盖 TCP 握手、状态机、定时器或应用回调。自动 profile 应记录准确的 parser seam、输入单位、每输入帧上限和会话层排除项；不能只写“IEC-104 全协议覆盖”。新增候选 `PARSER-SEAM-SCOPE-01`，扩展 `TARGET-PROFILE-01` 与 `METRICS-SOURCE-01`。
- **预期协议拒绝与目标运行时异常要分开。** harness 只将 `IOException` 作为解析拒绝处理，保留未捕获的运行时异常供 Jazzer 报告。96条初始样本里，95条没有未捕获运行时异常；TypeID 102 (`C_RD_NA_1`) 产生 `IllegalArgumentException`。15字节输入在预检、正式轮和独立新进程中均复现。锁定源码将 `C_RD_NA_1` 解成空 information-element 集合，但 `ASdu` 的非序列校验要求每个对象有一个集合；同版本 `Connection.readCommand` 也用不带 IE 的 `InformationObject(address)` 构造该命令。框架应保留异常栈、原始字节、hash、解析路径和fresh-process replay，把“确定性目标异常”与正常协议拒绝、harness 崩溃、基础设施错误分开；不要用 `catch (Exception)` 静默吞掉，也不要在未作影响评估前把 parser exception 写成安全漏洞。新增候选 `JVM-PARSER-EXCEPTION-TRIAGE-01`，扩展 `TRIAGE-03` 与 `REPLAY-02`。
- **有已知异常也可以完成固定时长基准，但要让引擎把它记下来并继续。** Jazzer 0.30.0 用 `--keep_going=0` 在保留唯一异常候选后持续到1,801秒；正式轮177,564,088次执行、98,591 exec/s、`cov=853`、`ft=2806`、8,018 new units、峰值910 MiB、exit 0。663/663 final queue 项在fresh JVM中逐项调用，只有该 Type 102 候选再次抛异常。框架应先确认引擎的 keep-going 语义和“达到计时上限”的验收条件，再记录不同类型的去重数、计时与最终队列；不能将“找到异常后提前退出”算成固定时长完成。Java bytecode feedback不是源码行覆盖；本 profile 不提供 native ASan/UBSan 结论。扩展 `CAMPAIGN-TIMER-01`、`FINDING-CONTINUE-01` 与 `METRICS-SOURCE-01`。
- **Jazzer 的 crash 文件和 Java reproducer 要写入可写挂载。** 首轮60秒预检把二进制 crash artifact 写进 `/results`，但默认 Java reproducer 落在镜像工作目录，触发 `AccessDeniedException`。后续用 `--reproducer_path` 指向同一结果挂载后，Java reproducer 与 crash input 都成功保存；正式轮也采用该路径。自动容器 profile 应在正式 fuzz 前探测 artifact 和 reproducer 两种写入能力，并将两种路径都作为结果卷配置，避免“crash 已发现但复现器写入失败”到正式结束才暴露。新增候选 `JAZZER-REPRODUCER-WRITABLE-01`，扩展 `RESULT-PERM-01`、`EVIDENCE-PROVENANCE-01` 与 `PREFLIGHT-01`。

本案例新增候选 `UPSTREAM-CORPUS-ADAPTER-01`、`PARSER-SEAM-SCOPE-01`、`JVM-PARSER-EXCEPTION-TRIAGE-01`、`FINDING-CONTINUE-01` 与 `JAZZER-REPRODUCER-WRITABLE-01`，并扩展 `SEED-MANIFEST-01`、`SEED-DETERMINISM-01`、`TARGET-PROFILE-01`、`METRICS-SOURCE-01`、`TRIAGE-03`、`REPLAY-02`、`CAMPAIGN-TIMER-01`、`RESULT-PERM-01`、`EVIDENCE-PROVENANCE-01` 与 `PREFLIGHT-01`。这些候选规则供未来自动基准化框架参考，尚不表示已经实现或跨实现验证。正式范围是 j60870 APCI/ASDU parser；结果和15字节 Type 102 复现器保存在独立交付包 `117-OpenMUC-j60870-IEC-104-1.8.0.zip`。该 ZIP 的 SHA-256 为 `92887b5b6516362873e98d6d1e281645aa07fa1d96ef690b5d8f7748d13a8f70`；经验条目只汇总在本中央经验库，不随协议 ZIP 重复。

### 推荐顺序第 118 项：SNMP parser / Net-SNMP 5.9.5.2

- **API 上下文也是 target profile 的一部分。** `snmp_parse()` 不只是输入字节，还依赖调用方提供的 `netsnmp_session` 与 `netsnmp_pdu`；本项每次 fuzz 调用都新建两者并按 API 责任释放。自动框架应从签名、调用点与生命周期识别每例需要的上下文，不能把所有目标都简化成“单个 buffer → parser”；如要跨 testcase 复用状态，先用相同输入的新建/复用对照验证隔离性。新增候选 `PARSER-CONTEXT-RESET-01`。
- **种子同时服务于真实入口和可解释的分支覆盖。** 本项复用了同版本上游 `T105trap_parse_clib.c` parser vector，再按 Net-SNMP 的 SNMPv1/v2c PDU tag 生成 Get/GetNext/Set/Response/Trap/Inform/Report/GetBulk 合成 BER，并添加长度、tag 与截断边界，24 条均记录来源、构造依据、长度及 hash。初始回放 18 条被 parser 接受、6 条按预期拒绝。自动框架应先检查版本匹配的官方 test/fuzz corpus，再按实际 parser 接受的编码和源码分支补充合成种子；拒绝数不等于目标崩溃数，合成向量也不能标成网络抓包。扩展 `UPSTREAM-FUZZ-ASSET-01`、`SEED-COVERAGE-BASIS-01`、`SEED-MANIFEST-01` 与 `SEED-VALIDATION-01`。
- **预检要验证引擎自己的输出目录，而不仅是种子挂载。** 首轮 60 秒预检在目标开始 fuzz 前失败：libFuzzer `-fork=1` 子 worker 不能在镜像默认工作目录创建 `fuzz-0.log`。把容器工作目录显式设为可写结果挂载后，第二轮预检 66.690 秒、exit 0，`cov=2294`、`ft=2148`，无 crash/timeout/OOM。自动框架应以正式运行用户、fork/worker 模式和挂载配置做输出探测，至少覆盖 worker log 与 crash 产物；失败标成 preflight infrastructure failure 并阻断 formal，而非记作目标零 crash。新增候选 `FUZZER-CWD-WRITABLE-01`，扩展 `PREFLIGHT-01` 与 `RESULT-PERM-01`。
- **固定时长、最终队列和反馈数字要分别按来源核验。** 正式请求 1,800 秒；host wrapper 实测 1,837.163 秒，libFuzzer 记录 1,836 秒、182,777,616 executions、`cov=2355`、`ft=2661`，exit 0；最终 258 个 corpus 文件在新进程中回放，18 accepted、240 rejected、无 ASan/UBSan 诊断。`cov/ft` 是插桩 feature 计数，不是行覆盖率。自动报告应同时保存请求时长、wrapper monotonic 时长、引擎时长、退出码和 replay 对账，并按引擎语义解释指标。扩展 `DURATION-EVIDENCE-01`、`REPLAY-02` 与 `METRICS-SOURCE-01`。

本案例新增候选 `PARSER-CONTEXT-RESET-01` 与 `FUZZER-CWD-WRITABLE-01`，并扩展 `UPSTREAM-FUZZ-ASSET-01`、`SEED-COVERAGE-BASIS-01`、`SEED-MANIFEST-01`、`SEED-VALIDATION-01`、`PREFLIGHT-01`、`RESULT-PERM-01`、`DURATION-EVIDENCE-01`、`REPLAY-02` 与 `METRICS-SOURCE-01`。这些条目面向未来自动基准化框架的目标适配、预检和验收决策，不表示能力已实现或跨协议验证。目标范围仅为 Net-SNMP 5.9.5.2 `snmp_parse()` packet/PDU parser，不含 agent、manager、transport、SNMPv3 USM 或 MIB/application 行为。独立交付包 `118-Net-SNMP-SNMP-5.9.5.2.zip` SHA-256：`6104a5674e82da765693157c2495196ee493e2e5e4f30df80fb4b8c661f86583`；经验仅集中于本库，不进入协议 ZIP。正式 image 与 1.208 GB 无用 builder cache 已清理。

### 推荐顺序第 119 项：Diameter parser / freeDiameter 1.6.0

- **CMake 声明语言和实际 fuzz target 源语言可能不同。** `libfdproto` 与 harness 都是 C target，但 upstream 顶层 `project()` 同时要求 C 和 CXX。首次 configure 因缺少 C++ compiler 失败，未启动 fuzz；显式配置 `clang-18` 与 `clang++-18` 后 configure/build 通过。自动框架应以顶层声明和 configure 结果作为工具链要求来源，不能只从 target source 后缀推断；构建失败要标为 build/profile failure。新增候选 `CMAKE-LANGUAGE-SET-01`。
- **按 parser 每条返回路径处理输入所有权。** `fd_msg_parse_buffer()` 成功时把输入 buffer 所有权交给 `msg`，失败时缓冲区仍由调用方管理。本 harness 每 testcase 复制输入，success 后释放消息对象、failure 后释放未转移 buffer；若按一个统一 cleanup 分支处理，会产生 double-free 或泄漏风险。自动框架必须检查 API 的 transfer contract 并生成与返回路径对应的释放逻辑，再用 ASan/UBSan replay 验证。新增候选 `PARSER-BUFFER-OWNERSHIP-01`。
- **从协议字段生成可追踪的有效与负种子。** 30 条输入根据 RFC 6733 基本头/AVP 和 RFC 4006 credit-control command shape 合成，覆盖 CER/CEA、watchdog/disconnect、AA/STR/ACR/CCR、grouped/vendor AVP、粘连帧和长度边界；其中21条是有效 framing、9条是明确负例，manifest 保存来源依据、大小、hash。它们是 parser fixtures，不是抓包；`fd_msg_parse_buffer()` 只负责消息 framing/结构，不覆盖 freeDiameter dictionary semantic resolution 或 peer/application 行为。自动框架应按 target seam 生成输入单位，逐层校验外层消息长度、AVP 长度/对齐以及多帧策略，把 framing 可接受与完整业务语义分开标记。扩展 `SEED-COVERAGE-BASIS-01`、`SEED-MANIFEST-01`、`FRAME-01` 与 `PARSER-SEAM-SCOPE-01`。
- **完整验收需同时核对固定时长和逐条回放。** 60 秒预检 wrapper 67.545 秒、4,194,936 executions、`cov=1216`、`ft=1822`；正式 libFuzzer 1,806 秒、120,511,500 executions、`cov=1217`、`ft=1864`，wrapper 1,806.522 秒，exit 0，0 crash/timeout/OOM。最终 formal corpus 目录有99个文件，fresh-container replay 99/99 全部被 harness 调用，exit 0、0 ASan/UBSan finding。解析器为明确 malformed 输入写 `ERROR` 日志属于拒绝诊断；框架不能仅按日志级别将其算作 crash，应结合返回分类、目标退出码、sanitizer 输出和逐项回放记录。扩展 `DURATION-EVIDENCE-01`、`REPLAY-02`、`TRIAGE-03` 与 `METRICS-SOURCE-01`；`cov/ft` 为 libFuzzer feature feedback，不是源码行覆盖率。
- **在删除镜像前把构建锁导出结果挂载。** Dockerfile 在 image 中生成了 Clang/CMake/package version files，但最终完成 formal/replay 后即清理精确 image；`toolchain-lock.txt` 没有先复制到 host，所以最终包不含完整 dpkg 包锁。自动框架应让构建元数据直接输出到 bind mount，或在 cleanup 前执行并校验 `docker cp`；缺少锁文件须明确标为 package-lock incomplete。新增候选 `BUILD-METADATA-EXPORT-01`。

本案例新增候选 `CMAKE-LANGUAGE-SET-01`、`PARSER-BUFFER-OWNERSHIP-01` 与 `BUILD-METADATA-EXPORT-01`，并扩展 `SEED-COVERAGE-BASIS-01`、`SEED-MANIFEST-01`、`FRAME-01`、`PARSER-SEAM-SCOPE-01`、`DURATION-EVIDENCE-01`、`REPLAY-02`、`TRIAGE-03` 与 `METRICS-SOURCE-01`。这些经验面向未来自动基准化框架，尚不表示相关能力已实现或跨实现验证。独立交付包 `119-freeDiameter-Diameter-1.6.0.zip` SHA-256：`aab0394a56efa2b813f3d0b38cfe50b4bd81e9a72fc32aa28e9eccb12ce5486e`；包内含版本锁定的上游源码、30个初始种子、构建/预检/正式运行与99项最终语料回放证据，不重复包含中央经验库。正式镜像已删除，687.1 MB builder cache 已回收。交付包的工具链包版本清单缺失限制也在 `ACCEPTANCE.md` 中明示。

### 推荐顺序第 120 项：Diameter stream parser / go-diameter 4.6.0

- **按实现语言选择引擎并按引擎原生格式导出语料。** go-diameter 使用 Go 内建 `go test -fuzz`，其变异引擎将发现用例放在 `GOCACHE/fuzz` 并保存为 `go test fuzz v1` 编码。自动框架需识别引擎后抽取编码条目，用 Go 语法感知的解码器还原 bytes，再经干净新进程回放；只收集目标 `testdata/fuzz` 或只复制初始语料会漏掉本轮新发现样本。正式轮由26个初始输入扩增到130个最终输入，fresh-process 与 fresh-container 两次都回放130/130。新增候选 `GO-FUZZ-CORPUS-01`。
- **不可把不同引擎的指标强行填进统一字段。** Go fuzz 日志报告真实 elapsed、execs、exec/s 和 `new interesting`；这个 count 是 corpus novelty，不是 `cov`、行覆盖率或 bug 数。Go `-fuzz` 本次也没有用户控制的 PRNG seed；可复核性来自固定初始语料、源码与 Go 版本锁、构建镜像 digest、运行参数和原始日志。正式轮1,800.106秒、33,205,127 executions、104 new interesting、exit 0；无 crash/panic/timeout。报告不生成 libFuzzer `cov/ft` 或 ASan/UBSan 结论。新增候选 `GO-FUZZ-METRICS-01`，扩展 `METRICS-SOURCE-01` 与 `DURATION-EVIDENCE-01`。
- **把 TCP stream 输入的多帧边界写成 harness 约束。** `diam.ReadMessage` 按长度字段读完整消息，本 harness 每个输入最多连续解析8帧、单帧最大65,535字节；每 testcase 新建 reader，逐帧记录 hash、帧数和是否完整消费。26条种子涵盖 CER/CEA、DWR/DWA、DPR/DPA、AA/ACR/CCR/CCA、grouped/vendor AVP、拼接帧和长度截断边界；都是按 RFC 6733/RFC 4006 与上游测试样本构造的合成 parser fixtures。自动框架应检查 message length/AVP length、padding、帧数上限和残余字节策略，并区分 frame rejection 与未消费尾部。新增候选 `FRAME-STREAM-BOUND-01`，扩展 `SEED-MANIFEST-01`、`SEED-COVERAGE-BASIS-01` 与 `PARSER-SEAM-SCOPE-01`。
- **用正式构建解析出的 digest 固定基础镜像。** 首次正式构建日志显示 tag `golang:1.26.0-bookworm` 解析到 digest `sha256:2a0ba12e116687098780d3ce700f9ce3cb340783779646aafbabed748fa6677c`；将同一 digest 写入 Dockerfile 后做 `--pull` 重建，复用相同的 image ID，再用该镜像进行最终回放。自动框架应先从构建证据取得 digest，再锁定并重建/核对；不能以可变 tag 作为唯一工具链依据。新增候选 `BASE-IMAGE-DIGEST-01`。

本案例新增候选 `GO-FUZZ-CORPUS-01`、`GO-FUZZ-METRICS-01`、`FRAME-STREAM-BOUND-01` 与 `BASE-IMAGE-DIGEST-01`，并扩展 `METRICS-SOURCE-01`、`DURATION-EVIDENCE-01`、`SEED-MANIFEST-01`、`SEED-COVERAGE-BASIS-01` 与 `PARSER-SEAM-SCOPE-01`。这些经验是为了给未来自动基准化框架提供可实现的探测、语料导出、边界验收和指标报告规则，不表示相关框架能力已经实现或跨项目验证。目标范围仅为 go-diameter 4.6.0 `diam.ReadMessage` stream decoder 与 Base Protocol/Credit-Control dictionary decoding，不含 peer negotiation、transport、connection state 或应用回调。独立交付包 `120-go-diameter-Diameter-4.6.0.zip` SHA-256：`9dff0cde76d5cc4c4d7a3f897cec1cb311a1ea2b2532df51bbcb3c13b9fbd278`，包含26个初始种子、完整Go fuzz cache/最终130项语料、构建/预检/正式轮和双重最终回放；经验只保留在本库。测试镜像已删除，builder cache 回收186.7 MB。

### 推荐顺序第 121 项：Diameter/S6a / Open5GS v2.8.0

- **先证明目标库本身被插桩，再启动长轮。** 首轮无插桩预检在 61 秒产生约 2.32 GB 常规 parser 日志、没有覆盖反馈且没有新增语料，不具备正式基准价值。修正为同时插桩 parser dependency 和 harness 后，用短预检要求 `cov/ft` 非零、种子已加载并有新 corpus unit；不满足即停止，不进入 30 分钟轮。新增 candidate `FUZZ-INSTRUMENTATION-PREFLIGHT-01`。
- **为预期的 malformed-input 拒绝控制日志量，但保留 sanitizer 诊断。** 将 freeDiameter 的普通 debug 输出级别提高到 fatal 后，畸形输入仍产生 UBSan/fuzzer 报告，常规 parser 拒绝不再逐条刷屏。框架应把目标日志阈值和 ASan/UBSan 输出分开配置，并在短 smoke 中证明错误诊断仍可见；另设日志大小预算，超过上限时暂停/复核，而不是继续填满磁盘。新增 candidate `PARSER-LOG-BUDGET-01`。
- **已知 finding 需要按引擎能力继续 fuzz 时，过滤必须显式且可审计。** LLVM libFuzzer 的 `-ignore_crashes` 需要 fork 模式；本轮用单 worker `-fork=1 -ignore_crashes=1` 串行跑满固定时长，保留 517 次事件、484 个不同 crash 输入，并仍将 exit 77 和同一个 UBSan 调用点列为 finding。框架须记录过滤开关、worker 数、崩溃事件数、artifact 数、去重签名和最终退出码，不能将此类结果报告成“无崩溃通过”。新增 candidate `KNOWN-FINDING-CONTINUE-01`。
- **结果应按“事件、输入、根因签名”三层对账。** 本轮 517 次 crash events、484 个独立 artifact hashes 都落到 `dictionary.c:685` 同一 null-object UBSan 签名；这三种数量不是同一概念。最终 corpus 另在新进程 replay 192/192，记录 24 framing reject、52 dictionary accepted、116 dictionary rejected。自动报告应将运行时 crash event 与 artifact 去重、根因分组、最终语料 replay 逐项状态分开输出。扩展 `TRIAGE-03` 与 `REPLAY-02`。
- **构建锁必须在删镜像之前导出到 host。** 本项通过构建元数据 bind mount 保存 Clang、Meson、包锁和 Diameter 配置；验收与清理后仍可复核构建环境。框架应把元数据导出列为 build gate，并在文件缺失时明确标记锁不完整。扩展 candidate `BUILD-METADATA-EXPORT-01`。

本案例经验用于未来自动基准化框架的插桩预检、日志预算、已知 finding 继续策略、结果分类和构建元数据导出规则，不表示这些能力已在框架中实现或跨项目验证。独立协议包 `121-Open5GS-Diameter-S6a-v2.8.0.zip`，SHA-256 `10425b1a752f750b52c2b9bd0f45de2fb2a7c6156dfa7fb274194c150938f668`；包内包含协议种子、源码/构建档、正式轮和 finding 证据。本经验条目只保留在中央经验库。

### 推荐顺序第 122 项：TACACS+ / FreeRADIUS v4 开发快照 `2a193ce`（稳定版不支持）

- **先核实稳定版能力；若改用开发快照，版本 pin 和结果标签都要明确。** FreeRADIUS 3.2.10 稳定版没有 TACACS+ listener。经用户明确同意后，本项才使用 v4 开发分支精确提交 `2a193ce9307aa548456efcbb4a873e0027531fe6`；应分别记录稳定版能力结论和开发快照实测结果，不能把后者写成稳定版基准，也不能用 `master` 代替提交 pin。候选规则 `TARGET-PROTOCOL-CAPABILITY-01` 与 `VERSION-PIN-UNRELEASED-01`。
- **从正式 fuzz 命令追踪目标真正读取的配置，避免把配置参数误当成 corpus 路径。** FreeRADIUS fuzzer 在 `FR_DICTIONARY_DIR` 已设置时会用该目录的内置 dictionary，跳过 `-D` 参数；命令仍带 `-D` 时，该选项会落到 libFuzzer 参数列表中，导致 dictionary 文件被误认为种子语料。自动 profile 应记录环境变量、参数解析顺序、实际 corpus 路径，并从预运行日志核对加载的文件名和数量；遇到额外参数警告或 corpus 中混入字典文件要在 smoke 阶段拦截。候选规则 `FUZZ-ARGUMENT-CONTRACT-01` 与 `CORPUS-IDENTITY-PREFLIGHT-01`。
- **LLVM 源码覆盖率报告要包括实际加载的插桩共享库。** 初次只对 fuzzer 主可执行文件运行 `llvm-cov report`，结果几乎只反映 harness；使用同一正式轮 `coverage.profdata` 并把 `libfreeradius-tacacs.so`、`libfreeradius-util.so` 加入 `-object` 后，TACACS+ `decode.c` 的 region coverage 为 85.28%、line coverage 为 69.50%。自动报告应从运行时模块清单导出所有插桩对象并传给 llvm-cov，且将 libFuzzer `cov/ft` 与 LLVM 源码覆盖分列；候选规则 `LLVM-COV-LOADED-OBJECTS-01` 与 `METRICS-SOURCE-01`。
- **小心空字节种子和重复构建的产物口径。** 包内有 26 个确定性初始 fixture，但 libFuzzer 不载入空文件，且等价语料会按覆盖合并；报告应区分包内 fixture 数、引擎实际加载数及变异后的最终语料数。多个 build attempt 若失败，不要把失败镜像层/日志混入正式结果；成功构建后记录实际镜像 ID、工具链锁和最终 build 日志，并只清理已确认属于本目标的镜像与 cache。候选规则 `SEED-COUNT-LAYERS-01` 与 `BUILD-ATTEMPT-ISOLATION-01`。
- 本轮正式运行 1,801 秒、114,199,536 executions、峰值 RSS 508 MiB；162 项最终语料 fresh-process replay exit 0，无 sanitizer artifact。`decode.c` 是 parser seam 的源码覆盖证据，不表示完整 TACACS+ server 或会话流程被覆盖。

以上是 FreeRADIUS C/libFuzzer 的单实现经验，供未来自动基准化框架设计 profile、参数预检、覆盖率汇总及版本标签时参考；尚未跨项目验证，也不表示相关自动能力已经实现。交付包 `122-FreeRADIUS-TACACS-v4-development-2a193ce.zip` 不重复存放本经验条目。


### 推荐顺序第 123 项：TACACS+ framing / Shrubbery tac_plus F4.0.4.32

- **先选清楚 harness 实际调用的上游入口，并把范围写到验收里。** 本项通过 `AF_UNIX/SOCK_STREAM` socketpair 调用 `packet.c:read_packet()`，实际覆盖 TACACS+ 12-byte header、主要版本与最大长度检查、stream body read、首包 sequence 检查和 body decrypt。它没有运行 TCP/TLS listener，也没有进入 auth/authz/acct 状态机。自动框架需要沿目标从网络入口追到实际被编译的函数，并明确分离 framing、parser 和会话业务；不能把 harness 返回 accepted 写成完整协议会话成功。新增候选 `PARSER-SEAM-SCOPE-01`。
- **给每个 testcase 加上有界输入完成条件，避免协议超时变成 fuzz hang。** 上游 read timeout 默认为 180 秒。socketpair harness 把它改为 0，只针对基准二进制，不改上游发布源码；这使缺 header/body 的输入可以迅速返回。自动框架应探测目标里的阻塞等待/超时，并设置有界的 per-test 限制；变更必须以可审阅 patch 记录，并保证 seed 的协议语义不被 harness 假响应替代。新增候选 `HARNESS-TIMEOUT-BOUND-01`。
- **加密协议种子要按 target key 和协议散列规则构造。** 21 条 TACACS+ packet fixtures 依据 RFC 8907 和 F4.0.4.32 的 header/body layout 合成；encrypted payload 使用固定的非真实测试 key、session ID 和 TACACS+ MD5 mask，另覆盖 major version、declared length、首包 sequence、短 header/body 与 payload cap。manifest 保存 expected class、尺寸、依据和 SHA-256；没有使用抓包或真实共享密钥。自动框架应识别被测层是否在 encryption 前后，再决定 seed 编码方式；把加密字节直接喂给已解密语义层会降低有效输入比例。新增候选 `SEED-CRYPTO-TRANSFORM-01`，扩展 `SEED-COVERAGE-BASIS-01` 与 `SEED-MANIFEST-01`。
- **把引擎反馈数、回放分类和完整会话成功分开。** 正式轮 1,801.456 秒、118,994,251 executions、`cov=212`、`ft=1209`、exit 0；独立回放 61/61，40 packet accepted、21 packet rejected、0 infrastructure error。这里 `cov/ft` 是 libFuzzer feedback features，不是行覆盖；frame accepted 也不表示 authentication 成功。自动报告应保留引擎原始指标、harness 自己的分类、基础设施错误和协议状态覆盖等不同字段。扩展 `METRICS-SOURCE-01`、`REPLAY-02` 与 `PARSER-SEAM-SCOPE-01`。
- **容器 timeout patch 应随交付包保存，不能悄悄改上游源。** 独立包同时包含官方 tarball、hash、clean extracted source、单行 timeout patch 与 Dockerfile；正式镜像结束后删除前，把 build log 和 dpkg package lock导出到 host。自动框架应校验 source diff 是否只含声明的 harness patch，并在 cleanup 前持久化构建元数据。扩展 `SOURCE-PATCH-AUDIT-01` 与 `BUILD-METADATA-EXPORT-01`。

本项规则面向未来自动基准化框架的 harness 入口识别、等待边界、加密 seed transformation、反馈解释与 source patch 审计，不表示自动框架已经实现或跨项目验证。矩阵第123项已记 `F4.0.4.32`。正式目标 image 已删除，BuildKit 详情确认 28 条、2.644 GB 缓存记录全来自 #123 的四次构建后清理；没有清除其他目标缓存。


### 推荐顺序第 124 项：tac_plus-ng TACACS+ 报文体长度校验（2026-11-21）

- **上游没有编号稳定版时，用精确源码提交作为版本，不能把 master 当成可复现版本号。** 本项在官方仓库核验到 master commit 843586f39e706ccc502a034c013ac7e85d8e9b7f；上游未提供编号 release。自动框架应记录仓库、分支核验日期、完整 commit 和是否存在正式 release；构建和表格都引用同一 pin。规则候选 VERSION-PIN-UNRELEASED-01。
- **静态目标函数藏在大型 daemon 源文件时，优先编译原函数，不要复制一份近似实现。** 三个目标函数是 packet.c 内的 static validator，和写包、事件循环等代码共处一个 translation unit。本项通过宏保护无关区域，让 harness 编入原 packet.c；目标函数本身未改。自动适配可先尝试基于源码的条件编译隔离，并要求 patch 中目标函数 diff 为空、普通 profile 之外的隔离边界清晰、最终二进制确实链接该函数。规则候选 STATIC-VALIDATOR-ISOLATION-01。
- **先还原上游调用方给 parser 的真实内存形状，再决定 fuzz 输入格式。** tac_read() 分配固定 tac_pak 加 datalength 字节，并在 packet decryption 后调用 body validators。本 harness 因而为校验函数构造同型缓冲区，种子在该 seam 表达解密后的 packet representation；不把线上密文字节误送到明文 validator。自动框架应沿调用链确认长度字段、分配方式、解密前后位置及必需上下文，并把这些事实写进 profile。规则候选 PARSER-REPRESENTATION-TRACE-01。
- **只修复到达目标所必需的外层字段，并保护目标 body 不被“帮忙改对”。** 自定义 mutator 保持 TACACS+ major version、目标 type 与 declared payload length 一致，让变异持续触及 body 检查；body 内的字段和非法长度仍由 fuzzer 变化。自动 mutator 应声明每个被规范化字段和目的，并回放对照用例证明正常/异常 body 都仍能到达目标分支。规则候选 MUTATOR-FRAME-INVARIANT-01。
- **把极短物理 body 单独做 sanitizer 预检。** 四个 12–13 字节短体探针独立回放，四个均被 validator 拒绝，未发现 sanitizer 问题。它们与主要 seed corpus 分开记录，便于区分“输入在 harness 边界外”“validator 正常拒绝”和“目标崩溃”。自动框架应按最短固定字段边界生成 triage probes，并把结果作为 build/profile gate，而不是把预期 malformed 当作 fuzz finding。规则候选 BOUNDARY-PREFLIGHT-CLASSIFICATION-01。
- **回放结果必须把接受、拒绝、超出 seam、基础设施错误分开。** 本轮 36 个最终语料文件全部可分类，15 accepted、21 rejected、0 outside、0 infrastructure error；accepted 仅表示 body validator 接受，不代表协议会话成功。自动报告还应同时保留 engine exit、容器 exit、sanitizer finding 与最终 corpus replay，不能把 parser 的正常 reject 记作错误，也不能把局部 accept 描述成端到端协议成功。规则候选 REPLAY-OUTCOME-LAYERS-01。

以上是单一 C 实现案例对未来自动基准化框架的适配建议，仍需跨项目验证；不是已实现的框架能力或通用定律。协议包只保存源码、patch、harness、种子与测试证据；经验统一汇总在本库。


### 推荐顺序第 125 项：NTP packet parser / chrony 4.9

- **静态目标函数在大型 translation unit 内时，按上游自己的测试链接方式构造 harness。** `parse_packet()` 是 `ntp_core.c` 内 static 函数；chrony 的 `test/unit/ntp_core.c` 直接 include 原 translation unit。本项也 include 原源码，同时链接其它 chronyd object，排除 `main.o` 和单独的 `ntp_core.o`，并链接上游 `ntp_ext.o`。最初只编译这个 translation unit 时，链接阶段出现许多 daemon support symbol undefined；依照上游单元测试对象清单后通过。自动框架应先查上游 unit-test 构建图，再判断需要隔离哪些 translation unit，不能为了让 harness 链接而复制或简化目标 parser。候选规则 `UPSTREAM-UNIT-LINK-MODEL-01` 与 `STATIC-PARSER-SEAM-01`。
- **按目标内存表示限制最大输入，并保留 seam 外输入的独立结果。** chrony parser 接收固定大小 `NTP_Packet` buffer 与长度；harness 对 `sizeof(packet)` 以外输入作边界分类，使用完整 wire-format packet 喂入目标。正式最终语料 111 个文件中没有 seam 外输入；接受和拒绝均指 parser 的局部结果，不代表客户端—服务端 NTP 交互成功。自动 profile 应沿调用链记录 parser 的物理 buffer、长度参数和每次调用的上下文，并区分 parser reject、harness boundary 和 infrastructure failure。候选规则 `PARSER-INPUT-REPRESENTATION-01` 与 `REPLAY-OUTCOME-LAYERS-01`。
- **种子按 RFC 字段与实现边界组成矩阵，所有内容保持合成且可审计。** 37 个确定性 fixtures 依据 RFC 5905 header、RFC 7822 extension/MAC 长度边界、RFC 8915 NTS extension type 和 chrony 4.9 unit-test/parser 行为生成；覆盖 NTPv1–v4、截断 header、NTPv3 trailer、NTPv4 crypto-NAK、20/24-byte MAC 边界、合法/非法/错位/超长 extension fields、多个 NTS field type 和 chrony 识别的 extension。manifest 记录预期 accept/reject、构造理由和 SHA-256，不使用抓包、客户端身份或真实 key；NTS extension 这里只测 framing/classification，不测试密码学。自动框架应把 seed basis、协议语义、synthetic 标记与 expected classification 一起保存。候选规则 `SEED-COVERAGE-BASIS-01`、`SEED-MANIFEST-01` 与 `SEED-CRYPTO-SCOPE-01`。
- **报告要区分包内种子数、引擎加载数、最终目录文件数和实际回放输入数。** 包含 1 个零字节 datagram 的 37 个初始 fixture 中，libFuzzer 只载入 36 个非空文件；最终目录和 SHA 清单有 111 项，fresh-process libFuzzer replay 发现 110 个非空输入，packet classifier 仍对 111 个目录条目（包括空输入）逐项分类。自动报告不可把这几个数量合并成一个“seed 数”。候选规则 `SEED-COUNT-LAYERS-01` 与 `REPLAY-02`。
- **大范围链接对象会稀释全文件覆盖率，优先给目标函数级报告。** 为解决链接依赖而纳入 chronyd 其它对象后，`ntp_core.c` 文件行覆盖仅 5.48%，但这是 daemon 其余函数大部分没有从 parser harness 调用造成的分母效应；`parse_packet()` 自身为 86.61% regions、83.82% lines、97.73% branches。正式轮 `cov=170/ft=435` 是 libFuzzer feedback features，和 LLVM source coverage 不是同一指标。自动框架应同时给出 target function、目标文件和 feedback metric，并说明分母范围；不应拿 whole-daemon 文件比率冒充 parser 触达率。候选规则 `COVERAGE-TARGET-FUNCTION-SCOPE-01` 与 `METRICS-SOURCE-01`。
- 正式轮 1,801 秒、703,989,302 executions、峰值 RSS 472 MiB；fuzzer 与 replay exit 0、0 ASan/UBSan finding，111 项最终目录的分类为 46 accept、65 reject、0 outside、0 infrastructure error。以上为 chrony 4.9 单实现经验，供未来自动基准化框架的 parser profile、target linking、seed provenance 和覆盖报告设计参考；尚未跨项目验证，也不表示对应自动化能力已经实现。经验条目只汇总于本库，独立包 `125-chrony-NTP-4.9.zip` 不重复保存经验。
