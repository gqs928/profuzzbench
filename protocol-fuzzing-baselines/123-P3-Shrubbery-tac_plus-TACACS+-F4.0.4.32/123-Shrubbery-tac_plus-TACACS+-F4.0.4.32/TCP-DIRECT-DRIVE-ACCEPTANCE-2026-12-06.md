# 123 Shrubbery tac_plus TACACS+ TCP 直接驱动验收（2026-12-06）

## 范围

目标为 Shrubbery tac_plus F4.0.4.32 的 `packet.c:read_packet()`。loopback TCP client/server endpoints 在每个 campaign 启动时建立一条连接；每次 libFuzzer callback 把一个原始 TACACS+ packet 写入 TCP stream，由目标端 socket 直接交给原版 `read_packet()`。每次输入前重置协议 sequence state，每次解析后清除超出 TACACS+ 头部所声明长度的残留数据。完整 tac_plus daemon listener、配置/用户认证策略和后端不是本次范围。

## 短测

`results/tcp-preflight-5s-20261206/`

- 5 秒、565,180 次执行和 TCP 收帧；`read_packet()` 接受 13,213、拒绝 551,967。
- libFuzzer feedback：`cov=209`、新增语料 86；峰值 RSS 461 MiB。
- fuzzer 退出码 0；最终 58 个语料回放通过，24 accepted / 34 rejected，退出码 0；无 ASan/UBSan 报告。

## TCP 正式轮

`results/tcp-formal-30m-20261206/`

- 1,800 秒、305,439,687 次 fuzz 执行和 TCP 收帧。
- `read_packet()` 接受 2,734,068、拒绝 302,705,619。
- feedback `cov=212`、`ft=1230`；新增语料 204；峰值 RSS 562 MiB。
- fuzzer 退出码 0；92 个最终语料回放通过，28 accepted / 64 rejected，退出码 0；无 ASan/UBSan/LeakSanitizer 报告。
- 既有 `formal-30m-f4.0.4.32` 是 1,801 秒 socketpair 版，118,994,251 次执行；与本 TCP 路径独立保留，不能用它替代本次 TCP 证据。

## 清理

Campaign container 使用 `--rm`，运行结束即移除。`tac-plus-benchmark:f4.0.4.32` 构建镜像已在验收后删除；Docker build cache 清理记录见本次运行环境日志。Dockerfile 固定使用本地可用的 Ubuntu 24.04 镜像仓库摘要 `fe815609...`，因为 Docker Hub 对原 digest 的 registry 请求被拒绝；依赖包安装及构建通过。
