# Post-processing attempt 1

The 1,800.043-second AFLNet campaign completed. The original queue-replay wrapper returned exit code 1 and left an empty summary; no fuzz campaign was restarted.

Root cause: the replay script classified every file whose suffix was .raw as an original seed transcript. AFLNet's replayable-queue names preserve the seed's .raw suffix (for example, id:...,orig:seed_3_active_port.raw), but their bytes are AFLNet's little-endian uint32 length-prefixed packet format. The script then rejected the first such item as a malformed CRLF transcript and exited before writing a summary.

The replay script has been corrected to use the raw transcript parser only for filenames beginning with seed_. The queue will be replayed from the saved campaign output; this repair does not alter or rerun the 30-minute campaign. The empty summary, exit code, and server log from the failed wrapper attempt are preserved here.
