# 第 96 项验收：Apache Qpid Proton AMQP 0.41.1

## 范围与锁定

- 目标：Apache Qpid Proton C 的 AMQP 1.0 connection-driver fuzz harness，`c/tests/fuzz/fuzz-connection-driver.c`。
- 上游稳定版：0.41.1；commit `7e7955fce49282e050c786a8e33c2c394c92c67c`；归档 SHA-512 见 `source-sha512sums.txt`。
- 引擎：LLVM libFuzzer，ASan；文件语料模式。该目标覆盖 Proton C AMQP 连接驱动解析路径，不等同于完整 broker/server 端到端测试。
- 正式运行：单 CPU、4 GiB 内存上限，配置 1,800 秒；本轮实测 1,801.150 秒，fuzzer 退出码 0。

## 结果

- 8 个协议种子在正式运行前全部通过 SHA-256 检查与目标回放；0 个异常、超时或 sanitizer 报告。
- libFuzzer：24,722,767 次执行，平均 13,727 exec/s，最终 `cov=5792`、`ft=12379`，峰值 RSS 466 MiB；队列 4,520 条，约 907 KiB。
- 跑后对 4,521 个正式语料文件独立回放：0 失败、0 超时、0 sanitizer 报告。
- 本轮无 artifact/crash/hang 候选。队列回放、引擎日志和统计原样保留在本目录。
- 结论：完成 0.41.1 的 30 分钟基准化基线；`cov`/`ft` 是 libFuzzer 反馈计数，不是源码行覆盖率。

## 可复现入口

- `Dockerfile`：固定 Ubuntu 基础镜像、构建依赖和 Proton 源码。
- `run.sh`：执行 1,800 秒正式轮并保存前后种子检查、语料回放与日志。
- `replay.py`：独立回放保存的输入文件。
- `seeds/`：8 个 AMQP transcript 种子及 `SHA256SUMS`。
- `results/qpid-proton-96-formal/`：本轮原始日志、配置锁、语料、退出码和回放证据。

## 镜像清理

- 交付 ZIP CRC 与 SHA-256 校验完成后，按精确 ID 删除专用镜像 `sha256:1ab1e78910ebccbc6635d3c2e097849dbe3ebda6889d3c1f917222c52faa28b0`（tag `qpid-proton-amqp-benchmark:0.41.1`）。
- 2026-11-17 复核时，`docker image inspect` 返回该 ID 不存在，按该 ID 查询容器也无残留；没有执行全局 prune。证据见 `image-cleanup.txt`。
