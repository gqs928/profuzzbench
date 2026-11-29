#!/bin/sh
set -eu

cd "$(dirname "$0")"
exec tools/jazzer \
    --cp=results/build/classes:deps/commons-lang3-3.0.jar:deps/log4j-1.2.17.jar:deps/rxtx-2.1.7.jar \
    --target_class=com.serotonin.bacnet4j.npdu.ip.BACnet4JFuzzer \
    '--instrumentation_includes=com.serotonin.bacnet4j.**:org.free.bacnet4j.**' \
    "$@"
