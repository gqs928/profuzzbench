# 12 个协议实现最新稳定版本基准交付（框架经验版）

汇总更新日期：2026-11-21（推荐顺序第 98–110 项版本依据上游发布源复核）。本汇总包保留原有 12 个编号 ZIP；推荐顺序已完成项均以独立 ZIP 放在外层 `deliverables/`，不并入这 12 个原有协议 ZIP。第 12–16 项为 ZLMediaKit、Haraka、OpenSMTPD、TigerVNC、xrdp。第 17–21 项为 tgt iSCSI、Courier POP3、Cyrus POP3、Dovecot POP3 和 Courier IMAP，均已完成正式时长基准并单独交付；五项的 `cycles_done` 均为 0，均未完成第一队列周期。前四项稳定度低于 95%；Courier IMAP 为 95.07%，但队列仍未完成首轮遍历，因此这些结果都保留队列未遍历的限制。

外层汇总包根目录的 `基准化经验库.md` 面向后续自动基准化框架：其中包含分阶段门槛、可映射为规则引擎的触发条件/动作/验收项、profile 字段建议，以及原 12 个案例、推荐顺序第 9–120 项（含已完成的第 51 项 MongoDB Server 9.0.8 回访记录）和 ProFuzzBench、open62541、vsftpd 等实践证据。经验条目统一集中维护，不重复放入各协议 ZIP。

| 顺序 | 协议/实现 | 本次核验版本 | 独立交付包 |
|---:|---|---:|---|
| 191 | FTP / uftpd | 2.17 | `01-uftpd-2.17.zip` |
| 192 | SIP / Asterisk | 23.5.0 | `02-Asterisk-SIP-23.5.0.zip` |
| 193 | NFS / NFS-Ganesha | V9.14 | `03-NFS-Ganesha-V9.14.zip` |
| 194 | IMAP / Cyrus IMAP | 3.12.4 | `04-Cyrus-IMAP-3.12.4.zip` |
| 195 | IMAP / Dovecot | 2.4.5 | `05-Dovecot-2.4.5.zip` |
| 196 | IRC / InspIRCd | 4.12.0 | `06-InspIRCd-4.12.0.zip` |
| 197 | PostgreSQL / PostgreSQL | 18.6 | `07-PostgreSQL-18.6.zip` |
| 198 | Redis/RESP / Redis | 8.10.3 | `08-Redis-8.10.3.zip` |
| 199 | Memcached / Memcached | 1.6.45 | `09-Memcached-1.6.45.zip` |
| 200 | RADIUS / FreeRADIUS | 3.2.10 | `10-FreeRADIUS-3.2.10.zip` |
| 201 | Kafka protocol / Apache Kafka | 4.4.0 | `11-Kafka-4.4.0.zip` |
| 202 | MQTT / Mosquitto | 2.1.2 | `12-Mosquitto-2.1.2.zip` |

推荐顺序第 17–21 项独立交付如下：

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 17 | iSCSI / tgt | 1.0.98 | `17-tgt-iSCSI-1.0.98.zip` |
| 18 | POP3 / Courier-IMAP | 6.0.7 | `18-Courier-POP3-6.0.7.zip` |
| 19 | POP3 / Cyrus IMAP | 3.12.4 | `19-Cyrus-POP3-3.12.4.zip` |
| 20 | POP3 / Dovecot | 2.4.5 | `20-Dovecot-POP3-2.4.5.zip` |
| 21 | IMAP / Courier-IMAP | 6.0.7 | `21-Courier-IMAP-6.0.7.zip` |

推荐顺序第 22–26 项独立交付如下：

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 22 | NNTP / INN | 2.7.4 | `22-INN-NNTP-2.7.4.zip` |
| 23 | NNTP / Leafnode | 1.12.0 | `23-Leafnode-NNTP-1.12.0.zip` |
| 24 | IRC / Ergo | 2.19.1 | `24-Ergo-IRC-2.19.1.zip` |
| 25 | IRC / UnrealIRCd | 6.2.7.1 | `25-UnrealIRCd-IRC-6.2.7.1.zip` |
| 26 | XMPP / ejabberd | 26.09 | `26-ejabberd-XMPP-26.09.zip` |

推荐顺序第 27–31 项独立交付如下：

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 27 | XMPP / Openfire | 5.1.2 | `27-Openfire-XMPP-5.1.2.zip` |
| 28 | XMPP / Prosody | 13.0.7 | `28-Prosody-XMPP-13.0.7.zip` |
| 29 | AMQP / Apache Artemis | 2.57.0 | `29-Apache-Artemis-AMQP-2.57.0.zip` |
| 30 | AMQP / Apache Qpid Broker-J | 10.1.1 | `30-Apache-Qpid-Broker-J-AMQP-10.1.1.zip` |
| 31 | AMQP / RabbitMQ | 4.4.0 | `31-RabbitMQ-AMQP-4.4.0.zip` |

推荐顺序第 32–38 项独立交付如下：

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 32 | STOMP / Apache ActiveMQ Classic | 6.4.0 | `32-Apache-ActiveMQ-Classic-STOMP-6.4.0.zip` |
| 33 | STOMP / Apache ActiveMQ Artemis | 2.57.0 | `33-Apache-Artemis-STOMP-2.57.0.zip` |
| 34 | STOMP / RabbitMQ | 4.4.0 | `34-RabbitMQ-STOMP-4.4.0.zip` |
| 35 | LDAP / 389 Directory Server | 3.3.1 | `35-389DS-LDAP-3.3.1.zip` |
| 36 | LDAP / ApacheDS | 2.0.0.AM27 | `36-ApacheDS-LDAP-2.0.0.AM27.zip` |
| 37 | LDAP / OpenLDAP | 2.7.2 | `37-OpenLDAP-LDAP-2.7.2.zip` |
| 38 | NETCONF / Netopeer2 | 2.8.21 | `38-Netopeer2-NETCONF-2.8.21.zip` |

第 22–25 项均完成正式 30 分钟跑测和队列回放，且各自独立封包。第 26 项正式跑测为 1,800 秒，3,000 次执行、38 个 queue 文件（31 个带 `+state`）、18 个图节点/34 条边、100% stability；AFL bitmap 为 0%，不报告 BEAM 源码覆盖。5 个 AFLNet hang 候选各复放 3 次，均未复现服务不可用；38/38 queue 样本成功发送，0 回放器错误。
第 27–31 项均完成正式 30 分钟轮次，并完成新实例协议烟雾测试、queue replay、独立 ZIP 和 SHA-256 校验。Qpid Broker-J 的首次轮次因计时包含 seed dry-run 而作废，最终交付采用计时起点修正后的 1,802 秒正式轮；批次完成后专用 Docker 镜像已删除。

`协议模糊测试基准覆盖矩阵_基准化推荐顺序.xlsx` 保留完整表格，并同步推荐顺序第 9–120 项的状态与实现版本；第 51 项 MongoDB Server 9.0.8 和第 120 项 go-diameter 4.6.0 已完成，包内保留正式跑测和验收记录。`协议版本核验清单.md` 汇总原 12 项及后续独立交付的版本依据与处理说明。每个协议包仅含自己的实现、适配器、运行脚本和结果；自动化经验只汇入 `基准化经验库.md`。推荐顺序第 32–38 项均已完成正式约 30 分钟基准、后置协议烟测、队列回放和独立 ZIP 校验；各项专用容器、镜像均在校验后删除。第 38 项的健康监控 crash 候选已逐个复放 3 次且未复现服务不可用，详见 NETCONF profile 的 `ACCEPTANCE.md`。ApacheDS 官方发布 artifact 为 AM27；发行页说明其 JAR 元数据出现 AM28-SNAPSHOT 是打包版本标记问题，证据见对应包的 `target-version.txt`。

推荐顺序第 32–38 项已全部完成正式约 30 分钟运行、跑后 smoke、queue replay、独立 ZIP 与 SHA-256 校验；专用容器和镜像已在验证及封包后按精确名称清理。第 38 项正式轮为 1,801 秒、1,405 execs、62 paths（59 新路径）、100% stability、0 hang、`cycles_done=0`。AFLNet 的 26 个 health-monitor crash 候选各复放 3 次均未导致 SSH 服务不可用，按未复现健康告警保留，不作为确认的 Netopeer2 缺陷。NETCONF 回放 62/62 连通、20,728 个完整帧、0 reset/网络错误；其余计数与范围见 profile 的 `ACCEPTANCE.md`。经验仍只集中在 `基准化经验库.md`。

`SHA256SUMS.txt` 可核验本汇总包内全部交付文件。

## 推荐顺序第 39–43 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 39 | PostgreSQL / CockroachDB | v26.2.11 | `39-CockroachDB-PostgreSQL-v26.2.11.zip` |
| 40 | PostgreSQL / QuestDB | 10.1.0 | `40-QuestDB-PostgreSQL-10.1.0.zip` |
| 41 | MySQL / MariaDB Server | 13.0.2 | `41-MariaDB-MySQL-13.0.2.zip` |
| 42 | MySQL / MySQL Server | 26.7.1 | `42-MySQL-MySQL-26.7.1.zip` |
| 43 | MySQL / TiDB | v8.5.8 | `43-TiDB-MySQL-v8.5.8.zip` |

第 39–43 项均完成正式 1,800 秒轮次、协议烟测、队列回放与独立 ZIP/SHA-256 校验。TiDB 的 283 条队列样本均成功连接并收到响应；两个 AFLNet hang 候选回放均收到 SQL error 响应后 idle timeout，跑后 `SELECT 1` 通过。TiDB 日志记录了一个有效 `SHUTDOWN` 管理语句导致的退出码 0，另有两次 profile recovery hook 重启；这些事件与 AFLNet crash 候选分开统计。五项的具体数值与限制见各自 `ACCEPTANCE.md`；经验条目只汇入 `基准化经验库.md`。


## 推荐顺序第 44–48 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 44 | MySQL / Vitess | v24.0.5 | `44-Vitess-MySQL-v24.0.5.zip` |
| 45 | RTMP / MediaMTX | v1.21.3 | `45-MediaMTX-RTMP-v1.21.3.zip` |
| 46 | RTMP / nginx-rtmp-module | NGINX 1.30.6 stable + module v1.2.2 | `46-NGINX-RTMP-1.30.6-module-1.2.2.zip` |
| 47 | RTMP / SRS | v6.0-r3 | `47-SRS-RTMP-v6.0-r3.zip` |
| 48 | RTMP / ZLMediaKit | master snapshot `fb3265725f08` | `48-ZLMediaKit-RTMP-fb326572.zip` |

第 44 项完成正式 1,801 秒运行、362 条队列路径回放、跑后 SELECT 1 与容器清理。队列回放中 79 次 reset 均发生在已收到响应之后，另有 245 次 peer close 和 38 次 idle timeout；详细计数与协议响应分类保存在独立交付包。AFL bitmap 0% 是 MySQL 响应状态黑盒轮的 helper 指标，不代表 Vitess 源码覆盖。经验只汇入中心经验库。

