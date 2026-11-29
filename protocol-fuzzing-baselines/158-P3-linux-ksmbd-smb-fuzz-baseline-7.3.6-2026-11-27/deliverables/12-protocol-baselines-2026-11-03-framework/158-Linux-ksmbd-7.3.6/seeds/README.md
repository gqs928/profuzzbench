# SMB2 seed

`smb2-negotiate.syz` opens an IPv4 TCP socket, connects to guest loopback port 445, sends one SMB2_10 NEGOTIATE request, reads the server response, and closes the socket. The packet bytes match a standard Impacket SMB2_NEGOTIATE request. This seed only establishes the server's protocol entry point; it does not authenticate or connect to a share.
