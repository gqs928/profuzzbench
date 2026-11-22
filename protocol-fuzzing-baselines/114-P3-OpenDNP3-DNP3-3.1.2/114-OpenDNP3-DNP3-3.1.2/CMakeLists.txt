cmake_minimum_required(VERSION 3.20)
project(opendnp3_fuzz_profile LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(DNP3_TLS OFF)

# The upstream 3.1.2 library CMake files call these formatting hooks. They are
# quality-tool hooks only and are intentionally no-ops in this locked build.
function(clang_format)
endfunction()
function(clang_tidy)
endfunction()

find_package(Threads REQUIRED)
add_library(ser4cpp INTERFACE)
target_include_directories(ser4cpp INTERFACE /opt/deps/ser4cpp/src)
add_library(exe4cpp INTERFACE)
target_include_directories(exe4cpp INTERFACE /opt/deps/exe4cpp/src)
add_library(asio INTERFACE)
target_include_directories(asio INTERFACE /opt/deps/asio/asio/asio/include)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
target_link_libraries(asio INTERFACE Threads::Threads)

add_compile_options(-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined)
add_link_options(-fsanitize=address,undefined)

add_subdirectory(/opt/upstream/lib ${CMAKE_BINARY_DIR}/opendnp3)
add_subdirectory(/opt/upstream/tests/dnp3mocks ${CMAKE_BINARY_DIR}/dnp3mocks)

add_executable(fuzzoutstation /opt/upstream/tests/fuzz/fuzzoutstation.cpp)
target_link_libraries(fuzzoutstation PRIVATE dnp3mocks)
target_compile_options(fuzzoutstation PRIVATE -fsanitize=fuzzer,address,undefined)
target_link_options(fuzzoutstation PRIVATE -fsanitize=fuzzer,address,undefined)
