cmake_minimum_required(VERSION 3.20)
project(lib60870_asdu_fuzz C)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(BUILD_HAL ON CACHE BOOL "" FORCE)
set(BUILD_COMMON ON CACHE BOOL "" FORCE)

# This release's InformationObject VFT stores concrete destructors through
# explicit incompatible-function-pointer casts. UBSan's `function` check fires
# on every normal InformationObject_destroy dispatch. Exclude only that check
# from this one upstream translation unit; retain the remaining UBSan checks,
# ASan, and libFuzzer instrumentation across the target.
add_subdirectory(/opt/upstream/lib60870-C /opt/build/lib60870)

if(NOT TARGET lib60870)
  message(FATAL_ERROR "Expected the upstream lib60870 static target")
endif()

# Source properties are directory-scoped in CMake; set this in the directory
# that owns the imported static-library target.
set_source_files_properties(
  /opt/upstream/lib60870-C/src/iec60870/cs101/cs101_information_objects.c
  TARGET_DIRECTORY lib60870
  PROPERTIES COMPILE_OPTIONS "-fno-sanitize=function"
)

target_compile_options(lib60870 PRIVATE
  -O1 -g -fno-omit-frame-pointer
  -fsanitize=fuzzer-no-link,address,undefined
)

add_executable(fuzz_asdu source/fuzz_asdu.c)
target_include_directories(fuzz_asdu PRIVATE
  /opt/upstream/lib60870-C/src/inc/api
  /opt/upstream/lib60870-C/src/inc/internal
  /opt/upstream/lib60870-C/src/common/inc
  /opt/upstream/lib60870-C/src/hal/inc
)
target_compile_options(fuzz_asdu PRIVATE
  -O1 -g -fno-omit-frame-pointer
  -fsanitize=fuzzer-no-link,address,undefined
)
target_link_options(fuzz_asdu PRIVATE -fsanitize=fuzzer,address,undefined)
target_link_libraries(fuzz_asdu PRIVATE lib60870 pthread m rt)