第 45 项 MediaMTX v1.21.3 完成正式 1,800 秒运行、RTMP queue replay、跑后握手/connect smoke、Go 原生覆盖率和独立 ZIP/SHA-256 校验。AFLNet 记录 5,567 execs、3 个响应路径、100% stability、0 crash/hang；Go statement coverage 为 8.0%。RTMP C2 动态回显与 AFLNet adapter 内存分配注意事项已汇总到中心经验库。验收后专用容器和镜像已删除。

第 46 项 NGINX 1.30.6 stable + nginx-rtmp-module v1.2.2 完成正式 1,816 秒运行、4,996 execs、3 paths、100% stability、0 crash/hang，3/3 队列样本完成 RTMP 握手回放。NGINX 与模块 gcovr 合并报告覆盖 13.6% 行；AFLNet bitmap 仅为 helper 指标。包和 SHA-256 已校验，精确容器与镜像已删除。

第 47 项 SRS v6.0-r3 完成 1,801 秒正式运行、4,161 execs、3 paths、100% stability、0 crash/hang、`cycles_done=26`。RTMP 队列 3/3 完成握手，发送13条消息并收到12,428 bytes；SRS 原生 GCC 覆盖率为23.4%行、31.1%函数、9.4%分支。验收、独立 ZIP/SHA-256 和精确镜像清理均完成。

第 48 项 ZLMediaKit 使用上游 master 锁定 commit `fb3265725f0880da1f52a3cc6e6eb04bbc327fa3`；截至 2026-11-11 官方 Releases 页无已发布版本。正式轮 1,800 秒、2,732 execs、3 paths、100% stability、0 crash/hang、`cycles_done=17`。队列 3/3 完成握手，发送13条消息并收到10,294 bytes；其中1次有界等待发生在已收到响应的输入之后，0 reset/网络错误。目标 GCC 覆盖率为10.3%行、14.3%函数、5.5%分支。跑后 connect smoke、优雅退出、包/SHA-256 校验和专用镜像及预检镜像清理均完成。


## 推荐顺序第 49 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 49 | Kafka protocol / Redpanda | v26.2.6 | `49-Redpanda-Kafka-v26.2.6.zip` |

Redpanda v26.2.6 完成 1,800 秒 AFLNet 正式轮（974 execs、10 paths、100% stability、0 crash/hang）和 5/5 跑后 API smoke。AFLNet 状态图含 7 个响应状态；`bitmap_cvg=0.00%` 是未插桩 broker 下的 helper 指标，不代表 Redpanda 源码覆盖。原始与 AFLNet replayable 队列共完成 27 个独立进程复放、42 个响应帧，无 malformed response 或 transport error。队列结果、版本锁、构建记录与验收说明见独立包；协议经验只汇入中心经验库。


## 推荐顺序第 50 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 50 | MongoDB Wire Protocol / FerretDB | v2.7.0 | `50-FerretDB-MongoDB-Wire-v2.7.0.zip` |

FerretDB v2.7.0 官方生产二进制完成 30 分钟 AFLNet 黑盒响应状态轮：1,506 execs、24 paths（17 新路径）、4 个响应状态、100% stability、0 crash/hang。helper bitmap 为 0%，不代表 FerretDB 源码覆盖。原始队列、replayable 队列和新增 IPSM 状态队列共复放 67 个样本、收到 216 个 MongoDB 响应；跑后 15 个新进程、36 个命令回复均通过。鉴于零 bitmap 会抑制变异输入入队，本次为 AFLNet `-n` 添加独立 response-state novelty 保留逻辑，经验规则 `AFLNET-STATE-ONLY-01` 仅集中写入经验库。验收、逐样本 replay 记录和复现材料见独立包。


## 推荐顺序第 52 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 52 | Cassandra Native Protocol / Apache Cassandra | 5.0.9 | `52-Apache-Cassandra-Native-5.0.9.zip` |

Apache Cassandra 官方下载页在 2026-11-11 将 5.0.9 列为最新 GA。正式轮运行 1,802 秒，418 execs、28 paths、100% stability、0 AFLNet process crash/hang，`cycles_done=0`；AFL helper bitmap 0% 不代表 Cassandra 源码覆盖。81/81 队列样本完成 reset/readiness，收到 262 个响应，另有 4 个有界超时和 6 个 connection reset。服务日志出现 18 个请求级 decoder exception，其中三个保存输入在独立新进程中 3/3 复现 opcode 索引越界；目标进程保持运行且跑后 smoke 通过。独立 ZIP/SHA-256、矩阵与镜像清理记录见交付文件；相关经验集中维护于本库。


## 推荐顺序第 53 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 53 | ScyllaDB Native Protocol / ScyllaDB | 2026.3.5 | https://forum.scylladb.com/t/release-scylladb-2026-3-5/5575 | `53-ScyllaDB-Native-2026.3.5.zip` |

截至 2026-11-11，本次使用 ScyllaDB 官方最新已发布的 2026.3.5 patch release，锁定 linux/amd64 manifest digest。30 分钟轮为 1,801 秒、668 execs、34 paths（27 新路径）、100% stability、0 AFLNet crash/hang；`cycles_done=0`，所以是计时有界的初始基线。100/100 queue 样本到达 readiness，收到 311 个响应；三轮四流程跑后 smoke 收到 39 个响应且监听关闭。`system.local.release_version=3.0.8` 是 CQL 兼容版本字符串；产品版本由 Scylla 二进制断言为 2026.3.5。详细记录见独立 ZIP；经验只维护在中心经验库。

## 推荐顺序第 51 项：MongoDB Server（已完成）

MongoDB Server 9.0.8 已在支持该版本的 `7.2.15+kali-amd64` 内核上完成正式基准；此前 `7.0.12` 内核触发官方安全保护而拒绝启动，未绕过该保护。正式轮约 1,802 秒，861 execs、24 个 response-state paths、100% stability、0 crash/hang；67 个队列样本完成回放，跑后三轮 smoke 的 36 个 OP_MSG 回复全部为 `ok:1`。helper bitmap 为 0%，不代表 MongoDB 源码覆盖。验收范围和限制见独立包 `51-MongoDB-Server-Wire-9.0.8.zip`。

## 推荐顺序第 54 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 54 | Cassandra Native Protocol / YugabyteDB | 2026.1.3.0 (build 100) | `54-YugabyteDB-Cassandra-Native-2026.1.3.0.zip` |

