# Netopeer2 NETCONF 2.8.21 基准验收

核验日期：2026-12-04。目标为上游 Netopeer2 2.8.21，配套 libyang 6.4.13、libnetconf2 4.6.4、sysrepo 5.2.27。源归档和 AFLNet commit 锁定见 `source-lock.json`。

## 最新正式轮 r3

- 请求有效运行 1,800 秒；实际 1,803 秒，AFLNet exit 0。
- `execs_done=1379`；`paths_total=90`、`paths_found=87`；`cycles_done=1`；稳定度 100.00%；`unique_crashes=5`、`unique_hangs=0`。`bitmap_cvg=0.00%` 是黑盒协议状态反馈指标，不是源码覆盖率。
- 原记录中的 15 次独立候选复放无效：AFLNet 的 `replayable-crashes` 使用每条消息前置 4 字节长度字段，旧复放器把这些字段当 NETCONF 数据发入 SSH subsystem。修正解码器后，5 个候选各复放 3 次，15/15 次都触发目标 SIGSEGV；恢复钩子随后 15/15 次重启成功。回放报告、哈希、恢复记录和内核日志保存在 `evidence/runtime-acceptance-2026-12-04/38-netopeer2-formal-r3/corrected-replay/`。
- 内核确认的崩溃偏移为 `libnetconf2.so.5.5.2+0x1b20a`（12 次）和 `+0x2fb3a`（3 次）。对应锁定源码中，`nc_session_cpblt()` 未检查 `session->cpblts`，`nc_server_prepare_rpc_err()` 未检查 `ly_err_last()` 返回值。根因与复放结论见 corrected replay 目录下的 `assessment.md`。未修改目标源码，保留官方锁定版本。
- 锁定的 Ubuntu 24.04 基础镜像摘要已通过 `dockerproxy.net` 取得；复放容器使用相同 OCI 摘要，源码和目标版本均未替换。镜像与容器身份保存在 corrected replay 证据目录。
- 正式轮期间主恢复日志记录 5 次 restart start/ready，其中 4 次集中在运行最初约 42 秒，另 1 次在 25 分 23 秒。主机内核日志确认这 5 次均为 `netopeer2-serve` 在 `libnetconf2.so.5.5.2` 中发生的真实 SIGSEGV，时间与服务恢复事件吻合。内核记录见 `evidence/runtime-acceptance-2026-12-04/38-netopeer2-formal-r3/kernel-crash-confirmation.txt`；未找到对应 coredump。
- 正式队列 90/90 均连接成功；0 回放错误、0 reset、0 空响应，收到 16,857 个完整 NETCONF 帧和 16,774 个 RPC reply。1 个 hello-only 初始样本没有 RPC reply；83 个样本在每样本 2 秒边界内等待下一响应时超时。畸形输入触发的 3,771 个 `rpc-error` 是服务器协议响应。
- 跑前和跑后应用层 smoke 均通过：SSH NETCONF 1.0 server hello 与 subtree-filtered `ietf-netconf-monitoring` `<get>` RPC reply 正常。

## 结论与限制

状态为 **FAIL**（正式轮与修正复放均确认目标崩溃）。正式轮有 5 次 SIGSEGV；修正复放中 5 个候选的 15 次独立试验全部再次触发 SIGSEGV，恢复钩子成功重启 15 次。90/90 队列回放和跑前/跑后 smoke 通过，但不满足 0 crash 的验收要求。复放后的健康探针发生在恢复钩子之后，不能用于否定目标进程已崩溃。若要保持零崩溃要求，必须修复这两个锁定版依赖中的空指针缺陷并将修复版作为明确的新目标；修复后的目标不再是未经修改的官方上游二进制，不能覆盖本次失败结果。

更早的正式轮、短诊断轮及各自限制仍保存在 `results/`，不以 r3 的数据覆盖原始证据。r3 详细证据副本位于工作区 `evidence/runtime-acceptance-2026-12-04/38-netopeer2-formal-r3/`。

## 适配与复用经验

