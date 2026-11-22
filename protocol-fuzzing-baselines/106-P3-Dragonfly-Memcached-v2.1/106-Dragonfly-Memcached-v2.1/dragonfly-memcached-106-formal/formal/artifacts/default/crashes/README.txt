Command line used to find this crash:

/usr/bin/afl-fuzz -i /results/formal/fuzz-seeds -o /results/formal/artifacts -V 1800 -m none -t 2000+ -G 65536 -- /opt/dragonfly/dragonfly --bind=127.0.0.1 --port=6379 --memcached_port=11211 --afl_target_port=11211 --admin_port=0 --proactor_threads=1 --version_check=false --dbfilename= --afl_loop_limit=1 --logtostderr

If you can't reproduce a bug outside of afl-fuzz, be sure to set the same
memory limit. The limit used for this fuzzing session was 0 B.

Need a tool to minimize test cases before investigating the crashes or sending
them to a vendor? Check out the afl-tmin that comes with the fuzzer!

Found any cool bugs in open-source tools using afl-fuzz? If yes, please post
to https://github.com/AFLplusplus/AFLplusplus/issues/286 once the issues
 are fixed :)

