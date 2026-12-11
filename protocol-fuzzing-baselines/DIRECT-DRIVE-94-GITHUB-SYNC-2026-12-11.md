# 94 项本地文件同步说明

2026-12-11：同步本地交付包中的入口、脚本、来源文件和既有记录。该同步本身不是运行验收；各项目验收限制、崩溃和未完成项以项目记录为准。

## 大文件

GitHub 限制单文件大小，以下文件采用压缩或分卷保存：

- 131 `results/unified-entry-short-20261211/build.log`：gzip 压缩上传为 results/unified-entry-short-20261211/build.log.gz。
- 131 `results/direct-udp-formal-20261207/replay-final.log`：gzip 压缩上传为 results/direct-udp-formal-20261207/replay-final.log.gz。
- 131 `results/direct-udp-formal-20261207/build-fuzzer-final.log`：gzip 压缩上传为 results/direct-udp-formal-20261207/build-fuzzer-final.log.gz。
- 132 `results/formal-30m/run.log`：gzip 压缩上传为 results/formal-30m/run.log.gz。
- 158 `linux-7.3.6.tar.xz`：分卷 2 个；SHA-256 8183d475a76a0faffa92d6cd500af421f589dfd0300a0f1060bb875e11d45723。

158 号需要原始源码包时，在其目录运行 `cat linux-7.3.6.tar.xz.part* > linux-7.3.6.tar.xz`，并使用上面的 SHA-256 校验。日志可使用 `gzip -dk <文件名>.gz` 还原。