Netopeer2 仅经 SSH `netconf` subsystem 提供服务，因此 fuzz profile 在隔离容器内用 TCP-to-SSH bridge 映射 AFLNet testcase 到新 SSH subsystem 会话，SSH 端口 830 不发布到宿主机，仅 loopback TCP 端口 1830 用于测试。NETCONF base:1.0 语料使用 `]]>]]>`；base:1.1 chunk framing 仅留在 parser 支持中，未在未验证协商的情况下混入 live seeds。

外部服务健康监控必须区别目标崩溃、短暂不可用和监控/负载问题。正式轮中的健康检查候选应逐项独立复放，并在完整队列回放后再次做应用层 smoke；复放未复现只能说明没有复现，不能抹去正式轮计数或自动恢复记录。经验规则统一维护在汇总包的 `基准化经验库.md`。


## 修复变体：2.8.21-nullguards-r1（2026-12-10）

该变体保留 Netopeer2 2.8.21、libyang 6.4.13、sysrepo 5.2.27 和 libnetconf2 4.6.4 的锁定源码归档，在 libnetconf2 上应用 `libnetconf2-null-guards.patch`。它是带本地依赖补丁的独立目标，不是未修改上游二进制；上文所记原版正式轮 5 次 SIGSEGV 和 15/15 次确认复放仍为 FAIL，不因修复变体结果而改写。补丁 SHA-256：`825170414d01e320f71a8f6fdd390215c82afb9cc0a698a904636d031633d725`。

- 修复内容：`nc_session_cpblt()` 在 `session->cpblts == NULL` 时返回 NULL；`nc_server_prepare_rpc_err()` 在 libyang 未留下错误对象时构造通用 malformed-message 回复。容器标签 `profuzzbench-netopeer2-netconf:2.8.21-nullguards-r1`，镜像 ID `sha256:962b24da1b74efbfba7cb4f0e7cba9af477b11ae5875df2421ea591e9e86d788`。
- 短测：SSH subsystem NETCONF 1.0 hello 和过滤后的 `<get>` RPC reply 均通过。AFLNet 活动 31 秒、89 executions、5 状态路径、2 新路径、稳定度100%、0 crash、0 hang、exit 0。短测最终队列 5/5 TCP连接，0网络错误/重置，5个server hello、16个NETCONF帧、11个RPC reply；1个 hello-only 输入没有 RPC reply，2次有界等待按日志保留。
- 原版 r3 的 5 个内核确认 crash 样本按其 SHA-256 从归档恢复，在修复变体上每个独立复放 3 次：15/15 次发送完整；15/15 次复放后 SSH 服务仍健康，无恢复钩子调用、无再次 SIGSEGV。另有早期 26 样本语料的 78/78 次补充复放，服务始终健康；两组结果分开保存。
- 新变体正式轮：请求1,800秒，实际活动1,801秒，AFLNet exit 0；1,585 executions、97 paths、94 new paths、稳定度100%、`bitmap_cvg=0%`（黑盒状态反馈，不是源码覆盖）、0 unique crashes、0 unique hangs。
- 最终网络队列 97/97 成功连接、0 errors/resets、97个 server hello、19,784个完整NETCONF帧、19,687个 RPC reply、11,616个 rpc-error 回复；1个 hello-only 输入无 RPC reply，94次有界响应等待超时计数如实保留。跑后 NETCONF hello 与过滤 RPC smoke 均通过。
- 变体镜像身份、短测、正式轮、最终队列回放、原版 r3 样本复放证据存于 `acceptance-evidence-r1/` 和 `results/netconf-nullguards-r1-*`。本节只说明修复变体的验收结果，不覆盖原版 FAIL。

## 统一宿主机入口核验（2026-12-10）

使用新构建镜像 `sha256:f08bfeda724dd6f6f14329e8d753b176c859dea835bc28949949523e46b43993` 运行打包的 `./run.sh OUTDIR DURATION_SECONDS SEED`。NETCONF 1.0 SSH subsystem hello 与过滤 `<get>` RPC reply 均通过。AFLNet 实际运行26秒，84次执行、3条状态路径、稳定度100%、0 crash/hang，exit 0。`bitmap_cvg=0%` 是黑盒网络状态反馈指标，不是源码覆盖。日志位于 `results/netconf-unified-entrypoint-acceptance/`。
