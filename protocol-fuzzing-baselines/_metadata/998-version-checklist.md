# 协议实现最新稳定版本核验清单

既有项目核验基准日期：2026-11-12；推荐顺序第 80–84 项版本另于 2026-11-15 依据各项目官方发布页或发行归档复核。版本一致的项目复用其完整证据；升级项目按锁定版本重新构建或验收。Kafka 特别核对被测 Broker 的实际版本与锁文件一致。

| 推荐顺序 | 协议/实现 | 原已完成基准版本 | 本次版本 | 上游依据 | 处理摘要 |
|---:|---|---|---|---|---|
| 191 | FTP / uftpd | 2.17 | 2.17 | https://github.com/troglobit/uftpd/releases | 版本一致；复核完整 30 分钟记录 |
| 192 | SIP / Asterisk | 22 系列 | 23.5.0 | https://www.asterisk.org/downloads/asterisk/all-asterisk-versions/ | 更新锁定源码及依赖，完整重建与验收 |
| 193 | NFS / NFS-Ganesha | V6.5 | V9.14 | https://github.com/nfs-ganesha/nfs-ganesha/releases | 更新 Ganesha/ntirpc 锁定版本，完整重建与验收 |
| 194 | IMAP / Cyrus IMAP | 3.12.4 | 3.12.4 | https://github.com/cyrusimap/cyrus-imapd/releases | 版本一致；复核完整 30 分钟验收 |
| 195 | IMAP / Dovecot | main 快照 | 2.4.5 | https://github.com/dovecot/core/releases | 切换至稳定发行版并重建、验收 |
| 196 | IRC / InspIRCd | 4.10.1 | 4.12.0 | https://github.com/inspircd/inspircd/releases | 新版本构建、30 分钟运行及全队列回放 |
| 197 | PostgreSQL / PostgreSQL | 18.6 | 18.6 | https://www.postgresql.org/docs/release/ | 版本一致；补齐正式全时长验收与独立交付脚本 |
| 198 | Redis/RESP / Redis | 8.10.1 | 8.10.3 | https://download.redis.io/releases/ | 锁定新归档并重新构建、运行和三轮回放 |
| 199 | Memcached / Memcached | 1.6.45 | 1.6.45 | https://memcached.org/downloads | 版本一致；复核完整验收证据 |
| 200 | RADIUS / FreeRADIUS | 3.2.10 | 3.2.10 | https://github.com/FreeRADIUS/freeradius-server/releases | 版本一致；复核完整验收证据 |
| 201 | Kafka protocol / Apache Kafka | 4.2.2 | 4.4.0 | https://kafka.apache.org/downloads/ | 旧镜像的 4.2.2 证据作废；锁定官方 4.4.0 发行归档并重新验收 |
| 202 | MQTT / Mosquitto | 2.1.2 | 2.1.2 | https://mosquitto.org/download/ | 版本一致；复核 2.1.2 完整验收 |

