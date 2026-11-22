# Follow chrony's own test/unit/Makefile linkage pattern: compile the original
# ntp_core.c inside the harness, and link the other chronyd objects for helpers.
CHRONY_BENCH_OBJS := $(filter-out main.o ntp_core.o,$(OBJS))

.PHONY: benchmark-fuzzer benchmark-replay
benchmark-fuzzer: /opt/benchmark/build/fuzz_ntp_packet.o $(CHRONY_BENCH_OBJS)
	$(CC) $(CFLAGS) -fsanitize=fuzzer,address,undefined -Wl,--gc-sections \
	  -o /opt/benchmark/build/fuzzer_ntp_packet $^ $(LDFLAGS) $(LIBS) $(EXTRA_LIBS)

benchmark-replay: /opt/benchmark/build/ntp_packet_replay.o $(CHRONY_BENCH_OBJS)
	$(CC) $(CFLAGS) -fsanitize=fuzzer-no-link,address,undefined -Wl,--gc-sections \
	  -o /opt/benchmark/build/ntp_packet_replay $^ $(LDFLAGS) $(LIBS) $(EXTRA_LIBS)

/opt/benchmark/build/fuzz_ntp_packet.o: /opt/benchmark/fuzz_ntp_packet.c
	clang-18 $(CFLAGS) -I/tmp/chrony-src -c $< -o $@

/opt/benchmark/build/ntp_packet_replay.o: /opt/benchmark/fuzz_ntp_packet.c
	clang-18 $(CFLAGS) -DREPLAY_MAIN -I/tmp/chrony-src -c $< -o $@
