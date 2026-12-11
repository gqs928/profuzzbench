# Copyright (C) 2019 by Sukchan Lee <acetcom@gmail.com>

# This file is part of Open5GS.

# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

libdiameter_s6a_sources = files('''
    ogs-diameter-s6a.h

    message.h

    dict.c
    message.c
'''.split())

libdiameter_s6a_inc = include_directories('.')

libdiameter_s6a = library('ogsdiameter-s6a',
    sources : libdiameter_s6a_sources,
    version : libogslib_version,
    c_args : libdiameter_common_cc_flags,
    include_directories : [libdiameter_s6a_inc, libcrypt_inc],
    dependencies : libdiameter_common_dep,
    install : true)

libdiameter_s6a_dep = declare_dependency(
    link_with : libdiameter_s6a,
    include_directories : [libdiameter_s6a_inc, libcrypt_inc],
    dependencies : libdiameter_common_dep)

if get_option('fuzzing')
    executable(
        'open5gs_s6a_diameter_fuzz',
        sources : files('../../../tests/fuzzing/diameter-s6a-message-fuzz.c'),
        c_args : ['-fsanitize=fuzzer-no-link'],
        dependencies : [libdiameter_s6a_dep],
        link_args : [get_option('lib_fuzzing_engine'), '-lm'],
        install : false)

    executable(
        'open5gs_s6a_diameter_tcp_fuzz',
        sources : files('../../../tests/fuzzing/diameter-s6a-tcp-fuzz.c'),
        c_args : ['-fsanitize=fuzzer-no-link'],
        dependencies : [libdiameter_s6a_dep],
        link_args : [get_option('lib_fuzzing_engine'), '-lm', '-pthread'],
        install : false)

    executable(
        'open5gs_s6a_diameter_replay',
        sources : files('../../../tests/fuzzing/diameter-s6a-message-fuzz.c',
                         '../../../tests/fuzzing/diameter-s6a-replay.c'),
        c_args : ['-fsanitize=fuzzer-no-link'],
        dependencies : [libdiameter_s6a_dep],
        link_args : [
            '-fsanitize=address,undefined',
            '/usr/lib/llvm-18/lib/clang/18/lib/linux/libclang_rt.fuzzer_no_main-x86_64.a',
            '-lm',
        ],
        install : false)
endif
