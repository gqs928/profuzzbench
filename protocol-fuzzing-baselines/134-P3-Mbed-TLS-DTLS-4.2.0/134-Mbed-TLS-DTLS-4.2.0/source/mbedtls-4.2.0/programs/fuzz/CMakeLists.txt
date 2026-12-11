set(libs
    ${mbedtls_target}
    ${CMAKE_THREAD_LIBS_INIT}
)

find_library(FUZZINGENGINE_LIB FuzzingEngine)
if(FUZZINGENGINE_LIB)
    project(fuzz CXX)
endif()

set(executables_no_common_c
    fuzz_x509crl
    fuzz_x509crt
    fuzz_x509csr
    fuzz_pkcs7
)
add_dependencies(${programs_target} ${executables_no_common_c})

set(executables_with_common_c
    fuzz_client
    fuzz_dtlsclient
    fuzz_dtlsserver
    fuzz_server
)
add_dependencies(${programs_target} ${executables_with_common_c})

foreach(exe IN LISTS executables_no_common_c executables_with_common_c)

    set(exe_sources
        ${exe}.c
        $<TARGET_OBJECTS:mbedtls_test_helpers>
        $<TARGET_OBJECTS:mbedtls_test>)
    if(NOT FUZZINGENGINE_LIB)
        list(APPEND exe_sources ${MBEDTLS_DIR}/tf-psa-crypto/programs/fuzz/fuzz_onefile.c)
    endif()

    # This emulates "if ( ... IN_LIST ... )" which becomes available in CMake 3.3
    list(FIND executables_with_common_c ${exe} exe_index)
    if(${exe_index} GREATER -1)
        list(APPEND exe_sources ${MBEDTLS_DIR}/tf-psa-crypto/programs/fuzz/fuzz_common.c)
    endif()

    add_executable(${exe} ${exe_sources})
    set_base_compile_options(${exe})
    target_include_directories(${exe} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../framework/tests/include
                                              ${CMAKE_CURRENT_SOURCE_DIR}/../../tf-psa-crypto/programs/fuzz/
                                              ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/include)

    if (NOT FUZZINGENGINE_LIB)
        target_link_libraries(${exe} ${libs})
    else()
        target_link_libraries(${exe} ${libs} FuzzingEngine)
        SET_TARGET_PROPERTIES(${exe} PROPERTIES LINKER_LANGUAGE CXX)
    endif()

endforeach()

add_executable(fuzz_dtlsserver_udp
    fuzz_dtlsserver_udp.c fuzz_dtlsserver_direct.c
    ${MBEDTLS_DIR}/tf-psa-crypto/programs/fuzz/fuzz_common.c
    $<TARGET_OBJECTS:mbedtls_test_helpers> $<TARGET_OBJECTS:mbedtls_test>)
set_base_compile_options(fuzz_dtlsserver_udp)
target_include_directories(fuzz_dtlsserver_udp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../framework/tests/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../tf-psa-crypto/programs/fuzz/
    ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/include)
if(NOT FUZZINGENGINE_LIB)
    target_sources(fuzz_dtlsserver_udp PRIVATE ${MBEDTLS_DIR}/tf-psa-crypto/programs/fuzz/fuzz_onefile.c)
endif()
if(NOT FUZZINGENGINE_LIB)
    target_link_libraries(fuzz_dtlsserver_udp ${libs})
else()
    target_link_libraries(fuzz_dtlsserver_udp ${libs} FuzzingEngine)
    set_target_properties(fuzz_dtlsserver_udp PROPERTIES LINKER_LANGUAGE CXX)
endif()
add_dependencies(${programs_target} fuzz_dtlsserver_udp)
