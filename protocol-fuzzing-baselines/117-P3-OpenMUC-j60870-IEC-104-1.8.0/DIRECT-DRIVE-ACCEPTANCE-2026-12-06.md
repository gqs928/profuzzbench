# 117 OpenMUC j60870 1.8.0 直接网络驱动验收

## 驱动方式

新增 Jazzer 入口启动真实 j60870 `Server` 并绑定 loopback TCP。每个 fuzz input 使用新 TCP 连接，先完成 IEC-104 STARTDT act/con，再发送 APCI/ASDU 字节；服务端连接及 ASDU listener 回调作为协议到达证据。原进程内 APCI/ASDU parser 验收保持独立，不能替代网络路径。

Jazzer SSRF guard 仅对白名单中的 ephemeral loopback host/port 放行。构建使用 OpenMUC 上游 1.8.0 JAR、Jazzer 0.30.0；本机无 JDK，使用隔离目录中的 ECJ 3.39 编译器，不改系统环境。

## 短测

r3 短测计时6秒、Jazzer报告8秒，exit 0；739 executions（含96个初始 corpus replay）、738个服务端连接、74个ASDU回调、11 new units、峰值RSS约748 MiB。前置r1因 SSRF guard 被拦截、r2仅有连接而无 ASDU 回调，均列为排除诊断；r2揭示并修复 STARTDT 握手缺失。

## 正式轮

- 请求1,800秒，Jazzer报告完成1,801秒；fuzzer exit 0。
- 45,341 executions，269 new units，峰值RSS 808 MiB。
- 45,340个服务端连接、7,064条 ASDU 回调。
- 日志记录175次异步线程未捕获 `NullPointerException`：`Connection$1.run(Connection.java:411)` 调用 listener 时 `aSduListener` 已为空。该目标 finding 不可过滤；exit 0 只表示定时轮完成，不代表无发现通过。
- 未产生 Jazzer crash artifact；正式进程及入口 wrapper 已退出，无遗留 fuzz 进程。

## 结论

直接协议驱动链路有效，短测与正式轮均确认服务端真实处理 IEC-104 ASDUs。新增网络路径验收发现目标异步 listener NPE（175次），因此记录为“正式轮完成，有目标异常”，不标为 clean pass。旧正式验收保留其原 parser 路径及 Type 102 finding，互不替代。

## 证据

- 入口源码：`j60870-benchmark/fuzzer/NetworkJ60870Fuzzer.java`
- 构建/运行：`j60870-benchmark/build-direct-network.sh`、`j60870-benchmark/run-direct-network-smoke.sh`
- 短测：`j60870-benchmark/network-build/results/direct-network-smoke-r3-2026-12-06/`
- 正式轮：`j60870-benchmark/network-build/results/direct-network-formal-30m-2026-12-06/`
- 失败尝试诊断：`j60870-benchmark/network-build/results/diagnostics/README.md`
- 原 parser 验收：`j60870-benchmark/ACCEPTANCE.md`