YugabyteDB 2026.1.3.0 完成 1,803 秒正式轮：409 execs、35 paths（28 新路径）、100% stability、0 AFLNet crash/hang、`cycles_done=0`；按限时初始基线报告。102/102 个队列样本通过目标 readiness，收到 286 个协议响应；24 个有界超时和 17 个提前断连单独归为畸形输入传输结果。跑后三轮四流程 smoke 收到 39 个响应，停服后 YCQL 监听关闭。已校验独立 ZIP 与 SHA-256，并删除 YugabyteDB benchmark 镜像。目标版本依据见 [YugabyteDB 官方 releases](https://github.com/yugabyte/yugabyte-db/releases)；具体范围与证据见包内 `ACCEPTANCE.md`。自动化经验只更新在本汇总包的 `基准化经验库.md`。

## 推荐顺序第 55 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 55 | ZooKeeper protocol / Apache ZooKeeper | 3.9.7 | `55-Apache-ZooKeeper-Jute-3.9.7.zip` |

Apache ZooKeeper 3.9.7 正式轮持续 1,802 秒，397 execs、8 paths、100% stability、0 crash/hang，`cycles_done=0`；逐 testcase 重启 JVM 使吞吐約 0.19 exec/s，按限时初始基线记录。19/19 队列样本通过目标 readiness，共解析 50 个响应，跑后 3 个协议会话收到 27 个成功响应。ZIP 与 SHA-256 已校验；协议实现经验集中记录在本经验库。

## 推荐顺序第 56 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 56 | NATS Core client protocol v1 / NATS Server | 2.15.3 | `56-NATS-Core-2.15.3.zip` |

NATS Server 2.15.3 完成 1,800 秒 AFLNet `-n` 正式轮：2,123 execs、9 cycles、8 paths、100% stability、0 crash/hang；AFL helper bitmap 为 0%，不代表 NATS Go 源码覆盖。8/8 raw queue 样本在独立服务进程中完成回放，共解析 41 个响应事件，所有目标进程以 0 退出；三轮跑后 Core smoke 收到 30 个事件且 listener 关闭。交付 ZIP 与 SHA-256 已校验；随后按精确标签删除 NATS 专用、官方目标和 Debian runtime 镜像。框架经验集中补入本文件夹内的 `基准化经验库.md`，未复制进单项 ZIP。

## 推荐顺序第 57 项：FRRouting BGP-4

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 57 | BGP-4 / FRRouting | 10.7.1 | `57-FRRouting-BGP-10.7.1.zip` |

FRRouting 10.7.1 完成 1,798 秒响应状态轮，2,010 execs、6 paths、100% stability、0 AFLNet crash/hang；helper bitmap 0% 不代表 bgpd 源码覆盖。14 个 raw/KL 队列样本全部通过重置与 readiness，解析 30 个 BGP 回复；跑后三轮 OPEN/KEEPALIVE/UPDATE smoke 通过且 listener 关闭。ZIP 与 SHA-256 已校验。FRR 专用镜像按精确标签清理，共享 Rocky builder 保留供后续构建。框架经验集中记录在 `基准化经验库.md`。


## 推荐顺序第 58 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 58 | DICOM Upper Layer / dcm4che `storescp` | 5.35.2 | `58-dcm4che-DICOM-5.35.2.zip` |

dcm4che 5.35.2 是截至 2026-11-12 最新包含完整 `storescp` 工具的官方工具包版本；独立核心模块索引出现 5.36.0，但不包含该完整 SCP 工具。正式轮 1,800 秒，1,014 execs、5 paths、100% stability、0 crash/hang；5/5 原始队列样本均通过 readiness。跑后三次关联、C-ECHO、C-STORE smoke 通过且 listener 关闭。ZIP/SHA-256 已校验，完成后删除专用及目标基础镜像，保留共享构建器。自动框架经验只维护在中央 `基准化经验库.md`。


## 推荐顺序第 59 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 59 | DICOM Upper Layer / pynetdicom `storescp` | 3.0.4 | `59-pynetdicom-DICOM-3.0.4.zip` |

pynetdicom 3.0.4 与 pydicom 3.0.2 以 PyPI wheel 哈希锁定，正式 AFLNet `-n` 轮 stats 跨度 1,796 秒、1,228 execs、5 paths、2 cycles、100% stability、0 crash/hang；AFL helper bitmap 0% 不代表 Python 源码覆盖。5/5 raw queue 样本通过 readiness，C-ECHO/C-STORE 有效种子各收到 1 个响应 PDU；跑后三轮 C-ECHO/C-STORE smoke 全通过且 listener 关闭。交付 ZIP 101 个文件、8,392,476 字节，SHA-256 `8bccaeef0c37ca801d70ba6d8f0b94258077f8d2e0011da96c5d135fdaa73ead`。验证包后已删除 pynetdicom 专用镜像、Python runtime base tag/digest 别名及两份覆盖的旧构建镜像；共享 Rocky builder 保留。框架经验只维护在中央 `基准化经验库.md`。


## 推荐顺序第 60 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 60 | DNS/TCP / Knot DNS | 3.6.2 | `60-Knot-DNS-3.6.2.zip` |

Knot DNS 3.6.2 的官方源码签名及 SHA-256 已核验；20 秒预检和正式 30 分钟 DNS/TCP 响应状态轮通过。正式 stats 跨度 1,797 秒、1,417 次执行、8 paths、5 cycles、100% stability、0 crash/hang；helper bitmap 0% 不代表 Knot 源码覆盖。18/18 raw/KL 队列样本通过 readiness 并各有一个响应，三轮跑后烟测 9/9 通过且 listener closed。ZIP 129 个文件、6,961,419 字节，SHA-256 `1a26e119ba874e372d2d9bd842aed74fac5aa1934901e437de56e0b640d56c75`。完成首轮 ZIP 校验后已删除 Knot 专用镜像，保留 #61 所需 Ubuntu base、共享 Rocky builder 和通用构建缓存；经验只维护在中央经验库。


## 推荐顺序第 61 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 61 | DNS/TCP / PowerDNS Recursor | 5.4.9 | `61-PowerDNS-Recursor-DNS-5.4.9.zip` |

PowerDNS Recursor 5.4.9 是 2026-11-12 核验时 5.4 支持线最新稳定版；官方发布于 2026-10-26，5.5 仍为 prerelease。正式轮 1,798 秒、2,357 execs、8 paths、7 cycles、100% stability、0 crash/hang；每 testcase 重启服务，吞吐约 1.31 exec/s，helper bitmap 0% 不代表目标源码覆盖。18/18 raw/KL 样本通过 readiness 并各有一个响应（15 NOERROR、3 NXDOMAIN）；跑后三轮 12 个 DNS/TCP 查询通过，listener 确认关闭。最终 ZIP 148 个文件、8,488,467 字节，SHA-256 `7ebc58151ff7e48ad02522fece31e414322662fdefbfbb9eda69ea6bfd1670df`。验证后已删除 PowerDNS 专用镜像和已完成 DNS 基准的 Ubuntu runtime base，保留共享 Rocky builder；自动化框架经验仅维护于中央经验库。


## 推荐顺序第 62 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 62 | DNS/TCP / Unbound | 1.26.2 | `62-Unbound-DNS-1.26.2.zip` |

Unbound 1.26.2 完成 1,800 秒正式轮：1,733 execs、8 response-state paths、5 cycles、100% stability、0 crash/hang；每 testcase 停启服务，吞吐 1.08 exec/s。18/18 队列样本通过 readiness 并收到 DNS 回复，跑后 A/AAAA/MX/NXDOMAIN 12/12 通过且 TCP/5300 listener 关闭。ZIP SHA-256：`67c596798135a8e257c796edf2d6de2dd064b3d872797c5a7ff27b3a567c115c`。

## 推荐顺序第 63 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 63 | DTLS 1.2/UDP / GnuTLS | 3.8.13 | `63-GnuTLS-DTLS-3.8.13.zip` |

GnuTLS 3.8.13 完成精确 1,800 秒 AFLNet 轮：17,529 execs、286 paths、20 variable paths、3 cycles、99.31% stability、7.03% AFL bitmap、0 crash/hang。574 个 raw/KL/IPSM 队列样本中 446 个结构有效，全部完成目标 readiness 并保持存活，共收到 1,397 个响应 datagram/state；128 个变异样本在发送前分类为 DTLS framing parse error，不计作目标异常。跑前/后 smoke 各 3/3 DTLS 握手与 echo 通过，listener 关闭。ZIP SHA-256：`15a8e67c6b225f8a7c6f61aa090883d08d4a1e7c15a266312b4462f0e5ffa84f`。经验仅维护在中央 `基准化经验库.md`。

## 推荐顺序第 64 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 64 | DTLS 1.2/UDP / OpenSSL | 4.1.0 | [OpenSSL 官方源码发布页](https://www.openssl-library.org/source/) | `64-OpenSSL-DTLS-4.1.0.zip` |

OpenSSL 4.1.0 完成 supervisor 限时 1,800 秒的正式轮；AFLNet 最终统计跨度 1,801 秒，18,804 execs、314 paths、104 variable paths、27 cycles、95.27% stability、25.46% instrumented bitmap、0 crash/hang。完整 636 样本回放分类为 418 条有效 DTLS record streams 和 218 条结构畸形输入；前者全部到达 readiness，共解析 404 个 response datagrams、1,167 个 response states。有效输入中 134 个会话以预期 return code 0 结束，284 个目标继续存活。跑前后 3/3 DTLS 握手与反向 echo 通过，listener 关闭；精确专用镜像已在包验收后删除。ZIP 61,649,360 bytes，SHA-256 `831fdac0737dc3fdea6bca5c6c55417776a0904043957468ee37b2e08420e6e6`。自动框架经验只加入本中央经验库。


## 推荐顺序第 65 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 65 | DTLS 1.2/UDP / wolfSSL | 5.9.4 | [wolfSSL v5.9.4-stable](https://github.com/wolfSSL/wolfssl/releases/tag/v5.9.4-stable) | `65-wolfSSL-DTLS-5.9.4.zip` |

wolfSSL 5.9.4 正式轮正好 1,800 秒：17,238 execs、85 paths、26 cycles、100% stability、3.43% AFL bitmap、0 crash/hang。176 个 raw/KL 队列项均分类对账，16 个严格 DTLS 1.2 framing 样本全部完成 readiness、收到响应且目标存活；160 个结构错误样本在发送前分类。跑前后各 3/3 握手与 echo smoke 通过，campaign 和回放后 listener 均关闭。AFL bitmap 来自插桩版 wolfSSL、示例服务与 libwolfssl，不等于源码行覆盖。独立 ZIP SHA-256：`6092eb8334f69e38bdbae2c45ee85dfa2103c0a86c8c0d5a84b91e4326c74b36`；专用镜像已按精确 tag 删除。自动化经验仅汇入中央经验库。

## 推荐顺序第 66 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 66 | HTTP/2 / Apache HTTP Server `mod_http2` | 2.4.71 | [Apache HTTP Server 官方下载页](https://httpd.apache.org/download.html) | `66-Apache-HTTP2-2.4.71.zip` |

Apache HTTP Server 2.4.71 的正式 h2c 直连轮为 1,801 秒、5,924 execs、115 paths、36.74% stability、9.81% AFL bitmap、0 unique crash 和 3 AFLNet hang classifications。115/115 队列均完成独立进程回放、目标存活并清理退出，记录 243 个 HTTP/2 response frames；3 个 hang 样本均为无效 HTTP/2 preface，收到 HTTP/1.1 400 后目标仍存活，非服务进程 hang。低稳定度和 `libnghttp2` 未插桩的覆盖限制均保留。跑前后严格 h2c smoke、监听器关闭、独立 ZIP/SHA-256 校验通过，Apache 专用镜像按精确 tag 清理。经验仅汇入中央 `基准化经验库.md`。


## 推荐顺序第 67–73 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 | 状态 |
|---:|---|---:|---|---|
| 67 | QUIC / Cloudflare quiche | 0.30.0 | `67-Cloudflare-quiche-QUIC-0.30.0.zip` | 已完成 |
| 68 | QUIC / Google QUICHE | main@23e525e | `68-Google-QUICHE-QUIC-main-23e525e.zip` | 已完成 |
| 69 | QUIC / LiteSpeed LSQUIC | 4.11.1 | `69-LSQUIC-QUIC-4.11.1.zip` | 已完成 |
| 70 | QUIC / Microsoft MsQuic | v2.6.4 | `70-MsQuic-QUIC-v2.6.4.zip` | 需复核稳定性 |
| 71 | QUIC / ngtcp2 | v1.26.0 | `71-ngtcp2-QUIC-1.26.0.zip` | 已完成 |
| 72 | QUIC / OpenSSL | 4.1.0 | `72-OpenSSL-QUIC-4.1.0.zip` | 需复核稳定性 |
| 73 | QUIC / picoquic | v2026.11.12.36f49b7 | `73-Picoquic-QUIC-v2026.11.12.36f49b7.zip` | 已完成 |
| 74 | QUIC / quic-go | v0.65.0 | `74-quic-go-QUIC-v0.65.0.zip` | 已完成 |

第 67–69 项的正式轮分别记录 11,557/148/98.49%、11,675/87/99.40% 和 11,647/95/99.80%（execs/paths/stability），均无 unique crash/hang；每项都完成有效 Initial smoke、队列回放、listener 检查、独立 ZIP CRC/SHA-256 校验和专用镜像清理。三项均只覆盖 QUIC Initial 与首个服务器响应，不代表完整 TLS 或 HTTP/3 会话。

第 70 项 MsQuic v2.6.4 完成 1,800.072 秒、12,234 execs、273 paths、60.86% stability 和 7.04% bitmap feedback，0 unique crash/hang；尽管预检和逐样本回放通过，AFLNet 报告 instrumentation output varies across runs，因此列为“需复核稳定性”，不把限时完成等同稳定通过。其 273 个队列输入均启动、目标存活并释放 listener，265 个静默无响应。

第 71 项 ngtcp2 v1.26.0 正式轮 1,800.067 秒、11,575 execs、53 paths、97.78% stability、7.26% AFL bitmap，0 unique crash/hang；53/53 队列输入均通过独立进程回放并释放 listener，其中 39 个无响应、3 个返回 Initial、6 个返回 short-header、5 个返回 Version Negotiation。候选 ZIP CRC/SHA 通过后删除了 241 MB 专用镜像；共享基础镜像和构建缓存保留，未执行全局 prune。自动化框架经验仅追加在中央 `基准化经验库.md`，没有打包进任何单协议 ZIP。

第 72 项 OpenSSL 4.1.0 的 QUIC 正式轮持续 1,800.065 秒：11,483 execs、64 paths、19.81% stability、4.41% AFL bitmap、1 variable path、0 unique crash/hang。60 秒预检稳定性为 100%，但正式轮触发稳定性复核门槛，故不标记为稳定通过。64/64 队列样本均启动目标、输入后存活、受控退出并释放 UDP/4433；36 个无响应、19 个返回 Retry、9 个返回 Version Negotiation。有效 Initial 的跑前、跑后三次 smoke 均收到 107-byte Retry。首次预检因 AFLNet runtime 缺少 `libcgraph.so.8` 以 127 退出；补入 `libcgraph8` 并对最终镜像里的 AFLNet 与目标执行 `ldd` 检查后，重跑预检和正式轮通过。候选 ZIP CRC/SHA 校验通过后删除了 180 MB 专用镜像；共享镜像与构建缓存保留。自动化经验只记录于中央 `基准化经验库.md`，没有打入单协议 ZIP。

第 73 项 picoquic `v2026.11.12.36f49b7` 完成 1,800.066 秒正式轮：11,322 execs、48 paths、98.96% stability、1.25% AFL bitmap、6 variable paths、0 unique crash/hang。48/48 队列样本均启动目标、输入后存活、受控退出并释放 UDP/4433；33 个无响应、1 个返回 Initial、7 个返回 short-header、7 个返回 Version Negotiation。三次有效 Initial smoke 均收到 51-byte Initial 响应。首次预检因 AFLNet runtime 缺少 `libcgraph.so.8` 退出 127，保留失败证据；补入 `libcgraph8` 并检查 AFLNet 与目标 `ldd` 后预检和正式轮通过。ZIP CRC/SHA 校验通过后删除了约 155 MB 专用镜像，并保留共享基础镜像和构建缓存。该条目的框架经验只加入中央 `基准化经验库.md`。
第 74 项 quic-go v0.65.0 使用 Go 1.27.4 原生 fuzz 后端测试 `internal/wire.FuzzHeaderParser`。预检 60.092 秒、2,253,899 次执行；正式运行 1,800.015 秒、63,490,835 次执行，新增 51 个 interesting inputs（总计 68），Go 测试退出码为 0 且没有 FAIL/panic。此目标是进程内解析器，不启动 UDP 服务；Go 原生 fuzz 没有 AFLNet stability/bitmap 字段，因此不填充这些不适用指标，也不伪造服务 readiness 或队列网络回放结果。版本锁、日志、原生 corpus 与验收记录在独立 ZIP；经验仅汇总在中央 `基准化经验库.md`。


## 推荐顺序第 75 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 75 | SIP / PJSIP (`pjproject`) 进程内 parser | 2.17 | `75-PJSIP-SIP-2.17.zip` |

PJSIP 2.17 的原生 `tests/fuzz/fuzz-sip.c:LLVMFuzzerTestOneInput` 目标完成正式 libFuzzer/ASan 运行：引擎 elapsed 1,865 秒、外层 wall time 1,872 秒、7,840,988 executions、24,710 new inputs、1,519 covered edges、6,843 features、峰值 RSS 532 MB，退出码 0，无 sanitizer/crash 标记。最终镜像 smoke 为 11 秒、115,149 executions、1,385 edges、4,234 features。目标是进程内 SIP parser，不启动 SIP listener；结果不套用 AFLNet stability、bitmap 或网络 replay 指标。独立 ZIP CRC 与 SHA-256 校验通过，摘要 `e8052c1cdf6cdfe2fbb00bd6aae85e191432381eb9eafb8095fd1b6e5b7e2a30`；精确项目镜像在包校验后删除。自动化框架经验只汇入中央 `基准化经验库.md`。

## 推荐顺序第 76 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 76 | SMB2/3 / Impacket 进程内结构解析 | 0.13.1 | [Fortra 官方 release](https://github.com/fortra/impacket/releases)、[PyPI 0.13.1 源码包](https://pypi.org/project/impacket/0.13.1/) | `76-Impacket-SMB-0.13.1.zip` |

截至 2026-11-13 核验 Impacket 0.13.1 为最新稳定发布；上游 PyPI sdist SHA-256 为 `ed91c802b6beff6546afd2262942bc1a188b4671fb91ec751d46a1d66d28c2cf`。使用 Atheris 3.1.0 / LLVM libFuzzer 对 `impacket.smb3structs` 的 SMB2/3 frame、command structures、selected contexts 与 transform headers 做进程内解析模糊测试；不启动 SMB server，也不覆盖 SMB1、认证交换或网络服务交互。60 秒预检通过；正式引擎运行 1,801 秒、555,056 executions、304 new units、184 Python coverage edges、1,071 features、峰值 RSS 50 MB、153 个保存语料文件，退出码 0，机器指标失败标记为空。原始日志中的三个可选 `__sanitizer_*` callback 警告已保留；本 profile 不声称启用 ASan。AFLNet stability/bitmap、服务 readiness/listener 和 network replay 均标为不适用。独立 ZIP CRC 通过，SHA-256 为 `e655b3e9e2f26ee2462ff823bb39e4d776d5b24be1abd79c7fbe804e08cba6fe`。候选 ZIP 校验后确认零容器引用，再按精确 image ID 删除 319,371,732-byte 专用镜像；未执行全局 prune。框架经验只写入中央 `基准化经验库.md`，没有打进单协议 ZIP。


## 推荐顺序第 77 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 77 | SMTP / Postfix `smtpd` parser | 3.11.7 | `77-Postfix-SMTP-3.11.7.zip` |

Postfix 3.11.7 正式 AFLNet 轮持续 1,800 秒，2,877 execs、8 paths、100% stability、0.01% bitmap、0 crash/hang、4 new IPSM paths。这里 bitmap 仅代表 AFLNet helper feedback；单独 gcov 报告为 14.3% lines、20.1% functions、10.0% branches。20/20 replay 样本完成 SMTP greeting 和连接，89 条请求获得响应，其中 3 笔 DATA 事务均通过 354 并收到最终 250；0 timeout/connection error，目标存活且干净退出。初始回放工具未识别 AFLNet `-E` 文件的 u32 little-endian 长度前缀，发现后修正 decoder 并重放全队列；最终 ZIP 含纠正记录和复验结果。ZIP CRC/SHA-256 已验证。后续镜像盘点发现两张由 Postfix 重建留下的未标记镜像，确认历史、零容器引用后按 ID 删除；未执行全局 prune。清理记录已纳入最终 ZIP。框架经验集中记录在中央 `基准化经验库.md`，没有打入单协议 ZIP。

## 推荐顺序第 78 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 78 | SSH / libssh server parser（socketpair in-process） | 0.12.2 | `78-libssh-SSH-0.12.2.zip` |

libssh 0.12.2 正式 libFuzzer 轮为 1,801 秒、1,242,579 executions、5,297 new inputs、3,278 coverage counters、10,056 features、689 exec/s、526 MB peak RSS，退出码0，无 ASan/UBSan 错误。结果来自上游 `ssh_server_fuzzer`，在进程内通过 socketpair 驱动 SSH server parser/state machine，不启动 TCP listener；因此 AFLNet stability/bitmap、服务 readiness 和网络 queue replay 不适用。源码 GPG 签名和 SHA-256、预检、build lock、语料与正式日志在独立 ZIP；ZIP CRC/SHA-256 校验后删除709 MB专用镜像，未执行全局 prune。自动化经验只记在中央 `基准化经验库.md`。

## 推荐顺序第 79 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 79 | TLS / BoringSSL `fuzz/server.cc` | 0.20261105.0 | `79-BoringSSL-TLS-0.20261105.0.zip` |

BoringSSL `0.20261105.0`（tag commit `3dc4b63808921e914a3fb1fa61869abc3938781b`）使用上游 `fuzz/server.cc` libFuzzer target 完成正式 1,800 秒轮：4,110,930 executions、10,059 new units、9,859 coverage counters、34,011 features、2,277 exec/s、峰值 RSS 484 MB，退出码 0，无 ASan 错误或 artifact。目标在进程内处理变异 TLS server 输入，不启动网络 listener；libFuzzer cov/ft 不等于服务端就绪度、AFLNet stability 或源码行覆盖。该 fuzz 构建模式会弱化部分生产加密约束，限制、4096-byte 上游 max_len 建议、source lock 与原始证据均在独立 ZIP。候选包 CRC/SHA 校验后按精确 ID 清理 1.35 GB 专用镜像，未执行全局 prune；经验仅汇入中央 `基准化经验库.md`。


## 推荐顺序第 80 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 80 | TLS / Mbed TLS `fuzz_server` 进程内 server parser | 4.2.0 | `80-Mbed-TLS-TLS-4.2.0.zip` |

Mbed TLS 4.2.0 使用官方 `programs/fuzz/fuzz_server.c` 与 `programs/fuzz/corpuses/server` 完成 libFuzzer/ASan 正式轮：1,801 秒、3,692,856 executions、1,587 new units、`cov=1984`、`ft=4004`、680 MiB 峰值 RSS，退出码 0，无 crash artifact 或 sanitizer 报告。另对 569 个最终输入做只读 merge/replay，全部处理完成并退出 0。该目标是进程内 TLS server parser，不启动 TCP listener；日志保留外部 symbolizer 路径警告，镜像记录也注明 Ubuntu APT 依赖未按快照锁定。独立 ZIP CRC/SHA-256 通过后，按精确 image ID 删除 1,207,096,166-byte 专用镜像，零容器引用，tag/ID 均已消失；后续按 inspect/history 精确删除两张无容器引用的 Mbed TLS 4.2.0 未标记 BuildKit 镜像（各约 1.2 GB），并确认 `ubuntu:24.04` 仍保留；没有全局 prune。自动化经验只加入中央 `基准化经验库.md`，不在单协议包中另放经验条目。


## 推荐顺序第 81 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 81 | IKEv2 / Libreswan Pluto UDP parser | 5.4.1 | 81-Libreswan-IKEv2-5.4.1.zip |

Libreswan 5.4.1 基于上游 fuzzer-ikev2-01 SA_INIT header template 完成 1,800 秒确定性 UDP/500 运行：1,367 个输入、579,152 字节、1,367/1,367 UDP/500 readiness、1,367/1,367 输入后进程存活、0 crash。每个报文只变异 body 并重算长度，所有包和 sidecar 的 SHA、种子来源、header 与 length 均复核通过。该 runner 无 coverage feedback，故 coverage/AFLNet stability/bitmap 不适用。候选 ZIP CRC/SHA 通过且零容器引用后，按精确 ID 删除 695,558,887-byte 专用镜像，image ID/tag 已消失；后续盘点又精确删除一个失败构建容器和其 545,617,758-byte 未标记中间镜像，Docker 同时清掉无引用的中间父层，Ubuntu 24.04 标签仍保留；均有清理前后证据，未执行全局 prune。自动化框架经验只汇总在中央 基准化经验库.md。

## 推荐顺序第 82 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 82 | IKEv2 / strongSwan `fuzz_ike` 进程内 parser | 6.1.0 | `82-strongSwan-IKEv2-6.1.0.zip` |

strongSwan 6.1.0 完成 1,801 秒 libFuzzer/ASan 正式轮：83,372,078 executions、6,256 new units、`cov=810`、`ft=3239`、46,292 exec/s、825 MiB peak RSS，exit 0，无 ASan error 或 crash artifact。1,051 个最终语料全部 merge/replay 退出 0。该 target 是进程内 IKEv2 parser，不启动 daemon；AFLNet stability/bitmap 与网络 readiness/replay 不适用。日志保留 `%N` printf interceptor 和缺少 llvm-symbolizer 的 warning；Docker APT 包未按 snapshot 锁定。CRC/SHA-256 通过后移除本任务创建的四个精确 image ID 和 strongSwan 标签，零容器引用，未执行全局 prune。自动化经验只加入中央 `基准化经验库.md`。


## 推荐顺序第 83 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 83 | Kerberos / Apache Kerby `KrbCodec.decodeMessage` 进程内 parser | 2.1.2 | `83-Apache-Kerby-Kerberos-2.1.2.zip` |

Apache Kerby 2.1.2 使用 Jazzer v0.30.0 单 CPU 完成 1,801 秒正式轮（外层 1,805 秒）：141,803,002 executions、5,814 new units、`cov=797`、`ft=2,858`、78,735 exec/s、841 MiB peak RSS；399 项语料 merge 为 315 项，merge 后 `cov=801`、`ft=2,865`。正式运行退出码 0，但 harness 对已复现的空输入、GeneralizedTime 与 ASN.1 flags 异常做精确过滤并逐类计数，因此不宣称“无崩溃”；其他异常仍 fail-fast。该 target 是进程内 Java decoder，不启动 KDC 服务，AFLNet 和网络 readiness/replay 不适用。ZIP 中保留诊断轮、finding、过滤计数和清理证据；自动化经验只汇总在中央 `基准化经验库.md`。


## 推荐顺序第 84 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 84 | Kerberos / Heimdal KDC AS-REQ、TGS-REQ ASN.1 进程内 parser | 7.8.0 | `84-Heimdal-Kerberos-7.8.0.zip` |

Heimdal 7.8.0 使用 Clang 17、libFuzzer 与 ASan 完成 1,801 秒正式轮：230,773,685 executions、1,714 new units、`cov=663`、`ft=1127`、612 MiB 峰值 RSS，退出码 0，无 OOM 或 sanitizer/crash artifact。361 个正式语料文件经独立 merge/replay 后留存 291 项，退出码 0。目标直接调用 `decode_AS_REQ` 与 `decode_TGS_REQ`，不启动 KDC 服务；`cov/ft` 是 libFuzzer counters/features，不是源码行覆盖。四个种子来自 Apache Kerby 2.1.2 官方 codec tests，保留目标实际消费的 DER 字节。构建只覆盖 decoder 所需依赖闭包；上游全量构建遇到独立的可选 `libkrb5` 链接错误，详细依据和限制在 ZIP 内。校验 ZIP 后按精确 ID 删除 Heimdal 容器和镜像，保留共享 Ubuntu 基础镜像；定向 BuildKit 清理回收 79.95 MB，仍有部分专用缓存记录留存，未执行全局 prune。自动化经验只汇总在中央 `基准化经验库.md`。


## 推荐顺序第 85 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 85 | Kerberos / MIT Kerberos `fuzz_asn` ASN.1 parser | 1.22.3 | [MIT Kerberos 1.22.3](https://web.mit.edu/kerberos/krb5-1.22/krb5-1.22.3.html) | `85-MIT-Kerberos-ASN1-1.22.3.zip` |

MIT Kerberos 1.22.3 使用上游 `src/tests/fuzzing/fuzz_asn.c` 与 libFuzzer/ASan 完成 1,801 秒正式轮：42,065,947 executions、1,685 new units、`cov=1328`、`ft=2790`、23,356 exec/s、528 MiB peak RSS，退出码 0。72 个 MIT 官方原始 ASN.1 样本作为初始 corpus；401 个最终输入经独立 merge/replay 后留存 318 项并退出 0。首次正式尝试出现一个 libFuzzer timeout 并以 70 退出；该轮作为 incomplete 诊断单独保留、没有纳入正式指标。对应输入在相同 timeout 下的五次独立复放均于 1–2 ms 完成，未复现；因此不报告为已确认缺陷。隔离重跑完整通过且无 crash/sanitizer artifact。目标是进程内 ASN.1 parser，不启动 KDC；`cov/ft` 不是源码行覆盖或网络服务指标。ZIP 包含种子、上游签名与源码、运行/复验日志、构建锁和验收记录；框架经验仅在中央经验库。SHA-256：`5823bd343a8f7ac28f4096c59754a9793c0ae7d892e74c437b5b566eb286833c`。

## 推荐顺序第 86 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 86 | HTTP/WebSocket / libwebsockets `test-server` `dumb-increment-protocol` | 5.0.0 | [libwebsockets v5.0.0](https://github.com/warmcat/libwebsockets/tree/v5.0.0) | `86-libwebsockets-WebSocket-5.0.0.zip` |

libwebsockets 5.0.0 完成 1,800 秒 AFLNet dumb-mode 正式轮：7,109 executions、13 个 HTTP response paths（2 个新增）、100% stability、0 crash/hang；`bitmap_cvg=0%` 不代表目标代码覆盖。跑前、跑后 WebSocket Upgrade smoke 均通过。13/13 个 raw queue 样本在独立服务进程中成功送入且目标存活，收到 2,548 bytes、0 transport error。将数值地址传给上游 `-i` 的启动配置会在任何 fuzz 输入之前触发可复现 ASan 越界；5 次独立重放确认后，基准采用隔离容器内 `-i lo`，没有修改上游代码。第一轮 1,518 秒未完成，单独保留为诊断；正式指标只取完整重试。专用容器和镜像在结果封包并校验后精确删除。自动化经验集中更新在中央经验库。单项 ZIP SHA-256：`3f9aa23cc5489ee6615279d6d0bb29744169e04e1b8055b5371f1d40e8a6dc9d`。


## 推荐顺序第 87 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 87 | WebSocket / uWebSockets `WebSocketProtocol::consume()` parser | v20.81.0 | https://github.com/uNetworking/uWebSockets/tree/v20.81.0 | `87-uWebSockets-WebSocket-v20.81.0.zip` |

uWebSockets v20.81.0 完成 1,801 秒 libFuzzer/ASan 正式轮：517,733,331 executions、15,083 new units、`cov=153`、`ft=1092`、287,469 exec/s、757 MiB peak RSS，退出码 0；13 个 manifest 锁定种子经干净预检后进入正式 corpus。独立 merge/replay 处理 607 项并退出 0；跑后 1,000-run smoke 通过。目标是进程内 WebSocket frame parser，不涉及 HTTP Upgrade、网络 listener 或应用回调。ZIP CRC/SHA-256 通过后，已按精确 ID 删除正式和排除尝试的两个容器及 858,131,121-byte 专用镜像，没有全局 prune。单项 ZIP SHA-256：`d4028f270ac18077a8d2cac63c097ff34fc657fff124c64728fbd4d2574221eb`。


## 推荐顺序第 88 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 88 | WebSocket / WebSocket++ `hybi13` server processor and HTTP request parser | 0.8.2 | [WebSocket++ official releases](https://github.com/zaphoyd/websocketpp/releases) | `88-WebSocketPP-WebSocket-0.8.2.zip` |

WebSocket++ 0.8.2 完成 1,801 秒 libFuzzer/ASan 正式轮：33,213,955 executions、15,612 new units、`cov=784`、`ft=3498`、18,441 exec/s、574 MiB peak RSS，退出码 0。初始 12 个 manifest 种子经预检确认；893 个正式 corpus 文件独立 merge/replay 后保留 625，跑后 1,000-run smoke 通过且正式语料哈希未变化。目标在进程内处理 HTTP Upgrade 与 WebSocket frames，不启动 network listener。首轮 smoke 暴露上游 HTTP parser 会为畸形 header 抛出已文档化的 `http::exception`；harness 只在解析入口捕获此类正常拒绝，原始诊断保留在包内。日志的 symbolizer 路径警告已单独说明，没有 ASan 报告或 crash artifact。最终 ZIP 校验后按精确 ID 删除正式容器和 1,013,681,468-byte 专用镜像，无全局 prune。单项 ZIP SHA-256：`949e22a3a70ae1ccfe4c5464189107607da7fb008ff6aa4f42b0958a4b5646dd`。


## 推荐顺序第 89 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 89 | WebSocket / Python `websockets.frames.Frame.parse(mask=True)` | 17.4 | [websockets on PyPI](https://pypi.org/project/websockets/) | `89-python-websockets-WebSocket-17.4.zip` |

Python websockets 17.4 为 2026-11-16 核验的 PyPI 最新稳定版。Atheris 3.1.0 在锁定 CPython 3.14.4 环境中完成 1,801 秒正式轮：37,284,255 executions、747 new units、`cov=79`、`ft=415`、20,701 exec/s、56 MiB peak RSS，退出码 0。14 个固定种子由目标版本的 `Frame.serialize(mask=True)` 产生并通过 SHA-256 manifest 核验；正式语料 111 项经有效 merge/replay 后留存 55 项，1,000-run 跑后 smoke 通过且正式语料未被修改。首次 merge 的状态码虽为 0，实际子进程因权限和 venv PATH 未配置而失败；两次无效结果与门禁修正保留在包内，最终验收要求 merge 成功摘要、无子进程异常且有非空输出。目标仅为进程内 frame parser。ZIP 校验后按精确 ID 删除正式容器和 159,837,625-byte 专用镜像，无全局 prune。自动化经验只集中维护于 `基准化经验库.md`。 单项 ZIP SHA-256：`d96f3bc49bb6c133d2ce8b6ea0516c844f6f941d5fe5741fcf37cf4a09ff631d`。


## 推荐顺序第 90–97 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 90 | Telnet / GNU Inetutils server | 2.8 | `90-GNU-Inetutils-Telnet-2.8.zip` |
| 91 | Telnet / telnetlib3 asyncio server | 5.0.2 | `91-telnetlib3-Telnet-5.0.2.zip` |
| 92 | RFB / LibVNCServer parser | 0.9.15 | `92-LibVNCServer-RFB-0.9.15.zip` |
| 93 | TFTP / dnsmasq server | 2.93 | `93-dnsmasq-TFTP-2.93.zip` |
| 94 | TFTP / tftp-hpa standalone server | 7.2 | `94-tftp-hpa-TFTP-7.2.zip` |
| 95 | FTP / troglobit/uftpd server | 2.17 | `95-troglobit-UFTPD-FTP-2.17.zip` |
| 96 | AMQP / Apache Qpid Proton C connection-driver parser | 0.41.1 | `96-Apache-Qpid-Proton-AMQP-0.41.1.zip` |
| 97 | CoAP / aiocoap `Message.decode` datagram parser | 0.4.17 | `97-aiocoap-CoAP-0.4.17.zip` |

GNU Inetutils Telnet 2.8 完成 1,801 秒 AFLNet/TCP 正式轮：7,848 executions、357 paths、95.05% stability、1.79% feedback bitmap，零 crash/hang；357 项 queue 均完成回放，服务存活且零传输错误。telnetlib3 5.0.2 使用 Atheris 3.1.0 与内存 asyncio transport 完成 1,871 秒正式轮：3,326,011 executions、`cov=2024`、`ft=6935`、1,847 个 corpus 项；37 个 timeout 候选被独立复放，未混入 crash/OOM 分类。LibVNCServer 0.9.15 使用上游 `test/fuzz_server.c` 与 libFuzzer/ASan 完成 1,801 秒正式轮：4,265,804 executions、`cov=640`、`ft=2773`；12 个 manifest seeds、独立 queue replay 和 1,000-run smoke 均通过。dnsmasq TFTP 2.93 完成 AFLNet/UDP 正式轮；AFLNet 的 `start_time` 至 `last_update` 为 1,796 秒（用户确认足够），13,214 executions、195 queue 项、100% stability、1.91% feedback bitmap，零 crash/hang。后置回放对 195 项全部分类，194 个 UDP payload 成功发送，1 个超过 IPv4 UDP 上限而在传输层拒绝；目标存活、有效 RRQ 后置 smoke 和 11 个种子哈希均通过。TFTP 的 `bitmap_cvg` 为 AFLNet feedback，不是源码覆盖。四项专用容器/镜像在包校验后按精确 ID 清理；经验集中维护于中央 `基准化经验库.md`。dnsmasq ZIP SHA-256：`f48988812e624314eac798aafac9c6a9dc0225f783c2bb4fa68e9fc9de2ef5b0`。

tftp-hpa TFTP 7.2 完成单次 1,801.023 秒 AFLNet/UDP 正式轮：13,206 executions、119 queue 项、108 paths found、11 cycles、86.58% stability、1.14% AFLNet feedback bitmap，零 unique crash/hang。91 项被 AFLNet 标记为 variable behavior，原因未查明，作为未解释的稳定度限制保留。正式轮后修正 replay 对超长 UDP 输入的分类并复验全队列：119 项均有记录，117 项已发送，2 项超过 IPv4 UDP 上限而在传输层拒绝，其余无传输/响应错误，服务存活；后置 RRQ smoke 和 11 个种子哈希通过。外层命令在正式轮结束后因旧 replay 脚本处理超长报文失败；只修正后处理并复验，没有重跑 fuzz。ZIP 含源码、11 个种子、预检/正式结果、构建调整和清理证据；经验仅汇总在中央经验库。单项 ZIP SHA-256：`ab38ca8b9ad334de8e87a92ff5fa33a30d81ad60522bb87081fb88314b94cbfb`。

UFTPD FTP 2.17 完成单次 1,800.043 秒 AFLNet/TCP 轮：16,045 executions、201 paths、70.30% stability、0.87% AFLNet feedback bitmap，in-run unique crash/hang 均为 0。8 个种子、前后 FTP smoke 通过；跑后逐例回放发现 19 个 LeakSanitizer 退出（12 种签名）和 1 个 SIGPIPE，另有 91 项畸形会话超时/连接提前关闭，因此结果明确保留为有异常发现且 stability 偏低的基准。修复的是 replay 后处理，未重跑正式轮。包内含种子、队列、复现输入、诊断、镜像精确清理记录；ZIP CRC/SHA-256 校验通过，专用镜像已按精确 ID 删除，经验只汇总在中央经验库。ZIP SHA-256：`9daac8512c1fabe855551ba70c0f96987a749b2620aab8b9faab63b12d0d199c`。

Apache Qpid Proton C 0.41.1 使用上游 `c/tests/fuzz/fuzz-connection-driver.c` 与 libFuzzer/ASan 完成单次 1,801.150 秒正式轮：24,722,767 executions、`cov=5792`、`ft=12379`、13,727 exec/s、466 MiB 峰值 RSS，退出码 0。8 个协议种子预检通过；正式语料 4,521 项独立回放无失败、超时或 sanitizer 报告。本目标覆盖 AMQP 1.0 connection-driver parser，不代表完整 broker/server 端到端测试。ZIP CRC/SHA-256 校验后按精确 ID 清理专用镜像；镜像不存在且没有残留容器，未执行全局 prune。单项 ZIP SHA-256：`11879fb607abb62310a5e7195bca180980001e1cd78ed4da7177d4346cca6f41`。


aiocoap CoAP 0.4.17 使用 Atheris 3.1.0 完成 1,821.890 秒 measured formal run：4,902,548 executions、2,698 exec/s、620 new units、`cov=64`、`ft=323`、2,061 MiB 峰值 RSS，退出码 0。8 个种子预检通过；121 个落盘语料和4个 slow-unit 产物复放均无异常。4个慢样本分别复放5次，最大0.000126秒，未复现慢路径；早期中断轮和默认2 GiB RSS watchdog 截断轮作为诊断保留，不计入正式结果。Python/Atheris 目标不报告 ASan；完整范围及限制见 `97-aiocoap-CoAP-0.4.17.zip` 的 `ACCEPTANCE.md`。ZIP CRC/SHA-256 校验后按精确 ID 删除正式镜像、3个 aiocoap 匿名构建镜像及2个退出容器；未执行全局 prune。单项 ZIP SHA-256：`54615545cc1fa59a357adb95ef86291f7e8dad9c0e8a8b16ad11124a8ab99ef7`。


## 推荐顺序第 98–105 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 98 | CoAP / Eclipse Californium | 3.14.0 | `98-Eclipse-Californium-CoAP-3.14.0.zip` |
| 99 | CoAP / libcoap | 4.3.5 | `99-libcoap-CoAP-4.3.5.zip` |
| 100 | DHCPv4 / dnsmasq | 2.93 | `100-dnsmasq-DHCPv4-2.93.zip` |
| 101 | Redis/RESP / Dragonfly | v2.1 | `101-Dragonfly-RESP-v2.1.zip` |
| 102 | Redis/RESP / Microsoft Garnet | v2.2.13 | `102-Garnet-RESP-v2.2.13.zip` |
| 103 | Redis/RESP / KeyDB | v6.3.4 | `103-KeyDB-RESP-v6.3.4.zip` |
| 104 | Redis/RESP / Valkey | 9.1.3 | `104-Valkey-RESP-9.1.3.zip` |
| 105 | Memcached binary KV / Couchbase Server | 8.0.3 | `105-Couchbase-Memcached-8.0.3.zip` |

第 98–99 项是进程内 CoAP datagram/PDU parser 基线，不代表完整网络服务或 CoAP 会话状态机覆盖；Jazzer/libFuzzer 的 `cov`、`ft` 是引擎反馈计数，不是源码行覆盖。第 100 项 dnsmasq DHCPv4 与 #93 TFTP 使用不同端口、种子和适配 profile，队列逐项分类，不能合并计数。

第 101 项 Dragonfly v2.1（官方 Latest；commit `1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85`）完成累计 1,823 秒 AFL++ 运行，按四段日志与最终 `fuzzer_stats.run_time` 对账；502/502 队列回放和 RESP2/RESP3 跑后 smoke 通过，0 crash/hang。稳定性仅 39.21%、`cycles_done=0`，因此结论为探索性且稳定性待复核，不作稳定覆盖比较。单项 ZIP SHA-256：`2763f29a448000ae5417c9a280bd8ef8b5e49236a66bed92ec70fc6d4713874a`。经验条目集中维护在 `基准化经验库.md`，不放进协议 ZIP。

## 推荐顺序第 102 项：Redis/RESP / Microsoft Garnet

| 推荐顺序 | 协议/实现 | 上游版本 | 独立交付包 |
|---:|---|---:|---|
| 102 | Redis/RESP / Microsoft Garnet | v2.2.13 | `102-Garnet-RESP-v2.2.13.zip` |

正式轮按 AFLNet 的 `AFLNET_MUTATION_START` marker 计满 1,800.042 秒，831 executions、48 paths、0 crash、43 hang candidates。全部 134 个队列样本经 6 秒接收窗复放；25 项仍无响应、29 项连接关闭/重置，所有目标进程均存活。43 个 hang 候选也逐个在新进程中复放，均仍无响应但进程存活；40 个首个请求无法解析为完整 RESP 帧，另 3 个是 response-shaped 或 malformed 请求。因此不把这些记录成已确认崩溃。AFLNet 是黑盒状态反馈，本项不报告源码覆盖。矩阵第 102 项已更新为 v2.2.13；自动化经验只写入中央 `基准化经验库.md`。
## 推荐顺序第 103 项：Redis/RESP / KeyDB v6.3.4

| 推荐顺序 | 实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 103 | Snap Inc. KeyDB Redis/RESP server | v6.3.4 | https://github.com/Snapchat/KeyDB/releases/tag/v6.3.4 | `103-KeyDB-RESP-v6.3.4.zip` |

正式 AFLNet mutation timer 实测 1,800.085 秒；709 executions、60 paths、0 unique crash、29 unique hang candidates、100% reported stability、0% bitmap helper。AFLNet 使用黑盒响应状态反馈，不报告 KeyDB 源码覆盖。170 项队列在 6 秒响应窗下全部复放，376 条请求、347 条响应；29 项出现无响应/EOF 事件但目标进程均存活。29 个 hang candidates 独立复放后全部仍在 6 秒内无响应，KeyDB 进程 29/29 存活，未确认崩溃或缺陷。三轮 RESP2/RESP3 跑后 smoke 及 17 个种子哈希通过。计时依据、分类和运行时锁见独立 ZIP；自动化框架经验仅集中维护于 `基准化经验库.md`。

单项 ZIP SHA-256：`75a6b63d2a5f0ef34c1ee98a687810e1b2e8671dfb3c2eb33a0e3a57a4bb3ea9`。CRC 与包内 SHA-256 均已复核；随后按精确 image ID 清理 214 MB 的 KeyDB 专用镜像，未使用全局 prune。

## 推荐顺序第 104 项：Redis/RESP / Valkey 9.1.3

正式 AFLNet mutation timer 从 `AFLNET_MUTATION_START` 锚定，实测 1,800.160 秒；587 executions、45 paths、0 crash、60 hang candidates。125 个队列样本全部在新进程中以 6 秒响应窗回放（270 条请求、222 条响应）；60 个候选中 59 个在窗口内无响应、1 个收到响应，目标进程 60/60 存活。17 个固定种子哈希、三轮 RESP2/RESP3 跑后 smoke 均通过。这里是黑盒响应状态反馈，没有源码覆盖率。预检遇到的空候选 triage 误报已修复，错误运行和修复后完整预检都留证。专用镜像已在封包校验后按精确 image ID 删除；包内含运行证据，自动化经验仅汇入中央 `基准化经验库.md`。单项 ZIP SHA-256：`8908b8f4d6a6af7653d907b599fa89ed3e0baccbfa49a124a37734baedcb5165`。校验后按精确 image ID 删除 #109/#110 共用 r0/r1 镜像并回收 1.256 GB builder cache；主机可用空间从约 19 GB 增至约 21 GB，清理证据随 ZIP。

独立交付包：`104-Valkey-RESP-9.1.3.zip`。

单项 ZIP SHA-256：`da21597da79918785b50d237e1c6b46ff6ce3e24d54aa2a8094c9392d8bca5af`；CRC、包内 SHA-256 与精确镜像清理记录均已复核。

## 推荐顺序第 105 项：Memcached binary KV / Couchbase Server 8.0.3

正式 AFLNet mutation timer 实测 1,800.249 秒；420 executions、48 response-state paths、100% reported stability、0 crash/hang，`cycles_done=0`。AFLNet 反馈是黑盒状态信息，0.00% bitmap 不是源码覆盖率。144 个分目录回放样本全部记录：559 请求、2,257 响应、250 个非零协议状态；72 项有 EOF/timeout 事件（61 EOF、11 timeout），Couchbase 144/144 均存活。全部 420 次 REST bucket reset 成功，p95 为 4.601 秒、最大 43.446 秒。3 轮跑后 smoke 与 5 个种子哈希通过。低执行数、长尾 reset 和 `cycles_done=0` 保留为基线限制；详细证据见独立包。自动化经验只汇入中央 `基准化经验库.md`。

独立交付包：`105-Couchbase-Memcached-8.0.3.zip`。


## 推荐顺序第 106 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---|---|
| 106 | Memcached ASCII / Dragonfly | v2.1 | `106-Dragonfly-Memcached-v2.1.zip` |

Dragonfly v2.1 官方 release 标记 Latest，tag commit `1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85`。正式 AFL++ 轮为 1,800 秒、26,016 executions、314 队列项、17.38% stability、14 个 crash、0 hang，`cycles_done=0`。314 个队列样本与 14 个 crash 均在新进程复放完成，分别有 52/314 和 14/14 个 ASan 报告重现；预检 7/11 个原始种子重现。该结果属于存在可复现 ASan 发现的探索性基线，不能写作 crash-free 或稳定覆盖比较。ZIP CRC、包内 SHA-256 与外部 SHA-256 均已验证；精确 #106 镜像和 4.931 GB 可回收构建缓存已清理，其他具名镜像保留。独立 ZIP SHA-256：`a6d7258b590c2c66827a048904b6b475386a3f28439482c894feab98ff325b53`。

## 推荐顺序第 107 项：Memcached ASCII / Twemproxy 0.5.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 107 | Memcached ASCII / Twemproxy | 0.5.0 | `107-Twemproxy-Memcached-0.5.0.zip` |

官方 tag commit 为 `894d78378c0720642184e5bbfcb718bb179dd7ce`。AFLNet marker 正式计时 1,800.243 秒，1,309 executions、11 response-state paths、100% reported stability、0 crash、0 hang，`cycles_done=0`；这是黑盒状态反馈，不报告源码覆盖。11/11 初始种子与 11/11 最终队列复放失败数为 0，修正 PID 遥测后 22/22 请求后 Twemproxy 进程均存活；事件为 7 response、3 EOF、1 timeout。跑前后 SET/GET/INCR/DELETE smoke、种子哈希和 listener shutdown 检查通过。首份 smoke 因把代理不支持的 STATS 检查作为硬门槛而在正式轮前失败，已修正并留档；正式轮未重跑。ZIP SHA-256 `363901161b61e5e9d18fce4025953477add86182876c30253203e4c7634ee35d`。校验后按精确 image ID 删除专用镜像，回收 710.1 MB 构建缓存；其余具名镜像保留。自动化经验集中维护于 `基准化经验库.md`。

## 推荐顺序第 108 项：SSDB 原生协议 / SSDB 1.9.9

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---|---|
| 108 | SSDB 原生协议 / SSDB | 1.9.9 | `108-SSDB-native-1.9.9.zip` |

正式 AFLNet mutation timer 实测 1,800.228 秒；2,229 executions、12 response-state paths、100% stability、9 cycles、0 crash/0 hang。黑盒反馈的 0 bitmap 不代表源码覆盖。2,255 次独立 LevelDB reset 全部成功；12 个初始 seed 和 12 个队列样本回放均完成，事件为 10 response、2 timeout，且目标处理后 12/12 存活。SSDB 源码 tag 为 1.9.9，但服务自报仍为 1.9.8，版本差异已在包内披露。首个正式尝试因 AFLNet zero-region parser fatal 而作废，修复后正式轮通过；失败和修复前后预检均留在证据目录。ZIP CRC、包内 SHA-256 与外部 SHA-256 已复核，专用镜像和缓存清理记录见包内 `CLEANUP.txt`。自动化经验仅汇入中央 `基准化经验库.md`。

## 推荐顺序第 109 项：Modbus/TCP / libmodbus 3.2.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 109 | Modbus/TCP / libmodbus server harness | 3.2.0 | `109-libmodbus-Modbus-TCP-3.2.0.zip` |

正式 AFLNet mutation timer 1,800.168 秒；3,376 executions、14 response-state paths、5 cycles、100% reported stability、0 crash/0 hang。3,406 次逐 testcase reset 全成功（median 37 ms、p95 50 ms、max 327 ms）；14/14 初始 seeds 与 14/14 final queue replay 均无基础设施失败或 sanitizer finding，均为 11 response、3 no-response，所有目标进程存活。前后 FC03/FC06/illegal-function smoke 和 listener shutdown 检查通过。AFLNet 反馈为黑盒状态，0% bitmap 不是源码覆盖率。首次预检仅因 bind mount 写权限失败、target 启动前即停止；UID/GID 对齐后通过并保留失败证据。自动化框架经验只汇入中央 `基准化经验库.md`。单项 ZIP SHA-256：`d5e989830451ea7d3f1cf2496807893b1c9eab4d6e6dd011c62368c1866485d3`。r0/r1 专用镜像与 1.256 GB builder cache 已清理，完整记录见 ZIP 的 `CLEANUP.txt`。

## 推荐顺序第 110 项：Modbus/TCP / modbus-tk 1.1.5

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 110 | Modbus/TCP / modbus-tk `TcpServer` | 1.1.5 | `110-modbus-tk-Modbus-TCP-1.1.5.zip` |

正式 AFLNet mutation timer 1,800.003 秒；865 executions、14 response-state paths、5 cycles、100% reported stability、0 crash/0 hang。895 次逐 testcase reset 全成功（median 1.133 秒、p95 1.155 秒、max 1.184 秒）；14/14 初始 seeds 与 14/14 final queue replay 均无基础设施失败、target exit 或 sanitizer finding，13 response、1 no-response（截断 ADU），所有目标进程存活。FC03/FC06/illegal-function 前后 smoke 与 listener shutdown 均通过。AFLNet 反馈为黑盒状态，0% bitmap 不是源码覆盖；reset 成本是该实现吞吐限制。首次预检因生成器写入镜像安装目录权限失败而在目标启动前退出，修复为结果目录 seed-source 后预检通过；两次证据均在独立 ZIP。自动化经验仅汇入中央 `基准化经验库.md`。


## 推荐顺序第 111 项：Modbus/TCP / PyModbus 3.16.2

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 111 | Modbus/TCP / PyModbus | 3.16.2 | `111-PyModbus-Modbus-TCP-3.16.2.zip` |

正式 AFLNet mutation time 1,800.042 秒；1,595 executions、14 response-state paths、10 cycles、100% reported stability、0 crash/hang。14/14 初始 seeds 和14/14最终队列均回放完成，每组12个响应、2个预期无响应，目标处理后均存活。正式前后 FC03/FC06/FC01 与非法功能码 smoke 通过，1,625/1,625 reset 成功。黑盒响应状态反馈不代表源码覆盖；经验仅汇入中央经验库。

## 推荐顺序第 112 项：OPC UA/TCP / asyncua 2.1.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 112 | OPC UA/TCP / asyncua | 2.1.0 | `112-asyncua-OPC-UA-TCP-2.1.0.zip` |

正式 AFLNet mutation time 1,800.007 秒；718 executions、38 response-state paths、2 cycles、100% reported stability、0 crash/hang。38/38初始输入和最终队列完整回放；其中36个有响应、2个预期 parser-negative EOF，0基础设施失败、0目标退出。每 testcase 重启目标共796次；测试限定 SecurityPolicy None。0% bitmap 是黑盒反馈边界，不是源码覆盖；经验集中保存在经验库。

## 推荐顺序第 113 项：OPC UA/TCP / node-opcua 2.187.3

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 113 | OPC UA/TCP / node-opcua | 2.187.3 | `113-node-opcua-OPC-UA-TCP-2.187.3.zip` |

正式 AFLNet mutation time 1,800.179 秒；1,144 executions、38 response-state paths、4 cycles、100% reported stability、0 crash/hang。38/38初始 seeds 和38/38最终队列回放通过；35 response、3个预期 EOF，0目标退出或基础设施错误。正式前后握手与客户端读写 smoke 通过，1,222次 reset-hook 全成功。0% bitmap 不是源码覆盖；独立交付包包含种子、构建锁和运行证据。

## 推荐顺序第 114 项：DNP3 / OpenDNP3 3.1.2

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 114 | DNP3 / OpenDNP3 上游 outstation fuzz target | 3.1.2 | `114-OpenDNP3-DNP3-3.1.2.zip` |

复用同版本上游 fuzz target 和93个官方种子，未重编码。正式 libFuzzer 轮实测1,805.108秒，11,913,764 runs、平均6,615 exec/s、`cov=7786`、`ft=28998`、3,266个语料项、峰值473 MiB，exit 0。93/93初始种子和3,392/3,392最终队列回放通过，无崩溃产物或ASan/UBSan报告。范围为进程内 link-frame/outstation，不含 TCP listener 或完整会话；反馈数不是行覆盖率。经验条目只汇入中央经验库。

## 推荐顺序第 115 项：IEC 60870-5-104 ASDU / lib60870-C 2.4.1

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 115 | IEC 60870-5-104 ASDU parser / lib60870-C | 2.4.1 | `115-lib60870-C-IEC-104-2.4.1.zip` |

正式 libFuzzer 轮实测1,801.271秒、291,503,895次迭代，平均161,856 exec/s、`cov=3520`、`ft=17403`、峰值592 MiB。83/83初始种子和784/784最终队列回放成功，无崩溃产物或 ASan/UBSan 诊断；其中只对一个上游源文件关闭 UBSan 的 `function` 检查，其他检查保留。约20分钟的中断轮单独留档且不计为通过。该包仅覆盖 ASDU parser/信息对象解码，不含 TCP/APCI 或端到端会话；经验集中记录于中央经验库。

## 推荐顺序第 116 项：IEC 60870-5-104 ASDU / lib60870.NET 2.3.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 116 | IEC 60870-5-104 ASDU parser / lib60870.NET | 2.3.0 | `116-lib60870.NET-IEC-104-2.3.0.zip` |

正式 AFL++ 轮实测1,800.161秒、48,693,310次执行、42 cycles、1.93% bitmap feedback、99.76% stability；81/81初始种子和898/898最终队列回放成功，fuzzer/replay 均 exit 0。正式运行保存1个 SIGINT crash 候选、0个 hang；未插桩解析器回放将该输入正常拒绝，独立的一秒 AFL++ 重放也未复现，候选保留并标为未确认。该 managed profile 不宣称 ASan/UBSan 覆盖。目标为上游最新稳定版 2.3.0；经验仅汇总到中央经验库。

## 推荐顺序第 117 项：IEC 60870-5-104 / OpenMUC j60870 1.8.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 117 | IEC 60870-5-104 APCI/ASDU parser / OpenMUC j60870 | 1.8.0 | `117-OpenMUC-j60870-IEC-104-1.8.0.zip` |

正式 Jazzer 轮运行 1,801 秒，177,564,088 次执行，98,591 exec/s，`cov=853`、`ft=2806`，峰值 RSS 910 MiB，exit 0。96 条初始种子与 663 条最终队列样本均逐项调用；发现并在新进程复现 1 个 Type 102 (`C_RD_NA_1`) `IllegalArgumentException`，作为实现异常记录，不作安全严重性判断。profile 通过 APCI/ASDU parser，不含 TCP 会话、定时器或应用回调；Java coverage feedback 不是源码行覆盖。中央经验库已记录跨实现种子 framing 适配、parser seam 范围、异常 triage、固定时长继续运行和 Jazzer reproducer 可写路径等供自动化框架参考的经验。协议包不含经验条目；ZIP SHA-256：`92887b5b6516362873e98d6d1e281645aa07fa1d96ef690b5d8f7748d13a8f70`。测试专用镜像已清理，详见 ZIP 内 `CLEANUP.txt`。

## 推荐顺序第 118 项：SNMP parser / Net-SNMP 5.9.5.2

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 118 | SNMP packet/PDU parser / Net-SNMP | 5.9.5.2 | `118-Net-SNMP-SNMP-5.9.5.2.zip` |

官方稳定版依据及源码归档哈希见 `UPSTREAM.txt`。正式 libFuzzer 轮请求 1,800 秒，host wrapper 实测 1,837.163 秒、引擎记录 1,836 秒、182,777,616 次执行、`cov=2355`、`ft=2661`、exit 0；无 crash/timeout/OOM。24 个初始种子和 258 个最终队列样本均有逐项 replay 记录，最终队列为 18 accepted、240 rejected，无 ASan/UBSan 诊断。该 profile 只覆盖 `snmp_parse()` parser，不含 agent、manager、transport、SNMPv3 USM 或 MIB/application 逻辑；`cov/ft` 是 feature feedback 计数，不是源码行覆盖率。经验集中于中央经验库；协议 ZIP 不带经验条目。正式镜像和 1.208 GB builder cache 已清理；ZIP SHA-256：`6104a5674e82da765693157c2495196ee493e2e5e4f30df80fb4b8c661f86583`。

## 推荐顺序第 119 项：Diameter parser / freeDiameter 1.6.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 119 | Diameter `fd_msg_parse_buffer()` parser / freeDiameter | 1.6.0 | `119-freeDiameter-Diameter-1.6.0.zip` |
| 120 | Diameter `diam.ReadMessage` stream parser / go-diameter | 4.6.0 | `120-go-diameter-Diameter-4.6.0.zip` |

正式 libFuzzer 轮运行 1,806 秒，120,511,500 次执行、`cov=1217`、`ft=1864`、exit 0，0 crash/timeout/OOM；99/99 formal corpus 文件在新容器逐项调用 replay harness，无 ASan/UBSan 诊断。profile 仅覆盖消息结构解析，不含 dictionary semantic、peer 状态机、网络传输或应用回调；`cov/ft` 是 feature feedback 计数，不是源码行覆盖率。初始30条 RFC 结构种子、构建和预检失败/修复记录、完整运行证据均在独立 ZIP；自动化经验只汇总在中央经验库。矩阵第119项已标记1.6.0。正式镜像已删除，687.1 MB builder cache 已回收。ZIP SHA-256：`aab0394a56efa2b813f3d0b38cfe50b4bd81e9a72fc32aa28e9eccb12ce5486e`。交付包缺少临时 image 中的完整 dpkg toolchain lock，此限制已明示。

## 推荐顺序第 120 项：Diameter stream parser / go-diameter 4.6.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 120 | Diameter `diam.ReadMessage` stream parser / go-diameter | 4.6.0 | `120-go-diameter-Diameter-4.6.0.zip` |

正式 Go fuzz 运行 1,800.106 秒、33,205,127 次执行、104 条 new interesting corpus entries，exit 0；130/130 最终语料在新测试进程及独立容器中回放成功，35 条完整消费、95 条拒绝或未完整消费。Go engine 的 corpus novelty 不是源码行覆盖率；本轮未报告 libFuzzer `cov/ft` 或 ASan/UBSan 指标。26 条初始种子均为按 RFC 与上游测试 fixture 构造的合成输入。经验只汇入中央经验库；正式镜像删除，186.7 MB builder cache 已回收。ZIP SHA-256：`9dff0cde76d5cc4c4d7a3f897cec1cb311a1ea2b2532df51bbcb3c13b9fbd278`。

## 推荐顺序第 121 项：Diameter/S6a / Open5GS v2.8.0

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 121 | Open5GS S6a Diameter parser + dictionary | v2.8.0（pinned freeDiameter r1.5.0） | `121-Open5GS-Diameter-S6a-v2.8.0.zip` |

正式 libFuzzer/ASan/UBSan 轮请求 1,800 秒、实际 1,805 秒，33,740,823 executions、`cov=3327`、`ft=5252`、最终语料 192 项。运行报告 517 次同一 UBSan crash event，保存 484 个不同输入 artifacts，均指向 freeDiameter `dictionary.c:685` 的 null `dict_object` 访问；fuzzer/container exit 77，因此不是无崩溃通过。独立 reproducer 可复现；192/192 最终语料在新进程 replay 成功（24 framing rejects、52 dictionary accepted、116 dictionary rejects）。基准范围不含传输、peer 状态机及 MME/HSS 回调；反馈计数不是源码行覆盖。详细证据在独立 ZIP 的 `ACCEPTANCE.md` 与 `findings/CRASH-001.md`。ZIP SHA-256：`10425b1a752f750b52c2b9bd0f45de2fb2a7c6156dfa7fb274194c150938f668`。经验只汇总于中央经验库；测试镜像、11 个同属 Open5GS 的无标签镜像和 5.026 GB Open5GS build cache 已清理。

## 推荐顺序第 122 项：TACACS+ / FreeRADIUS v4 开发快照

| 推荐顺序 | 协议/实现 | 已核验稳定版 | 处理结果 | 独立交付包 |
|---:|---|---:|---|---|
| 122 | TACACS+ / FreeRADIUS | 3.2.10（稳定版不含 TACACS+）；用户同意改用 v4 开发快照 `2a193ce` | 已完成开发版解码层基准；不是稳定版基准 | `122-FreeRADIUS-TACACS-v4-development-2a193ce.zip` |

正式轮 1,801 秒、114,199,536 次执行、峰值 RSS 508 MiB，fuzzer 和 162 项最终语料的新进程回放均 exit 0。目标为上游 `fr_tacacs_decode()` packet decoder；不覆盖 TCP listener、连接会话、认证策略或后端。LLVM source coverage 报告对实际加载的 `libfreeradius-tacacs.so` 与 `libfreeradius-util.so` 一并统计，`protocols/tacacs/decode.c` region coverage 为 85.28%、line coverage 为 69.50%；不要将 libFuzzer `cov/ft` 反馈计数当作源码行覆盖率。官方稳定版 3.2.10 不支持该协议，本轮明确标记为用户授权的未发布 v4 开发快照。种子、范围、运行记录与源码归档均在独立包；自动化框架经验仅汇总于中央 `基准化经验库.md`。


## 推荐顺序第 123 项：TACACS+ / Shrubbery tac_plus F4.0.4.32

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---:|---|
| 123 | TACACS+ / Shrubbery tac_plus `read_packet()` | F4.0.4.32 | `123-Shrubbery-tac_plus-TACACS+-F4.0.4.32.zip` |

官方当前版本核验与源码归档 SHA-256 `ee3e403a079c75cad13ce9e451c1af0115b0647142765bbd85e60d7a9f3f3fd2` 见 `协议版本核验清单.md`。正式 libFuzzer 轮实测 1,801.456 秒、118,994,251 次执行、`cov=212`、`ft=1209`、175 个 new units、峰值 RSS 356 MB、exit 0；61/61 final corpus replay 成功，40 accepted、21 rejected、0 infrastructure error、无 ASan/UBSan finding 或 crash artifact。该 harness 针对上游 `read_packet()` 的 TACACS+ framing/decryption，不覆盖完整 TCP/TLS listener 或认证/授权会话；反馈计数不是源码行覆盖。独立 ZIP SHA-256：`4ced4629b659c2fa9a0b7149c654dd3614119df3cd60857ff623ac0b3c6aaa3b`。经验条目仅在中央经验库。精确测试镜像和经核验属于本目标的 2.644 GB build cache 已删除。


## 推荐顺序第 124 项：TACACS+ 报文体校验 / tac_plus-ng master

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---|---|
| 124 | TACACS+ AUTHEN/AUTHOR/ACCT 报文体长度校验 / tac_plus-ng | master@843586f39e706ccc502a034c013ac7e85d8e9b7f | 124-tac_plus-ng-TACACS+-master-843586f.zip |

正式 libFuzzer 轮请求 1,800 秒，实测 1,837.685 秒、1,229,589,076 次执行、cov=48、ft=54，fuzzer 与容器 exit 0；无 crash、timeout、OOM 或 sanitizer finding。最终 36 个语料输入全部回放，15 accepted、21 rejected、0 outside target seam、0 infrastructure error；另有 4 个短报文边界探针全部正常拒绝。该基准只调用上游三个报文体长度校验函数，不覆盖网络 listener、解密、会话状态或认证/授权流程；cov/ft 是反馈计数而非源码行覆盖。精确版本依据和经验见版本核验清单与中央基准化经验库。协议 ZIP 不含经验条目。目标镜像及本轮 BuildKit 缓存已清理；ZIP SHA-256：a9d6a96b4a089e7560361dadc914e73a3fc1db5661869b11f342d0d266514ff8。

## 推荐顺序第 125 项：NTP / chrony 4.9

| 推荐顺序 | 协议/实现 | 基准版本 | 独立交付包 |
|---:|---|---|---|
| 125 | NTP packet parser / chrony | 4.9（官方最新稳定版） | `125-chrony-NTP-4.9.zip` |

正式 libFuzzer 轮 1,801 秒、703,989,302 次执行、`cov=170`、`ft=435`、平均 390,888 executions/s、峰值 RSS 472 MiB；fuzzer、fresh-process 最终语料回放和 parser 分类均 exit 0，0 sanitizer artifact。目标为上游 `ntp_core.c:parse_packet()`，不覆盖 UDP I/O、NTS cryptography、peer/session 状态或时钟校准。最终目录含 111 个输入文件（空字节种子保留但 libFuzzer 忽略，回放 110 个非空文件）；parser 分类 46 accept、65 reject、0 越界、0 infrastructure error。目标函数覆盖 86.61% regions、83.82% lines、97.73% branches；这些与全文件覆盖、libFuzzer `cov/ft` 分开记录。版本核验、源码签名和种子依据见 `协议版本核验清单.md`，自动化框架经验只汇总在中央 `基准化经验库.md`。独立 ZIP SHA-256 与镜像/cache 清理记录随包。