详细运行结论、适配变更和证据位置分别见 12 个独立 ZIP 的 `RESULTS.md`、验收报告或对应目录。全体版本与工作簿最后两列对应；Kafka 上游页把 4.4.0 列为 Supported release：[Apache Kafka 下载页](https://kafka.apache.org/downloads/)。

## 推荐顺序后续独立交付

以下二十三项是工作簿推荐顺序第 9–31 项，单独交付，不属于上表的原 12 个编号 ZIP。协议实践的经验条目统一汇总在 `基准化经验库.md`。

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 9 | MQTT / VerneMQ | 2.2.1 | https://github.com/vernemq/vernemq/releases/tag/2.2.1 | `VerneMQ-MQTT-2.2.1.zip` |
| 10 | RTSP / GStreamer gst-rtsp-server | 1.28.8 | https://gstreamer.freedesktop.org/modules/gst-rtsp-server.html | `GStreamer-RTSP-1.28.8.zip` |
| 11 | RTSP / MediaMTX | 1.21.3 | https://github.com/bluenviron/mediamtx/releases/tag/v1.21.3 | `MediaMTX-RTSP-1.21.3.zip` |
| 12 | RTSP / ZLMediaKit | `fb3265725f08` | https://github.com/ZLMediaKit/ZLMediaKit/commit/fb3265725f0880da1f52a3cc6e6eb04bbc327fa3 | `ZLMediaKit-RTSP-fb326572.zip` |
| 13 | SMTP / Haraka | 3.4.0 | https://github.com/haraka/Haraka/releases/tag/v3.4.0 | `Haraka-SMTP-3.4.0.zip` |
| 14 | SMTP / OpenSMTPD | 7.9.0p0 | https://github.com/OpenSMTPD/OpenSMTPD/commit/769f646787362a1a31b350a2521253221a01b0c7 | `OpenSMTPD-SMTP-7.9.0p0.zip` |
| 15 | RFB/VNC / TigerVNC | 1.16.2 | https://github.com/TigerVNC/tigervnc/releases/tag/v1.16.2 | `TigerVNC-RFB-1.16.2.zip` |
| 16 | RDP / xrdp | 0.10.6.1 | https://github.com/neutrinolabs/xrdp/releases/tag/v0.10.6.1 | `xrdp-RDP-0.10.6.1.zip` |
| 17 | iSCSI / tgt | 1.0.98 | https://github.com/fujita/tgt/tree/v1.0.98 | `17-tgt-iSCSI-1.0.98.zip` |
| 18 | POP3 / Courier-IMAP | 6.0.7 | https://www.courier-mta.org/download.html#imap | `18-Courier-POP3-6.0.7.zip` |
| 19 | POP3 / Cyrus IMAP | 3.12.4 | https://www.cyrusimap.org/imap/download/release-notes/index.html | `19-Cyrus-POP3-3.12.4.zip` |
| 20 | POP3 / Dovecot | 2.4.5 | https://dovecot.org/releases/2.4/ | `20-Dovecot-POP3-2.4.5.zip` |
| 21 | IMAP / Courier-IMAP | 6.0.7 | https://www.courier-mta.org/download.html#imap | `21-Courier-IMAP-6.0.7.zip` |
| 22 | NNTP / INN | 2.7.4 | https://github.com/InterNetNews/inn/releases/tag/2.7.4 | `22-INN-NNTP-2.7.4.zip` |
| 23 | NNTP / Leafnode | 1.12.0 | https://sourceforge.net/projects/leafnode/files/ | `23-Leafnode-NNTP-1.12.0.zip` |
| 24 | IRC / Ergo | 2.19.1 | https://github.com/ergochat/ergo/releases/tag/v2.19.1 | `24-Ergo-IRC-2.19.1.zip` |
| 25 | IRC / UnrealIRCd | 6.2.7.1 | https://github.com/unrealircd/unrealircd/blob/unreal60_dev/doc/RELEASE-NOTES.md | `25-UnrealIRCd-IRC-6.2.7.1.zip` |
| 26 | XMPP / ejabberd | 26.09 | https://github.com/processone/ejabberd/releases/tag/26.09 | `26-ejabberd-XMPP-26.09.zip` |
| 27 | XMPP / Openfire | 5.1.2 | https://github.com/igniterealtime/Openfire/releases/tag/v5.1.2 | `27-Openfire-XMPP-5.1.2.zip` |
| 28 | XMPP / Prosody | 13.0.7 | https://prosody.im/downloads/source/prosody-13.0.7.tar.gz | `28-Prosody-XMPP-13.0.7.zip` |
| 29 | AMQP / Apache Artemis | 2.57.0 | https://downloads.apache.org/artemis/artemis/2.57.0/apache-artemis-2.57.0-bin.tar.gz | `29-Apache-Artemis-AMQP-2.57.0.zip` |
| 30 | AMQP / Apache Qpid Broker-J | 10.1.1 | https://downloads.apache.org/qpid/broker-j/10.1.1/binaries/apache-qpid-broker-j-10.1.1-bin.tar.gz | `30-Apache-Qpid-Broker-J-AMQP-10.1.1.zip` |
| 31 | AMQP / RabbitMQ | 4.4.0 | https://github.com/rabbitmq/rabbitmq-server/releases/tag/v4.4.0 | `31-RabbitMQ-AMQP-4.4.0.zip` |
第 12–16 项均完成正式时长跑测、后置 smoke 与包内证据校验。ZLMediaKit 和 TigerVNC 的稳定度较低，分别以探索性结果交付；Haraka 与 OpenSMTPD 使用目标运行时原生覆盖率补充 helper 指标；xrdp 仅覆盖 X.224/RDP 安全协商，未覆盖 MCS 登录或桌面会话。第 17–21 项也均完成约 30 分钟正式运行、协议 smoke 与独立包校验；五项 `cycles_done` 均为 0，第一队列周期均未完成。tgt、Courier POP3、Cyrus POP3 和 Dovecot POP3 的稳定度低于 95%；Courier IMAP 为 95.07%，但仍需保留队列未完整遍历的限制。Courier POP3 与 IMAP 共用构建镜像，两份交付包分别保留各自 profile 和结果。


第 22–26 项均已按工作簿推荐顺序完成并独立交付。第 22–25 项使用各自上游当前稳定发行版；UnrealIRCd 上游将 6.2.8-git 明确标为开发版，因此采用正式安全发行版 6.2.7.1。ejabberd 26.09 正式跑测 1,800 秒，3,000 次执行、38 queue、31 个状态队列样本，完成 2 个 cycle；AFL stability 为 100%，bitmap 为 0%。38 个 queue 样本全部成功连接并发送，5 个 hang 候选各以三次新实例回放确认服务健康，未复现服务挂死。该 profile 使用 XMPP 响应状态反馈，没有采集 BEAM 源码覆盖。详细结果见 `26-ejabberd-XMPP-26.09.zip` 内 `results/RESULTS.md`。

第 27–31 项均采用锁文件所列上游版本，完成正式基准及独立交付。Qpid Broker-J 因首次轮次的计时边界早于初始 seed dry-run 结束而废弃旧统计，并在修正计时点后重跑 1,802 秒；最终为 396 次执行、7 条 queue path、完成 1 个 cycle、100% stability、0 crash/0 hang。Qpid fresh-broker smoke 的 SASL PLAIN 和 `connection.open` 均通过，7/7 队列样本连接并收到响应。细节、原始结果和适配规则见各包的 `results/RESULTS.md` 及 `基准化经验库.md`。


## 推荐顺序第 32–38 项独立交付

以下实现按各自上游当前稳定发布版核验，并以正式 artifact 版本构建和交付。ApacheDS 的发布页明确说明 AM27 官方包中可能显示 AM28-SNAPSHOT 内部元数据；此情况单独锁定归档哈希和运行时 JAR 版本，不将包内字符串误报为新正式发布。

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 32 | STOMP / Apache ActiveMQ Classic | 6.4.0 | https://activemq.apache.org/components/classic/download/ | `32-Apache-ActiveMQ-Classic-STOMP-6.4.0.zip` |
| 33 | STOMP / Apache ActiveMQ Artemis | 2.57.0 | https://artemis.apache.org/ | `33-Apache-Artemis-STOMP-2.57.0.zip` |
| 34 | STOMP / RabbitMQ | 4.4.0 | https://github.com/rabbitmq/rabbitmq-server/releases/tag/v4.4.0 | `34-RabbitMQ-STOMP-4.4.0.zip` |
| 35 | LDAP / 389 Directory Server | 3.3.1 | https://www.port389.org/docs/389ds/releases/release-3-3-1.html | `35-389DS-LDAP-3.3.1.zip` |
| 36 | LDAP / ApacheDS | 2.0.0.AM27 | https://directory.apache.org/apacheds.html | `36-ApacheDS-LDAP-2.0.0.AM27.zip` |
| 37 | LDAP / OpenLDAP | 2.7.2（当前 feature release；另有 2.6 LTS） | https://www.openldap.org/software/download/ | `37-OpenLDAP-LDAP-2.7.2.zip` |
| 38 | NETCONF / Netopeer2 | 2.8.21；配套 libyang 6.4.13、sysrepo 5.2.27、libnetconf2 4.6.4 | https://github.com/CESNET/netopeer2/releases/tag/2.8.21 | `38-Netopeer2-NETCONF-2.8.21.zip` |

推荐顺序第 32–38 项均完成正式约 30 分钟运行、后置 smoke、queue replay 和独立包 SHA-256 校验；各项目容器和专用镜像已按精确名称清理。第 38 项 Netopeer2 2.8.21 正式轮 1,801 秒、1,405 execs、62 paths（59 新路径）、100% stability、0 hang、`cycles_done=0`；队列 62/62 连通，20,728 个完整响应帧、0 reset/网络错误。26 个 AFLNet health-monitor crash 候选分别复放 3 次均未再次导致 SSH 服务不可用，故作为未复现告警记录。详细数据与状态反馈范围见 NETCONF profile 的 `ACCEPTANCE.md`。ApacheDS 归档 SHA-512 与官方发布值匹配，运行 JAR 显示 AM28-SNAPSHOT 是上游已说明的包内 metadata 异常；被测发布 artifact 仍为 AM27。


## 推荐顺序第 39–43 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 39 | PostgreSQL / CockroachDB | v26.2.11 | https://www.cockroachlabs.com/docs/releases/v26.2.html | `39-CockroachDB-PostgreSQL-v26.2.11.zip` |
| 40 | PostgreSQL / QuestDB | 10.1.0 | https://github.com/questdb/questdb/releases/tag/10.1.0 | `40-QuestDB-PostgreSQL-10.1.0.zip` |
| 41 | MySQL / MariaDB Server | 13.0.2 | https://mariadb.org/mariadb/all-releases/ | `41-MariaDB-MySQL-13.0.2.zip` |
| 42 | MySQL / MySQL Server | 26.7.1 | https://dev.mysql.com/doc/relnotes/mysql/26.7/en/news-26-7-1.html | `42-MySQL-MySQL-26.7.1.zip` |
| 43 | MySQL / TiDB | v8.5.8 | https://docs.pingcap.com/tidb/stable/release-8.5.8/ | `43-TiDB-MySQL-v8.5.8.zip` |

第 39–43 项均完成正式 1,800 秒轮次、协议烟测、queue replay、独立 ZIP 和 SHA-256 校验。TiDB 官方 self-managed release index 在 2026-11-10 核验时列出的最高稳定 LTS 版本为 v8.5.8。TiDB 队列 283/283 连通、全部收到非空响应；两条 hang 候选均返回 SQL error 后 idle timeout。一次 fuzz 输入触发已授权 root 用户可执行的 `SHUTDOWN`，TiDB 以退出码 0 停止后由 restart policy 拉起；另两次由 profile recovery hook 执行。跑后 `SELECT 1` 通过，具体限制见 TiDB profile `ACCEPTANCE.md`。


## 推荐顺序第 44–48 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 44 | MySQL / Vitess | v24.0.5 | https://github.com/vitessio/vitess/releases/tag/v24.0.5 | 44-Vitess-MySQL-v24.0.5.zip |
| 45 | RTMP / MediaMTX | v1.21.3 | https://github.com/bluenviron/mediamtx/releases/tag/v1.21.3 | `45-MediaMTX-RTMP-v1.21.3.zip` |
| 46 | RTMP / nginx-rtmp-module | NGINX 1.30.6 stable + module v1.2.2（commit `23e1873aa62acb58b7881eed2a501f5bf35b82e9`） | https://nginx.org/en/download.html；https://github.com/arut/nginx-rtmp-module/tags | `46-NGINX-RTMP-1.30.6-module-1.2.2.zip` |
| 47 | RTMP / SRS | v6.0-r3（构建版本 v6.0.195） | https://github.com/ossrs/srs/releases/tag/v6.0-r3 | `47-SRS-RTMP-v6.0-r3.zip` |
| 48 | RTMP / ZLMediaKit | master snapshot `fb3265725f08` | https://github.com/ZLMediaKit/ZLMediaKit/releases（无已发布 release）；https://github.com/ZLMediaKit/ZLMediaKit/commit/fb3265725f0880da1f52a3cc6e6eb04bbc327fa3 | `48-ZLMediaKit-RTMP-fb326572.zip` |

Vitess 使用官方 v24.0.5 vttestserver digest；曾检查浮动别名，其运行时实际为 v25.0.0-SNAPSHOT，故未作为目标使用。最终运行时版本断言匹配 v24.0.5。端到端 fuzz 端点是 vtgate MySQL listener，而非容器内 backend mysqld。

MediaMTX 使用官方 v1.21.3 源码归档并核验 SHA-256，正式轮及跑后 smoke 均使用相同锁定二进制。AFLNet 经 RTMP handshake bridge 驱动 RTMP v3；正式轮为 1,800 秒，5,567 execs、3 paths、100% stability、0 crash/hang。另报告 Go 原生 statement coverage 8.0%，不把 AFLNet helper bitmap 当作目标源码覆盖。

NGINX 官网将 1.30.6 列为 stable（1.31.8 为 mainline）；模块上游最新 tag 为 v1.2.2，本次锁定 commit 与归档 SHA-256。正式轮 1,816 秒、4,996 execs、3 paths、100% stability、0 crash/hang；队列 3/3 完成握手，NGINX 与模块 gcovr 行覆盖 13.6%。模块源码内版本宏仍标 1.1.4，故版本身份以 tag、commit、归档哈希为准。

SRS 使用官方 v6.0-r3 release（commit `9f6d88164c8608d80ac41264998e80b8076d5e43`）；运行时版本为 v6.0.195。正式轮 1,801 秒，4,161 execs、3 paths、100% stability、0 crash/hang；队列 3/3 完成 RTMP 握手，SRS 原生 GCC 行覆盖 23.4%。

ZLMediaKit 截至 2026-11-11 的官方 GitHub Releases 页面没有已发布版本，因此固定当日官方 master HEAD `fb3265725f0880da1f52a3cc6e6eb04bbc327fa3`，连同子模块 revision 与归档 SHA-256 锁定，标记为 `master@fb3265725f08`，不声称它是正式 release。正式轮 1,800 秒，2,732 execs、3 paths、100% stability、0 crash/hang；3/3 队列样本完成动态握手，原生 GCC 行覆盖 10.3%。


## 推荐顺序第 49 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 49 | Kafka protocol / Redpanda | v26.2.6，Git `06e1aca30b726c8de9dc9db5c2b83b4da8edf6d0` | https://docs.redpanda.com/streaming/current/reference/releases/redpanda/ | `49-Redpanda-Kafka-v26.2.6.zip` |

官方 Redpanda v26.2.6 镜像锁为 `docker.redpanda.com/redpandadata/redpanda:v26.2.6@sha256:8b1076e0d61bfceb66594dc01536427ce0b529f8ead35fdab9763ab6085891ce`。正式轮 1,800 秒、974 execs、10 paths、100% stability、0 crash/hang；AFLNet IPSM 7 states，helper bitmap 0.00% 不作为目标源码覆盖。原始 queue 10/10、`replayable-queue` 10/10、`replayable-new-ipsm-paths` 7/7 在新 broker 进程中完成回放，42 个响应帧，0 malformed/transport error。5/5 跑后 API smoke 通过。


## 推荐顺序第 50 项独立交付

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 50 | MongoDB Wire Protocol / FerretDB | v2.7.0；commit `0d5eb3343a50b800634cc08ace608bb6f3a3f74b` | https://github.com/FerretDB/FerretDB/releases；https://docs.ferretdb.io/installation/ferretdb/docker/ | `50-FerretDB-MongoDB-Wire-v2.7.0.zip` |

版本于 2026-11-11 对照 FerretDB 官方 release 和 Docker 文档核验。生产镜像锁为 `ghcr.io/ferretdb/ferretdb:2.7.0@sha256:5706414241eb84f0515512c37b46db0f1b1eac9e5ceb7e4c2523211c184b1985`；匹配 DocumentDB v0.107.0 backend digest 见 profile `images.env`。本项完成正式 30 分钟状态反馈轮、67 样本分格式回放、跑后 smoke、独立 ZIP 与 SHA-256 校验；专用容器和镜像在验证后精确清理。黑盒 bitmap 0% 不作为目标源码覆盖。


### 推荐顺序第 52 项：Cassandra Native Protocol / Apache Cassandra

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 52 | Apache Cassandra Native Protocol v4 | 5.0.9 | https://cassandra.apache.org/_/download.html | 官方下载页核验为最新 GA；锁定 `cassandra:5.0.9` amd64 manifest digest，并以 `system.local.release_version` 断言运行时版本；完成 30 分钟轮、81 条队列回放、异常复现与跑后 smoke。 |

官方页将 Apache Cassandra 5.0.9 列为 5.0 系列最新 GA（核验日 2026-11-11）。正式运行和 replay 的 reset 都是在单个隔离 JVM 内删除非 system keyspace；不代表每条样本重启进程。详细结果、异常范围和限制见 `52-Apache-Cassandra-Native-5.0.9.zip` 内 `ACCEPTANCE.md`。

### 推荐顺序第 53 项：ScyllaDB Native Protocol

- ScyllaDB 官方于 2026-11-09 发布生产就绪的 2026.3.5 patch release；本次以官方 linux/amd64 manifest digest 固定目标，并以二进制版本 2026.3.5-0.20261103.76a3b0773cfe 断言产品版本。
- system.local.release_version 返回 3.0.8，是 CQL compatibility value，不是产品 release。矩阵版本填写 2026.3.5。
- 独立交付：53-ScyllaDB-Native-2026.3.5.zip。

### 推荐顺序第 51 项：MongoDB Server（已完成）

- 官方 release notes 将 MongoDB Server 9.0.8 列为 2026-11-10 发布的 patch 版本；交付包锁定官方 linux/amd64 镜像 digest `sha256:ff6cea7aa40c3ee44be503ed11f817928239d660b3927c79df4a1405e0923c1c`，并断言 mongod GitVersion `115a0fe2dcd8edd5bacd4557bd2e741a8e080665`。
- 首次主机内核 `7.0.12+kali-amd64` 落在官方列出的不兼容范围，MongoDB 按保护逻辑拒绝启动；随后在 `7.2.15+kali-amd64` 上完成验证和正式基准，没有绕过启动保护。
- 正式轮约 1,802 秒，861 execs、24 response-state paths、100% stability、0 unique crashes/hangs；67 个样本完成逐例新进程回放，跑后三轮五类协议 smoke 返回 36/36 个 `ok:1` 回复。helper bitmap 不代表 MongoDB 源码覆盖。
- 独立交付：`51-MongoDB-Server-Wire-9.0.8.zip`。


### 推荐顺序第 54 项：YugabyteDB YCQL Native Protocol

| 推荐顺序 | 协议/实现 | 基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 54 | Cassandra Native Protocol v4 / YugabyteDB | 2026.1.3.0 (build 100) | https://github.com/yugabyte/yugabyte-db/releases | 2026-11-12 核验上游 release 与官方 linux/amd64 image manifest digest；以 `yb-server --version` 断言产品版本，避免把 Cassandra/CQL compatibility version 当产品版本。正式轮、102 条 replay、跑后 smoke、独立 ZIP 与 SHA-256 均完成。 |

### 推荐顺序第 55 项：ZooKeeper protocol / Apache ZooKeeper

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 55 | Apache ZooKeeper Jute client protocol | 3.9.7 | https://zookeeper.apache.org/releases/ | 官方发布页核验 3.9.7 当前 release；锁定 linux/amd64 镜像 digest，并以 `zkServer.sh version` 断言运行版本。完成限时正式轮、19 样本分目录回放、跑后协议 smoke、独立 ZIP/SHA-256。 |

正式轮 1,802 秒、397 execs、8 paths、100% stability、0 crash/hang，`cycles_done=0`；每例冷启动 JVM 是主要成本，结果标为初始基线。quorum/ZAB、TLS、SASL 和多节点共识不在本 profile 范围内。

### 推荐顺序第 56 项：NATS Core client protocol v1 / NATS Server

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 56 | NATS Core client protocol v1 over plaintext TCP | 2.15.3 | https://github.com/nats-io/nats-server/releases/tag/v2.15.3 | 采用官方 linux/amd64 镜像 digest `sha256:9d85d87039bfba33baf48de4da32a2ee572bcd6c94f6365d05733a672de49253`，运行时 `nats-server -v` 断言 2.15.3；完成 30 分钟正式轮、8 条 raw queue 回放、跑后三轮 smoke、独立 ZIP 与 SHA-256。 |

正式轮为 1,800 秒、2,123 execs、9 cycles、8 paths、100% stability、0 crash/hang；helper bitmap 0.00% 不代表目标源码覆盖。HPUB/HMSG 通过 CONNECT `headers: true` 协商后验证。完整范围与结果见 `56-NATS-Core-2.15.3.zip` 内 `ACCEPTANCE.md`；自动化经验只维护在中央经验库。

### 推荐顺序第 57 项：BGP-4 / FRRouting

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 57 | BGP-4 over TCP/179 / FRRouting | 10.7.1 | https://github.com/FRRouting/frr/releases/tag/frr-10.7.1 | 官方 release 与 linux/amd64 镜像 digest 已锁定，以 `bgpd --version` 断言运行版本；完成 30 分钟响应状态轮、14 样本三目录回放、三轮跑后 smoke、listener 关闭验证与独立 ZIP/SHA-256。 |

正式轮记录 1,798 秒、2,010 execs、6 paths、100% stability、0 AFLNet crash/hang；AFLNet helper bitmap 0% 不代表 FRR 源码覆盖。详细范围、运行统计和限制见 `57-FRRouting-BGP-10.7.1.zip` 内 `ACCEPTANCE.md`；框架经验只维护在中央经验库。


### 推荐顺序第 58 项：DICOM Upper Layer / dcm4che `storescp`

| 推荐顺序 | 实现 | 基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 58 | dcm4che `storescp` | 5.35.2 | https://sourceforge.net/projects/dcm4che/files/dcm4che3/ | 截至 2026-11-12，官方完整 dcm4che3 工具分发目录中最新包含 `storescp` 的版本为 5.35.2；独立 `dcm4che-core` Maven 索引虽列出 5.36.0，但不是可替代的完整 SCP 工具包。以 `storescp -V` 断言运行版本；正式轮、5 条队列回放、跑后 smoke、ZIP/SHA-256 已完成。 |

版本选择、响应解析、冷启动成本与镜像别名清理的框架经验记录在中央 `基准化经验库.md`，具体材料见 `58-dcm4che-DICOM-5.35.2.zip`。


### 推荐顺序第 59 项：DICOM Upper Layer / pynetdicom `storescp`

| 推荐顺序 | 实现 | 基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 59 | pynetdicom `storescp` | 3.0.4（pydicom 3.0.2） | https://github.com/pydicom/pynetdicom/releases/tag/v3.0.4 | 采用 PyPI 两个官方 wheel 的 SHA-256 并在容器运行时断言两者版本。20 秒预检通过；正式 deadline 1,800 秒、fuzzer stats 1,796 秒；raw queue 5/5 readiness，跑后 3 次 Association/C-ECHO/C-STORE/release 和 listener close 验证通过。独立交付 `59-pynetdicom-DICOM-3.0.4.zip`，SHA-256 `8bccaeef0c37ca801d70ba6d8f0b94258077f8d2e0011da96c5d135fdaa73ead`。 |

适配器 parser、target 命令行探针、AFLNet endpoint 修补、冷启动成本和精确镜像清理经验记录在中央 `基准化经验库.md`，并未复制进协议 ZIP。


### 推荐顺序第 60 项：DNS/TCP / Knot DNS

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 60 | Knot DNS authoritative DNS/TCP | 3.6.2 | https://www.knot-dns.cz/download/ | 官方 3.6.2 release source SHA-256 与签名已验证，运行时 `knotd -V` 断言版本；Ubuntu 24.04 amd64 base digest 固定。完成 20 秒预检、30 分钟正式轮、18 条 raw/KL 队列回放、跑后 9 条 DNS/TCP smoke、listener close、独立 ZIP/SHA-256 与镜像清理。 |

正式 stats 跨度 1,797 秒、1,417 execs、8 paths、5 cycles、100% stability、0 crash/hang；AFL helper bitmap 0% 不代表 Knot 源码覆盖。该 target 每样本停启服务，吞吐包含 restart/readiness 成本。详细记录见 `60-Knot-DNS-3.6.2.zip` 的 `ACCEPTANCE.md`；自动框架经验只维护在中央经验库。


### 推荐顺序第 61 项：DNS/TCP / PowerDNS Recursor

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 61 | PowerDNS Recursor DNS/TCP，local auth-zone profile | 5.4.9（package `5.4.9-1pdns.ubuntu24.04`） | https://doc.powerdns.com/recursor/changelog/5.4.html；https://doc.powerdns.com/recursor/appendices/EOL.html | 2026-11-12 核验 5.4 是当前支持线，5.4.9 为该线最新稳定版；5.5 仍为 prerelease。以官方签名 `noble-rec-54` 仓库 package 和容器内 `pdns_recursor --version` / `dpkg-query` 双重断言。Ubuntu 24.04 amd64 base digest 固定；完成正式 30 分钟轮、18 条 raw/KL replay、跑后 12 条 DNS/TCP smoke、listener close、独立 ZIP/SHA-256 和专用镜像/base 清理。 |

正式 stats 跨度 1,798 秒、2,357 execs、8 paths、7 cycles、100% stability、0 crash/hang；helper bitmap 0% 不代表 PowerDNS 源码覆盖。每 testcase 重启 Recursor，吞吐约 1.31 exec/s。具体 profile、证据和限制见 `61-PowerDNS-Recursor-DNS-5.4.9.zip` 内 `ACCEPTANCE.md`；自动化经验集中维护在中央 `基准化经验库.md`。


### 推荐顺序第 62 项：DNS/TCP / Unbound

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 62 | Unbound DNS/TCP authoritative local-zone profile | 1.26.2 | https://nlnetlabs.nl/projects/unbound/download/ | 2026-11-12 核验官方 stable release 与运行时 `unbound -V` 版本。完成正式 1,800 秒轮、18 条 raw/KL queue replay、跑后 DNS/TCP smoke、listener 关闭、独立 ZIP/SHA-256。 |

### 推荐顺序第 63 项：DTLS 1.2/UDP / GnuTLS

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 63 | GnuTLS `gnutls-serv` DTLS 1.2/UDP | 3.8.13 | https://gnutls.org/news.html | 2026-11-12 核验当前官方 stable release 与运行时 `gnutls-serv`/`gnutls-cli` 双版本断言；官方双签名源码及 Nettle 3.10.2 签名均验证。完成 1,800 秒正式轮、574 条队列输入分类回放、跑前后 DTLS smoke、listener 关闭和独立 ZIP/SHA-256。 |

正式 GnuTLS stats 跨度 1,800 秒、17,529 execs、286 paths、3 cycles、99.31% stability、0 crash/hang；AFL bitmap 为 7.03%。446/446 个可解析样本存活并收到 1,397 个响应；128 个畸形 record 样本在发送前单列为 parse_error。经验集中维护于 `基准化经验库.md`。

### 推荐顺序第 64 项：DTLS 1.2/UDP / OpenSSL

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 64 | OpenSSL DTLS 1.2 server harness | 4.1.0 | https://www.openssl-library.org/source/ | 2026-11-12 核验 OpenSSL 官方源码发布页最新 stable 版本，归档 SHA-256 与 detached signature 均验证；以 `openssl version` 和定制目标链接检查确认运行版本及插桩范围。正式 deadline 1,800 秒、全队列 636 项分类回放、跑前后 DTLS 握手/echo 和 listener 关闭验证均通过，独立 ZIP/SHA-256 已完成。 |

stats 跨度 1,801 秒（最后一次 stats 写入在 deadline signal 后约 1 秒），18,804 execs、314 paths、104 variable paths、27 cycles、95.27% stability、25.46% AFLNet bitmap、0 crash/hang。回放中 418 条结构有效样本全部通过 target readiness，218 条畸形 framing 在发送前分类；404 response datagrams、1,167 response states。专用 OpenSSL benchmark image 在交付 ZIP 初验后按精确 tag 删除。


### 推荐顺序第 65 项：DTLS 1.2/UDP / wolfSSL

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 65 | wolfSSL `examples/server` DTLS 1.2/UDP echo | 5.9.4 | https://github.com/wolfSSL/wolfssl/releases/tag/v5.9.4-stable；https://www.wolfssl.com/download/ | 以 wolfSSL 官方校验值、GitHub verified stable tag、容器内 `wolfSSL_lib_version()` 和锁定的 AFLNet/source SHA-256 固定版本身份。DTLS 1.2/UDP scope 明确；正式 1,800 秒轮、全队列分类回放、跑前后 echo smoke、listener 关闭和精确镜像清理通过。独立 ZIP `65-wolfSSL-DTLS-5.9.4.zip`，SHA-256 `6092eb8334f69e38bdbae2c45ee85dfa2103c0a86c8c0d5a84b91e4326c74b36`。 |

正式 stats：17,238 execs、85 paths（campaign 中新增 82）、26 cycles、100% stability、3.43% AFL bitmap、0 crash/hang。176 个 raw/KL queue 项完整分类；160 个 framing 错误在发送前排除于 target replay，16 个有效样本全部 ready、收到一个响应 datagram/state 并保持服务存活。AFL bitmap 来自插桩的 wolfSSL、示例服务和 libwolfssl，并非源码行覆盖。镜像 `wolfssl-dtls-aflnet-bench:5.9.4` 初验后已精确移除，未执行全局 prune；经验集中维护在中央经验库。


### 推荐顺序第 66 项：HTTP/2 / Apache HTTP Server `mod_http2`

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 66 | Apache HTTP Server `mod_http2`，h2c direct preface / TCP | 2.4.71 | https://httpd.apache.org/download.html | 官方 signed source archive `httpd-2.4.71.tar.bz2`，SHA-256 `2bc5da5a33c247341de082717d4ebcb5cb49e8b73a05b7fddf7d5d6dc2f8de62`；签名 key fingerprint `65B2D44FE74BD5E3DE3AC3F082781DE46D5954FA`。严格 h2c smoke 确认 direct preface 路径；HTTP/1.1 Upgrade 与 TLS 不在本轮范围。正式轮、115 条队列 replay、3 条 hang 分类复放、listener close、独立 ZIP/SHA-256 与精确镜像清理均完成。 |

stats 跨度 1,801 秒：5,924 execs、115 paths、36.74% stability、9.81% AFL bitmap、0 unique crash、3 unique hang classifications。稳定度偏低；系统 `libnghttp2` 未插桩，bitmap 不是 Apache 全源码覆盖。115/115 queue 样本均启动新 target、输入后存活且退出码 0，共观察到 243 个 HTTP/2 response frames。3 个 hang 样本均缺少有效 HTTP/2 preface，实际收到 HTTP/1.1 400、0 个 HTTP/2 response frames，目标输入后仍存活并以退出码 0 完成受控清理；分类为协议输入被拒绝，不是服务进程 hang。ZIP `66-Apache-HTTP2-2.4.71.zip`，SHA-256 `8be45205d5e3f40ea161ab6d779b70b013d850c03032b60408d42bc8ec742844`。


### 推荐顺序第 75 项：SIP / PJSIP (`pjproject`)

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 75 | PJSIP 原生 `fuzz-sip.c` SIP parser | 2.17 | https://github.com/pjsip/pjproject/releases/tag/2.17 | 2026-11-13 核验官方发布版本并锁定 tag commit `5a457451fa2712ba18e12b01738e8ff3af2b26fd`；源码归档 SHA-256 `04b2eb1f0f01aa0ad1945b167171843448a51aa6b7c3e806496d434f13a112b7`。完成预检、正式 1,800 秒 libFuzzer/ASan 轮、最终镜像 smoke、独立 ZIP/SHA-256 和精确镜像清理。 |

正式 libFuzzer elapsed 1,865 秒、7,840,988 executions、24,710 new inputs、1,519 edges、6,843 features，外层 wall span 1,872 秒；无 sanitizer/crash 标记。该目标为进程内 parser，不启动服务，AFLNet stability/bitmap 与网络 readiness/replay 指标不适用。结果与限制见 `75-PJSIP-SIP-2.17.zip`；自动化经验集中维护在中央 `基准化经验库.md`。

### 推荐顺序第 76 项：SMB2/3 / Impacket

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 76 | Impacket SMB2/3 进程内结构解析 | 0.13.1 | https://github.com/fortra/impacket/releases/tag/impacket_0_13_1；https://pypi.org/project/impacket/0.13.1/ | 2026-11-13 核验官方稳定 release；PyPI sdist SHA-256 `ed91c802b6beff6546afd2262942bc1a188b4671fb91ec751d46a1d66d28c2cf`。Atheris 3.1.0 单 worker 正式 1,801 秒，555,056 executions、304 new units、184 Python coverage edges、1,071 features、50 MB peak RSS、153 保存语料，退出码 0、失败标记为空。`__sanitizer_*` 可选回调告警保留在日志，不声称 ASan；AFLNet stability/bitmap 和服务端字段不适用。独立 ZIP CRC/SHA 校验后确认无容器引用，并按 image ID 删除 319,371,732-byte 专用镜像；未全局 prune。 |


| 77 | Postfix SMTP | 3.11.7 | https://www.postfix.org/announcements/postfix-3.11.7.html；https://www.postfix.org/announcements.html | 2026-11-13 核验官方 stable announcements；源码版本及归档 SHA-256 见 ZIP 内 `source/SHA256SUMS`。完成 60 秒预检、1,800 秒 AFLNet 正式轮、SMTP 回放 framing 修复与全队列复验；ZIP CRC/SHA-256 校验后按精确镜像 ID 清理。 |
| 78 | libssh SSH server parser | 0.12.2 | https://www.libssh.org/2026/07/28/libssh-0-12-2-security-release/；https://www.libssh.org/get-it/ | 截至 2026-11-13 核验官方稳定版；源码归档 SHA-256 `49560f677d96e3706a904ac2de1116e25f3680937d51e5c92198fcba4a1c1e9f`，detached GPG 签名 fingerprint `88A228D89B07C2C77D0C780903D5DF8CFDD3E8E7`。完成60秒预检和1,801秒上游 libFuzzer/ASan/UBSan 正式轮；独立 ZIP 校验后按精确镜像 ID 清理。 |
| 79 | BoringSSL TLS server parser | 0.20261105.0 | https://github.com/google/boringssl/releases/tag/0.20261105.0；https://github.com/google/boringssl/blob/main/FUZZING.md | 核验 GitHub Latest tag `0.20261105.0`，tag peeled commit `3dc4b63808921e914a3fb1fa61869abc3938781b`；源码归档 SHA-256 `87345c7dc8530f2135bea2e60b11f447474d36668e019b0cef4c57693c063422`。上游 `fuzz/server.cc` libFuzzer/ASan 预检与 1,800 秒正式轮通过；明确记录 FUZZ 构建会放宽生产加密约束、4096-byte max_len 建议与无网络服务边界。独立 ZIP 校验后按精确 image ID 清理。 |
| 80 | TLS / Mbed TLS `fuzz_server` | 4.2.0 | https://github.com/Mbed-TLS/mbedtls/releases/tag/mbedtls-4.2.0 | 官方 Releases 将 4.2.0 标为 Latest；源档案 SHA-256 `2bed9d713b4668f76553b097e72b8aa30bc8f112a940d7ae228d524bbde6ffea`。完成 1,801 秒 libFuzzer/ASan 轮与 569 项 merge/replay；ZIP 校验后精确清理专用镜像；后续按镜像历史精确删除两张无容器引用的未标记 Mbed TLS 镜像，保留 Ubuntu 基础镜像。 |
| 81 | IKEv2 / Libreswan Pluto UDP parser | 5.4.1 | https://download.libreswan.org/ | 官方下载目录中 5.4.1 为最新稳定发布版。完成 1,800 秒确定性 UDP/500 轮、全样本 readiness/alive 核验；无 coverage-guided 指标，已在报告中标明。ZIP 校验后精确清理专用镜像；后续按精确 ID 删除一个失败构建容器及其 545,617,758-byte 未标记镜像，Ubuntu 24.04 保留。 |
| 82 | IKEv2 / strongSwan `fuzz_ike` parser | 6.1.0 | https://github.com/strongswan/strongswan/releases/tag/6.1.0 | 官方 Releases 将 6.1.0 标为 Latest；archive SHA-256 与同 tag harness 补件摘要均锁入独立 ZIP。完成 1,801 秒 libFuzzer/ASan 轮和 1,051 项 merge/replay；ZIP 校验后移除本任务四个精确镜像 ID 与 tag。 |
| 83 | Kerberos / Apache Kerby `KrbCodec.decodeMessage` parser | 2.1.2 | https://directory.apache.org/kerby/ | 官方发布页核验 2.1.2 稳定版；正式 Jazzer 轮及 corpus merge/replay 完成，已知 parser 异常按精确类别过滤并计数，详情见独立 ZIP 的验收记录。 |

| 84 | Kerberos / Heimdal KDC request ASN.1 decoder | 7.8.0 | https://github.com/heimdal/heimdal/releases | 官方 Releases 页面于 2026-11-15 将 7.8.0 标为 Latest；官方源码归档 SHA-256 `fd87a207846fa650fd377219adc4b8a8193e55904d8a752c2c3715b4155d8d38`。完成 60 秒预检、1,801 秒 libFuzzer/ASan 正式轮及 361 项语料 merge/replay；四个请求种子来自 Apache Kerby 官方 codec tests。按精确 ID 清理本轮容器和镜像；定向回收部分私有 BuildKit 缓存，仍有相关缓存留存。 |
| 85 | MIT Kerberos `fuzz_asn` ASN.1 parser | 1.22.3 | https://web.mit.edu/kerberos/krb5-1.22/krb5-1.22.3.html | MIT Distribution 于 2026-11-16 标示 1.22.3 为当前版本；源码归档 SHA-256 `fe90af8441ad9fa9b064b8e53077cefb782a96f8a68276b031dc54af1789ff0b`，detached signature 与 MIT 发布指纹匹配。完成隔离的 1,801 秒 libFuzzer/ASan 正式轮和 401 项 merge/replay；初轮 timeout 未复现并排除在正式指标外。 |
| 86 | HTTP/WebSocket / libwebsockets `test-server` `dumb-increment-protocol` | 5.0.0 | https://github.com/warmcat/libwebsockets/tree/v5.0.0 | 官方 `v5.0.0` 源档 SHA-256 `f853c6582101cfcee3a5a9e28ae92ab19d9735c5f31f0bb2e9794b5106123962`。完成 1,800 秒 AFLNet dumb-mode 轮与 13/13 个 raw queue 新进程回放；AFLNet bitmap 0% 不代表源码覆盖。`-i 127.0.0.1` 上游配置路径在输入前可复现 ASan 越界，正式运行改用 `-i lo` 且未修改目标源码。 |

| 87 | WebSocket / uWebSockets `WebSocketProtocol::consume()` parser | v20.81.0 | https://github.com/uNetworking/uWebSockets/tree/v20.81.0 | 官方稳定 tag `v20.81.0`，锁定 uWebSockets 与 uSockets 子模块 commit、archive SHA-256 和 13 个初始种子。完成 60 秒 clean preflight、1,801 秒 libFuzzer/ASan 轮、607 项独立 merge/replay、跑后 smoke；ZIP 校验后精确清理两个容器和专用镜像。 |

| 88 | WebSocket / WebSocket++ `hybi13` processor + HTTP request parser | 0.8.2 | https://github.com/zaphoyd/websocketpp/releases | 截至 2026-11-16，官方 Releases 页标记 0.8.2 为 Latest；source archive SHA-256 锁入独立 ZIP。完成隔离种子的 60 秒预检、1,801 秒 libFuzzer/ASan 正式轮、893 项 merge/replay 和 post-smoke；包校验后按精确 ID 清理容器及镜像。 |

| 89 | WebSocket / Python websockets `Frame.parse(mask=True)` | 17.4 | https://pypi.org/project/websockets/ | 2026-11-16 核验 PyPI 最新稳定版并锁定 sdist SHA-256；Atheris 3.1.0 wheel 和 CPython 3.14 ABI 均有哈希锁。完成隔离 14-seed 预检、1,801 秒正式轮、111 项语料 merge/replay（保留 55 项）和 1,000-run 跑后 smoke。两次无效 merge 退出状态为 0 但子进程未能运行，已单独保留；最终门禁改为检查 merge 摘要、子进程错误和非空输出。正式轮完成后按精确 ID 清理容器和镜像。 |
| 90 | Telnet / GNU Inetutils server | 2.8 | https://www.gnu.org/software/inetutils/ | 锁定 GNU Inetutils 2.8 发布源码；AFLNet/TCP 正式轮和 357 项队列回放通过，零传输错误、目标存活。单独 ZIP 含源码、种子和完整结果；经验见中央经验库。 |
| 91 | Telnet / telnetlib3 asyncio server | 5.0.2 | https://pypi.org/project/telnetlib3/ | 2026-11-16 核验当前稳定 PyPI 版本并锁定 sdist；Atheris 3.1.0 与 CPython 3.12.3 环境完成正式轮。37 个 timeout 候选逐项分类复放；目标用内存 asyncio transport，不启动外部 listener。 |
| 92 | RFB / LibVNCServer parser | 0.9.15 | https://github.com/LibVNC/libvncserver/releases | 锁定官方 `LibVNCServer-0.9.15.tar.gz` 与 SHA-256 `62352c7795e231dfce044beb96156065a05a05c974e5de9e023d688d8ff675d7`；使用上游 `test/fuzz_server.c` 完成 libFuzzer/ASan 正式轮，初始 12 个 seed 和运行后队列均有独立校验。 |
| 93 | TFTP / dnsmasq server | 2.93 | https://thekelleys.org.uk/dnsmasq/ | 上游索引标示 2.93 为当前稳定版；`dnsmasq-2.93.tar.xz` SHA-256 `0c00d4e5c97c8306e5fb932b348b34269c9c29a0e7df0e8e82958b407092bc19`。完成 AFLNet/UDP 正式轮、195 项队列分流回放、后置 RRQ smoke 与 11 个种子哈希检查；用户确认 1,796 秒足够。专用镜像已在 ZIP CRC/SHA 校验后按精确 ID 删除。 |
| 94 | TFTP / tftp-hpa standalone server | 7.2 | https://kernel.googlesource.com/pub/scm/network/tftp/tftp-hpa.git/%2B/refs/tags/tftp-hpa-7.2 | 上游 tag peeled commit `af23362c585b4904e51354d1e3faacc01ee85296`，源码归档 SHA-256 `fab2fe3ce922d935ca299b4f7e5a1664166a3008992d216ab3bfc861f934f729`。完成单次 1,801.023 秒 AFLNet/UDP 正式轮；119 项队列完成分类回放（2 项超出 IPv4 UDP 单报文上限），后置 RRQ 和 11 个 seed 校验通过。86.58% stability、91 个 variable behavior 原因未明，保留为限制；正式 fuzz 未重跑。独立 ZIP `94-tftp-hpa-TFTP-7.2.zip`，SHA-256 `ab38ca8b9ad334de8e87a92ff5fa33a30d81ad60522bb87081fb88314b94cbfb`。
| 95 | FTP / troglobit/uftpd server | 2.17 | https://github.com/troglobit/uftpd/releases/tag/v2.17 | 2026-11-17 核验官方稳定 release v2.17；tag commit `54e08e73f17b4665413cce4388d37440d6d87797`，源码归档 SHA-256 `522822c258b5e8866995e2cf2d496988a5b7b71da3210c5b75df13361fd06d23`。完成 1,800.043 秒 AFLNet/TCP 轮；8 个 seeds 和前后 smoke 通过。跑后 201 项队列逐例回放发现 19 个 LSan 退出及 1 个 SIGPIPE，91 项有 malformed-session transport outcome；70.30% stability 作为限制披露。仅修复后处理并回放，没有重跑 formal fuzz。独立 ZIP CRC/SHA 校验后按精确 image ID 删除专用镜像。 |
| 96 | AMQP / Apache Qpid Proton C connection-driver parser | 0.41.1 | https://qpid.apache.org/releases/index.html；https://qpid.apache.org/releases/qpid-proton-0.41.1/ | 官方稳定发布 0.41.1；tag commit `7e7955fce49282e050c786a8e33c2c394c92c67c`，源码 SHA-512 `54183e2ccd341d5c3983756a52b9a2e2e1f4d7606de113312bdf6ead93ec27acfaeb866b30c3070c789de9078e6deeb2b126caab38780e0829b0e74c6bdf773f`。完成 1,801.150 秒 libFuzzer/ASan 正式轮；4,521 项语料独立回放 0 失败。ZIP CRC/SHA-256 校验后精确删除专用镜像。 |
| 97 | CoAP / aiocoap `Message.decode` datagram parser | 0.4.17 | https://pypi.org/project/aiocoap/ | 2026-11-17 核验 PyPI 稳定版；sdist SHA-256 `464c8d2b85ec1ef435dabeaa3fb6c8256b40fadfe6ce4ca83b93acb8d555f436`，Atheris/aiocoap wheel 摘要与源码均随包保存。完成 1,821.890 秒 measured Atheris/libFuzzer 正式轮，8 seeds、121 corpus 项及4个 slow-unit artifacts 复放无异常；20次慢样本复放未重现慢路径。ZIP CRC/SHA-256 校验后精确删除正式及匿名 aiocoap 镜像和退出容器。 |


### 推荐顺序第 98–99 项：CoAP / Californium 与 libcoap

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 98 | Eclipse Californium UDP datagram parser | 3.14.0 | https://github.com/eclipse-californium/californium/releases | 2026-11-17 核验官方 release；4.0.0-M6 为 milestone prerelease，未选用。完成 1,801 秒 Jazzer 轮（50,286,296 executions、`cov=890`/`ft=3538`、峰值 890 MiB）、384 corpus 项回放无未分类失败及 8/8 seeds；ZIP CRC/SHA-256 已校验，专用镜像已删除。ZIP SHA-256 `b56c2c30a5b05f6089019245c21677f3b8a2928ea850e238a184afdd92031ae5`。 |
| 99 | libcoap UDP PDU parser | 4.3.5 | https://www.libcoap.net/；https://libcoap.net/documentation.html | 2026-11-18 核验官网提供 4.3.5。完成 1,801 秒 libFuzzer/ASan/UBSan 轮（15,530,863 executions、`cov=546`/`ft=2122`、4,954 new units、峰值 506 MiB）、8/8 seeds 与 686 项 corpus replay 无失败；零 crash artifact。ZIP CRC/SHA-256 校验后删除正式、预检和失败诊断容器及专用/匿名镜像；最终 ZIP SHA-256 `821d598a1071337944b32d2a4dcc9aae6723ea2bb5f107d17e5efad363cf4b6a`。 |

两项目标均为进程内 UDP parser，不代表网络服务或 CoAP 会话状态机覆盖；`cov`/`ft` 是各自 fuzz engine 的反馈计数，不是源码行覆盖。自动基准化经验集中记录于 `基准化经验库.md`。


### 推荐顺序第 100 项：DHCPv4 / dnsmasq server

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 100 | DHCPv4 / dnsmasq server | 2.93 | https://thekelleys.org.uk/dnsmasq/ | 2026-11-18 官方索引标示 `LATEST_IS_2.93`。独立 DHCPv4 UDP/67 profile，与 #93 TFTP 分开；正式 1,801.015 秒、13,603 executions、154 paths、84.48% stability、3.49% AFLNet bitmap feedback、0 crash/hang。154 项逐项回放完成：152 项已发、2 项按 IPv4 UDP 上限分类，服务存活；DHCPACK 跑前后 smoke 与 10 个种子哈希通过。CRC/SHA 校验后清理准确容器/镜像；最终 ZIP SHA-256 `71dc7843e62db59547b547215dba0e067a190eb937d9426508e27eb455a21d81`。 |

`bitmap_cvg` 为 AFLNet feedback，不是源码行覆盖；队列中的 reply timeout、UDP oversize 与目标存活状态分别留档。自动化经验集中维护于 `基准化经验库.md`。


## 推荐顺序第 101 项：Redis/RESP / Dragonfly

| 推荐顺序 | 实现 | 上游版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 101 | Dragonfly Redis/RESP server | v2.1 | https://github.com/dragonflydb/dragonfly/releases | `101-Dragonfly-RESP-v2.1.zip` |

2026-11-18 复核官方 Releases 页面，v2.1 标记为 Latest，tag commit `1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85`；实际 fuzz binary 的 `df-v2.1` 运行标识已在构建锁中核验。AFL++ 正式轮通过四段同目录续跑累计 1,823 秒，最终 queue 502 项全部新进程回放、0 失败；跑后 RESP2 PING/SET/GET 与 RESP3 HELLO smoke 通过，保存 crash/hang 为 0。稳定性 39.21%、502 variable paths、`cycles_done=0`，结论限制为探索性、稳定性待复核。范围、时长、统计和限制详见包内 `ACCEPTANCE.md`。自动化经验只记录在中央 `基准化经验库.md`；矩阵第 101 项已标记完成，版本 v2.1。


## 推荐顺序第 102 项：Redis/RESP / Microsoft Garnet

| 推荐顺序 | 实现 | 基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 102 | Microsoft Garnet RESP2/RESP3 server | v2.2.13 | https://github.com/microsoft/garnet/releases/tag/v2.2.13 | `102-Garnet-RESP-v2.2.13.zip` |

2026-11-18 核验官方 GitHub release 将 v2.2.13 标记为 Latest，tag commit `257276057e9e8ae6c7b9cf24fad458bcbbe3f8df`。正式 AFLNet mutation timer 由 state-aware-loop marker 锚定，实测 1,800.042 秒；831 executions、48 paths、0 unique crash、43 unique hang candidates、100% reported stability、0% bitmap helper。AFLNet 为黑盒 response-state feedback，未报告 Garnet 源码覆盖。134 项 queue 样本用 6 秒响应窗逐项回放；25 项无响应、29 项连接关闭/重置，目标进程均存活。43 个 hang candidates 的独立新进程复放全部在 6 秒内无响应，但目标进程 43/43 存活；这被报告为可复现无响应候选，未写成确认的 crash。前后 RESP2/RESP3 smoke 和 17 个种子哈希通过。正式轮锁、队列、逐样本回放与限制见独立 ZIP；自动化框架经验只集中维护于 `基准化经验库.md`。
### 推荐顺序第 103 项：Redis/RESP / KeyDB

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 103 | Snap Inc. KeyDB RESP2/RESP3 server | v6.3.4 | https://github.com/Snapchat/KeyDB/releases/tag/v6.3.4 | 2026-11-18 核验官方 release 标记 Latest，源码 commit `7e7e5e57d25fe246a8201f0acf5e7363c0bf1e14`。AFLNet marker 计时 1,800.085 秒；709 executions、60 paths、100% reported stability、0 crash、29 hang candidates。170 个队列样本按 6 秒接收窗逐个新进程回放；29 个 AFLNet hang candidates 再各自回放，均无响应但目标进程全部存活。3 次 RESP2/RESP3 跑后 smoke 和 17 个种子哈希通过。黑盒响应状态反馈，不报告源码覆盖；独立交付 `103-KeyDB-RESP-v6.3.4.zip`；CRC 与包内 SHA-256 通过后按精确 image ID 清理 214 MB 专用镜像。 |
| 104 | Valkey Redis/RESP2/RESP3 server | 9.1.3 | https://github.com/valkey-io/valkey/releases | 2026-11-18 核验 9.2.0 仍为 release candidate，9.1.3 为最新稳定版本。正式 marker 计时 1,800.160 秒；587 executions、45 响应状态 paths、0 crash、60 hang candidates；125 个队列样本及 60 个候选均逐项在新进程复放，目标存活。三轮 RESP2/RESP3 跑后 smoke、17 个种子哈希通过；黑盒反馈、不报告源码覆盖。空候选 triage 误报修复及失败预检均保留证据。独立交付 ZIP 校验后按精确 image ID 删除专用镜像。 |


## 推荐顺序第 101–105 项：Redis/RESP 与 Memcached

| 推荐顺序 | 协议/实现 | 本次基准版本 | 上游依据 | 处理摘要 |
|---:|---|---:|---|---|
| 101 | Dragonfly Redis/RESP server | v2.1 | https://github.com/dragonflydb/dragonfly/releases | 2026-11-18 官方 Releases 标为 Latest；运行时版本标识和 commit 已锁定。独立 ZIP `101-Dragonfly-RESP-v2.1.zip`。 |
| 102 | Microsoft Garnet RESP2/RESP3 server | v2.2.13 | https://github.com/microsoft/garnet/releases/tag/v2.2.13 | 2026-11-18 官方 release 标为 Latest；源码 commit 和运行时构建锁已留档。独立 ZIP `102-Garnet-RESP-v2.2.13.zip`。 |
| 103 | KeyDB RESP2/RESP3 server | v6.3.4 | https://github.com/Snapchat/KeyDB/releases/tag/v6.3.4 | 2026-11-18 官方 release 标为 Latest；tag commit 和 source hash 已锁定。独立 ZIP `103-KeyDB-RESP-v6.3.4.zip`。 |
| 104 | Valkey RESP2/RESP3 server | 9.1.3 | https://github.com/valkey-io/valkey/releases | 2026-11-18 核验 9.2.0 为 prerelease，9.1.3 为最新稳定版本。独立 ZIP `104-Valkey-RESP-9.1.3.zip`。 |
| 105 | Couchbase Server Memcached binary KV | 8.0.3 | https://hub.docker.com/r/couchbase/server/tags/；https://docs.couchbase.com/server/current/release-notes/relnotes.html | 2026-11-18 官方 `couchbase/server:latest` 对应 8.0.3，锁定 digest `sha256:448f1f837f7fea6a3815c85d2f428768b913046cb8026f73d1a0ae81dd8d1d97`。正式 AFLNet 1,800.249 秒，144 项队列回放、3 轮跑后 smoke 和 5 个种子哈希通过；详细限制和计数见独立 ZIP `105-Couchbase-Memcached-8.0.3.zip`。 |

第 105 项只覆盖 Couchbase Data Service 的 classic Memcached binary KV framing；不代表 DCP、flexible framing、TLS 或集群管理协议覆盖。AFLNet bitmap 是黑盒反馈，不是源码覆盖率；reset 长尾与队列 EOF/timeout 均在 acceptance 和中央经验库中单独说明。


## 推荐顺序第 106 项：Memcached ASCII / Dragonfly

| 推荐顺序 | 实现 | 基准版本 | 上游版本依据 | 独立交付包 |
|---:|---|---|---|---|
| 106 | Dragonfly Memcached ASCII | v2.1 | https://github.com/dragonflydb/dragonfly/releases | `106-Dragonfly-Memcached-v2.1.zip` |

2026-11-18 核验官方 Releases 将 v2.1 标为 Latest；commit `1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85`。本基线复用已核验的 AFL++/ASan Dragonfly v2.1 二进制，目标端口 11211；RESP listener 仅为服务启动所需并绑定 loopback。正式轮 1,800 秒，队列与 crash 均逐项新进程复放；ASan 发现、稳定性限制和精确镜像清理记录见独立包。

## 推荐顺序第 107 项：Memcached ASCII / Twemproxy 0.5.0

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 107 | Twemproxy Memcached ASCII proxy | 0.5.0 | https://github.com/twitter/twemproxy/releases | `107-Twemproxy-Memcached-0.5.0.zip` |

上游 `0.5.0` tag commit `894d78378c0720642184e5bbfcb718bb179dd7ce`。正式 AFLNet marker 轮实测 1,800.243 秒；1,309 executions、11 response-state paths、100% reported stability、0 unique crash/hang、`cycles_done=0`。11 seeds 与 11 queue entries 均复放完成；修复 output-directory-relative PID 检查后，22/22 样本的 proxy 进程存活，7 response、3 EOF、1 timeout。反馈是黑盒响应状态，不代表源码覆盖。矩阵第 107 项已标记完成，版本 0.5.0；ZIP CRC、3,293 个包内文件 SHA-256 与外部 SHA-256 已复核；精确镜像删除，清理记录见 ZIP。

## 推荐顺序第 108 项：SSDB 原生协议 / SSDB 1.9.9

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 独立交付包 |
|---:|---|---|---|---|
| 108 | SSDB 原生协议服务端 | 1.9.9 | https://github.com/ideawu/ssdb/releases | `108-SSDB-native-1.9.9.zip` |

2026-11-18 核验官方最新稳定 release 为 1.9.9，tag commit `3e556e4bf4cee96d2577e3c3002f00c540e4ba10`；源码构建中的 `ssdb-server --help` 仍显示 1.9.8，已同时记录并披露。正式 AFLNet marker 轮 1,800.228 秒，2,229 executions、12 response-state paths、100% stability、9 cycles、0 crash/hang；2,255 次状态 reset 全成功，12/12 初始 seed 与 12/12 final queue replay 完成，10 response、2 timeout、目标处理后 12/12 存活。0 bitmap 是黑盒反馈限制，不是源码覆盖。ZIP 包含正式轮、失败尝试与 preflight 证据；CRC、包内和侧车哈希通过后清理专用镜像，详情见 ZIP。

## 推荐顺序第 109 项：Modbus/TCP / libmodbus 3.2.0

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 109 | libmodbus Modbus/TCP server path | 3.2.0 | https://github.com/stephane/libmodbus/releases/tag/v3.2.0 | `109-libmodbus-Modbus-TCP-3.2.0.zip` |

官方 `v3.2.0` release tag 对应 commit `a9b025d12289855490b10d77461c99e001abfc0f`；源码归档哈希和构建锁在独立包。目标为链接该上游库的单客户端 TCP harness；协议范围仅为 Modbus/TCP。正式轮 1,800.168 秒，3,376 executions、14 paths、100% stability、0 crash/hang；14/14 initial seed 与 queue replay 均通过，其中 3 项无响应且目标仍存活。该 profile 使用黑盒 response-state feedback，不报告源码覆盖率。矩阵第 109 项已标记完成、版本 3.2.0；独立 ZIP SHA-256 `d5e989830451ea7d3f1cf2496807893b1c9eab4d6e6dd011c62368c1866485d3`，CRC 与包内 manifest 通过。r0/r1 专用镜像和 1.256 GB builder cache 已按精确 ID 清理，详见包内 `CLEANUP.txt`。

## 推荐顺序第 110 项：Modbus/TCP / modbus-tk 1.1.5

| 推荐顺序 | 实现 | 本次基准版本 | 上游依据 | 独立交付包 |
|---:|---|---:|---|---|
| 110 | modbus-tk `TcpServer` | 1.1.5 | https://pypi.org/project/modbus-tk/1.1.5/ | `110-modbus-tk-Modbus-TCP-1.1.5.zip` |

2026-11-19 复核 PyPI 官方项目页，最新正式版本为 1.1.5；使用 source distribution，SHA-256 `77a72a3ad9d5d32a1d2110bc04216680ca57d7522912e0f271e9bf5f1b701b36`。正式 AFLNet mutation timer 1,800.003 秒，865 executions、14 paths、100% stability、0 crash/hang；895/895 resets 成功，14/14 初始 seed 和 final queue 都成功回放，13 response、1 truncated-ADU no-response，所有目标存活。矩阵第 110 项已标记 1.1.5；独立 ZIP SHA-256 `8908b8f4d6a6af7653d907b599fa89ed3e0baccbfa49a124a37734baedcb5165`，CRC 与包内 manifest 通过；r0/r1 精确镜像和 1.256 GB builder cache 清理见 `CLEANUP.txt`。

## 推荐顺序第 111–120 项版本核验（2026-11-20 至 2026-11-21）

| 推荐顺序 | 协议实现 | 核验的最新稳定版 | 官方版本依据 | 备注 |
|---:|---|---|---|---|
| 111 | PyModbus / Modbus/TCP | 3.16.2 | https://github.com/pymodbus-dev/pymodbus/releases | 上游 tag 与 source archive commit/hash 见独立包。 |
| 112 | asyncua / OPC UA/TCP | 2.1.0 | https://github.com/FreeOpcUa/opcua-asyncio/releases | 官方 release 标记 latest。 |
| 113 | node-opcua / OPC UA/TCP | 2.187.3 | https://github.com/node-opcua/node-opcua/releases | 官方 release 标记 latest。 |
| 114 | OpenDNP3 / DNP3 | 3.1.2 | https://github.com/dnp3/opendnp3/releases | 官方 release 标记 Latest；仓库已归档为只读。 |
| 115 | lib60870-C / IEC 60870-5-104 | 2.4.1 | https://github.com/mz-automation/lib60870/releases | 官方 release 标记 Latest；tag commit `7a388e3e133999e1ca77ba7521d55d074b7cd2bc`。 |
| 116 | lib60870.NET / IEC 60870-5-104 | 2.3.0 | https://github.com/mz-automation/lib60870.NET/releases | 官方 release 标记 Latest；tag commit `4ad2923db5c780d669766a1fcdf42e477f093fec`。 |
| 117 | OpenMUC j60870 / IEC 60870-5-104 | 1.8.0 | https://www.openmuc.org/j60870/download/ | 官方下载页核验 1.8.0 为最新稳定版，发布于 2026-07-17；正式 parser 基准及范围见独立 ZIP。 |
| 118 | Net-SNMP / SNMP packet parser | 5.9.5.2 | https://www.net-snmp.org/download.html；https://sourceforge.net/projects/net-snmp/files/net-snmp/5.9.5.2/ | 2026-11-20 核验 5.9.5.2 为最新稳定版；5.10.rc1/5.10.pre2 属预发布。源码归档 SHA-256 和 parser 目标范围见 `UPSTREAM.txt` 与独立 ZIP。 |
| 119 | freeDiameter / Diameter parser | 1.6.0 | https://github.com/freeDiameter/freeDiameter/tags | 2026-11-21 核验官方 tag 中最新带版本号且非预发布版本为 1.6.0；官方 Releases 页面无 release objects，版本选择和源码归档 hash 见 `UPSTREAM.txt`。 |
| 120 | go-diameter / Diameter stream parser | 4.6.0 | https://github.com/fiorix/go-diameter/releases | 2026-11-21 核验官方最新 release 为 v4.6.0；commit、源码归档 SHA-256、Go 最低版本和 Docker 基础镜像 digest 见独立包 `UPSTREAM.txt`。 |

版本核验结果只记录当前稳定版选择；协议能力、种子适配方式和基准范围分别以每项独立交付包为准。

## 推荐顺序第 121 项：Open5GS Diameter/S6a（2026-11-21）

| 推荐顺序 | 协议/实现 | 核验的最新稳定版 | 官方版本依据 | 备注 |
|---:|---|---|---|---|
| 121 | Open5GS / Diameter S6a parser | v2.8.0 | https://github.com/open5gs/open5gs/releases | 官方 release 标记为 Latest；tag commit `157f611a530e292e40ec50f9d23f0ef5d4fcd6a6`。版本与源码归档哈希、pinned freeDiameter r1.5.0 依据见独立包 `UPSTREAM.txt`。基准发现可复现 UBSan finding，结论不代表安全严重性或远程可利用性。 |

## 推荐顺序第 122 项：FreeRADIUS TACACS+（2026-11-21）

| 推荐顺序 | 协议/实现 | 最新稳定版 | 官方版本与能力依据 | 处理结果 |
|---:|---|---|---|---|
| 122 | TACACS+ / FreeRADIUS | 稳定版 3.2.10；用户授权后另测 v4 开发快照 `master@2a193ce9307aa548456efcbb4a873e0027531fe6`（未发布） | [官方 Releases](https://github.com/FreeRADIUS/freeradius-server/releases)；[官方仓库](https://github.com/FreeRADIUS/freeradius-server)；[4.0 TACACS+ 模块文档](https://www.freeradius.org/documentation/freeradius-server/4.0.0/reference/raddb/sites-available/doc/tacacs.html) | 稳定版不含 TACACS+；依用户后续明确同意，使用精确 pin 的 v4 开发快照完成 TACACS+ 解码器基准。正式轮 1,801 秒、114,199,536 executions，fuzzer 与最终语料回放 exit 0。该结果只代表未发布开发版的 packet decoder，不是稳定版基准；交付包 `122-FreeRADIUS-TACACS-v4-development-2a193ce.zip`。源码归档 SHA-256：`bb2754aed3e1ab0cc02c7690b0028debd7f39a754e2aa15bd92b02731fe21fc0`。 |


## 推荐顺序第 123 项：Shrubbery tac_plus TACACS+（2026-11-21）

| 推荐顺序 | 协议/实现 | 核验的最新稳定版 | 官方版本依据 | 基准结果 |
|---:|---|---|---|---|
| 123 | Shrubbery tac_plus / TACACS+ | F4.0.4.32 | [官方产品页](https://shrubbery.net/tac_plus/)；[官方源码目录](https://shrubbery.net/pub/tac_plus/) | 正式 framing/decryption harness 30 分钟轮完成；具体范围与 SHA-256 见独立 ZIP `123-Shrubbery-tac_plus-TACACS+-F4.0.4.32.zip`。 |

源码归档 `tacacs-F4.0.4.32.tar.gz` SHA-256：`ee3e403a079c75cad13ce9e451c1af0115b0647142765bbd85e60d7a9f3f3fd2`。本次以 Shrubbery 源码目录可下载版本为准，测试 harness 仅将 `TAC_PLUS_READ_TIMEOUT` 从 180 秒设为 0，避免不完整 socketpair testcase 等待 daemon 超时。


## 推荐顺序第 124 项：tac_plus-ng TACACS+（2026-11-21）

| 推荐顺序 | 实现 | 版本核验结果 | 官方依据 | 基准版本 |
|---:|---|---|---|---|
| 124 | tac_plus-ng | 上游 master 为持续更新分支，未发布编号稳定版；按本次核验时官方仓库 master HEAD 固定源码提交 | [官方仓库固定提交](https://github.com/tacplus-ng/event-driven-servers/tree/843586f39e706ccc502a034c013ac7e85d8e9b7f) | master@843586f39e706ccc502a034c013ac7e85d8e9b7f |

该提交为 2026-11-21 核验的 master commit，commit 日期为 2026-11-21。完整源版本、所选静态校验函数和 harness 范围见独立包 UPSTREAM.txt 与 ACCEPTANCE.md。该实现没有可用于本次核验的编号 release，因此不将移动分支名单独当作可复现版本。


## 推荐顺序第 125 项：chrony NTP（2026-11-21）

| 推荐顺序 | 协议/实现 | 核验的最新稳定版 | 官方版本依据 | 基准结果 |
|---:|---|---|---|---|
| 125 | chrony NTP packet parser | 4.9 | [官方下载页](https://chrony-project.org/download.html)；[官方 chrony 4.9 源码](https://chrony-project.org/releases/chrony-4.9.tar.gz)；[官方 GitLab tag](https://gitlab.com/chrony/chrony/-/tags) | 正式 1,801 秒轮和 fresh-process replay 均 exit 0；精确源码、签名、parser seam 与结果见独立包 `125-chrony-NTP-4.9.zip`。 |

源码归档 SHA-256：`4924c6f530105bcd5b9e9e33c48a2ae1bfd889222c8480bc41601110efc864d0`。官方 detached signature 验证通过，签名公钥指纹 `8F375C7E8D0EE125A3D3BD51537E2B76F7680DAC`；本机信任认证状态不作声明。源码 tag peeled commit `8df4f1263e206585e6c4e61352d042c2dd12916a`。本轮 fuzz `ntp_core.c:parse_packet()`；不覆盖 UDP 网络、NTS 密码校验、session/state 或 clock discipline。
