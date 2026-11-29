# SSH Client Seeds

The corpus is the server-to-client byte stream consumed by the upstream `ssh2_client_fuzzer`. It includes an SSH identification string and a KEXINIT response captured from a local OpenSSH server; this drives libssh2 beyond banner parsing into key-exchange negotiation.
