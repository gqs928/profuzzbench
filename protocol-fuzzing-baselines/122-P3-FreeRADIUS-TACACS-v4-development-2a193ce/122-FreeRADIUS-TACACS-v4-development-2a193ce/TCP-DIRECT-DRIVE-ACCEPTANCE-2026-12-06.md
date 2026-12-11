# 122 FreeRADIUS TACACS+ TCP 直接驱动验收（2026-12-06）

## 范围

锁定目标为 FreeRADIUS v4 development snapshot `2a193ce9307aa548456efcbb4a873e0027531fe6` 的 `fuzzer_tacacs` / `fr_tacacs_decode` 协议测试点。新增的 harness 在本机 loopback 上建立一对 TCP socket；每次 libFuzzer callback 把变异 TACACS+ 帧写入 TCP stream，由接收端读取完整长度前缀与帧，再调用原 FreeRADIUS TACACS+ decoder，并将调用结果写回。每个 campaign 复用同一 TCP 连接，避免创建大量连接导致本机临时端口耗尽。该验收覆盖目标实现的 TACACS+ packet decoder；不代表启动了完整 FreeRADIUS daemon、TACACS+ 身份验证会话或外部网卡流量。

## 短测

`results/tcp-preflight-no-reinit-20261206/`

- Fuzz：约 6 秒，135 次执行；TCP 接收 135 帧；decoder 接受 18、拒绝 117；coverage `cov=591`、`ft=920`；新增语料 5 个；峰值 RSS 51 MiB。
- 最终语料回放：33 次执行；TCP 接收 33 帧；decoder 接受 13、拒绝 20；coverage `cov=588`；退出码 0。
- Fuzzer 与回放退出码均为 0。完整日志未发现 ASan、UBSan 或 LeakSanitizer 报告。

## 正式直接驱动轮

`results/tcp-formal-1800s-no-reinit-20261206/`

- Fuzz 时长：1,800 秒（运行包装总耗时约 1,830 秒）。
- 执行数：40,391；TCP 接收完整帧：40,391；decoder 接受 2,663、拒绝 37,728。
- 最终覆盖反馈：`cov=625`、`ft=1,065`；新增语料 83 个；峰值 RSS 123 MiB。
- Fuzzer 退出码 0；92 个最终语料回放均通过，退出码 0；完整日志未发现 ASan、UBSan 或 LeakSanitizer 报告。
- 结果证明 loopback TCP 帧进入 FreeRADIUS 的 instrumented TACACS+ decoder。既有 1,801 秒 parser-only campaign（114,199,536 executions、`cov=642`）继续作为独立的内存入口证据保留；它没有 TCP 证据，不能替代本次直接驱动轮。

## 诊断性失败尝试

以下尝试保留在结果目录，不计入验收：

- `tcp-preflight-5s-20261206`：后台线程和逐输入连接方案短测，退出 77，报告 193 字节的初始化期 LeakSanitizer 诊断，TCP 计数为 0。
- `tcp-formal-1800s-20261206`：逐输入连接版本在约 102,524 次执行后由 harness 的 `connect()` 失败并以 134 退出；之后发现 TCP 临时端口压力和未处理的递归初始化条件。该轮无效，不作为目标崩溃记录。
- `tcp-preflight-persistent-20261206`：后台解码线程与 libFuzzer 共享目标上下文，引发 AddressSanitizer heap-use-after-free；该线程版废弃。
- `tcp-formal-1800s-persistent-20261206`：持久连接线程less版本运行中卡在接收等待，手动中断并退出 72；根因为 decoder 内部的回退初始化会重置 harness TCP endpoints。移除递归初始化后重测并通过。
- `tcp-preflight-reset-20261206`：逐输入连接即便使用 `SO_LINGER` 仍遇到 harness `connect()` 失败，退出 134；不计验收。

所有诊断轮日志保留，目标 ASan/UBSan 发现不会被驱动问题混淆或改写。完整启动方式见包内 `run-host-campaign.sh`；容器入口见 `Dockerfile` 与 `enable-tcp-fuzzer.py`。


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` was short-tested with `5 122`. The wrapper built the pinned Docker image, ran the instrumented TACACS+ decoder over loopback TCP, and removed the image on exit. The fuzzer ran 138 units in 6 seconds; TCP ingress counted 1 connection and 138 frames (16 accepted, 122 rejected), `cov=588`, `ft=924`, four new units, 51 MiB peak RSS, exit 0. Final 33-input corpus replay exited 0. No ASan/UBSan/LSan report appeared. This covers the decoder test point, not a full FreeRADIUS authentication session.
