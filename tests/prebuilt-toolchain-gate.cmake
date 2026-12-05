# Unit test for the prebuilt bundle's toolchain gate in cmake/Prebuilt.cmake: a bundle must only be
# linked by a consumer of the same compiler family and a compatible version.
# Run: cmake -P tests/prebuilt-toolchain-gate.cmake
cmake_minimum_required(VERSION 3.19)
include("${CMAKE_CURRENT_LIST_DIR}/../cmake/Prebuilt.cmake")

set(_tmp "${CMAKE_CURRENT_LIST_DIR}/.toolchain-gate-tmp")
file(REMOVE_RECURSE "${_tmp}")
file(MAKE_DIRECTORY "${_tmp}/legacy" "${_tmp}/clangcl" "${_tmp}/msvc19_44")
file(WRITE "${_tmp}/clangcl/TOOLCHAIN_ID.txt" "clangcl")
file(WRITE "${_tmp}/clangcl/TOOLSET_VERSION.txt" "20.1.7")
file(WRITE "${_tmp}/msvc19_44/TOOLCHAIN_ID.txt" "msvc")
file(WRITE "${_tmp}/msvc19_44/TOOLSET_VERSION.txt" "19.44.35207")

set(_failed FALSE)
function(expect name id variant version dir want)
    set(CMAKE_CXX_COMPILER_ID "${id}")
    set(CMAKE_CXX_COMPILER_FRONTEND_VARIANT "${variant}")
    set(CMAKE_CXX_COMPILER_VERSION "${version}")
    _commonlib_prebuilt_toolset_compatible("${dir}" got)
    if(got STREQUAL want)
        message(STATUS "PASS ${name}")
    else()
        message(SEND_ERROR "FAIL ${name}: compatible=${got}, expected ${want}")
    endif()
endfunction()

expect("msvc consumer, unstamped bundle" MSVC MSVC 19.44.35207 "${_tmp}/legacy" TRUE)
expect("clang-cl consumer, unstamped (MSVC) bundle" Clang MSVC 20.1.7 "${_tmp}/legacy" FALSE)
expect("clang-cl consumer, same clang version" Clang MSVC 20.1.9 "${_tmp}/clangcl" TRUE)
expect("clang-cl consumer, other clang minor" Clang MSVC 20.2.0 "${_tmp}/clangcl" FALSE)
expect("clang-cl consumer, other clang major" Clang MSVC 19.1.0 "${_tmp}/clangcl" FALSE)
expect("msvc consumer, clangcl bundle" MSVC MSVC 19.44.35207 "${_tmp}/clangcl" FALSE)
expect("msvc consumer, same toolset" MSVC MSVC 19.44.35300 "${_tmp}/msvc19_44" TRUE)
expect("msvc consumer, newer toolset" MSVC MSVC 19.50.1 "${_tmp}/msvc19_44" TRUE)
expect("msvc consumer, older toolset" MSVC MSVC 19.43.34808 "${_tmp}/msvc19_44" FALSE)
expect("msvc consumer, newer major" MSVC MSVC 20.0.1 "${_tmp}/msvc19_44" FALSE)
expect("msvc consumer, older major" MSVC MSVC 18.50.1 "${_tmp}/msvc19_44" FALSE)
expect("other compiler, unstamped bundle" GNU GNU 14.2.0 "${_tmp}/legacy" FALSE)

set(_complete_dir "${_tmp}/complete")
file(MAKE_DIRECTORY "${_complete_dir}/include" "${_complete_dir}/lib" "${_complete_dir}/extern/openvr/headers")
file(WRITE "${_complete_dir}/lib/CommonLibSSE.lib" "")
file(WRITE "${_complete_dir}/lib/openvr_api.lib" "")
_commonlib_prebuilt_complete("${_complete_dir}" _got_missing_shared)
if(_got_missing_shared STREQUAL "FALSE")
    message(STATUS "PASS prebuilt completeness rejects bundle missing commonlib-shared.lib")
else()
    message(SEND_ERROR "FAIL prebuilt completeness missing commonlib-shared.lib: got ${_got_missing_shared}, expected FALSE")
endif()
file(WRITE "${_complete_dir}/lib/commonlib-shared.lib" "")
_commonlib_prebuilt_complete("${_complete_dir}" _got_complete)
if(_got_complete STREQUAL "TRUE")
    message(STATUS "PASS prebuilt completeness accepts bundle with commonlib-shared.lib")
else()
    message(SEND_ERROR "FAIL prebuilt completeness with commonlib-shared.lib: got ${_got_complete}, expected TRUE")
endif()

include("${CMAKE_CURRENT_LIST_DIR}/../cmake/CommonLibSharedOptions.cmake")
function(expect_missing name definitions want)
    set(COMMONLIB_INI ON)
    set(COMMONLIB_JSON ON)
    set(COMMONLIB_TOML OFF)
    set(COMMONLIB_RANDOM OFF)
    commonlib_missing_shared_options("${definitions}" got)
    if(got STREQUAL want)
        message(STATUS "PASS ${name}")
    else()
        message(SEND_ERROR "FAIL ${name}: missing='${got}', expected '${want}'")
    endif()
endfunction()

expect_missing("exported package with the requested features"
    "$<$<BOOL:ON>:COMMONLIB_OPTION_INI=1>;$<$<BOOL:ON>:COMMONLIB_OPTION_JSON=1>" "")
expect_missing("exported package without a requested feature"
    "$<$<BOOL:ON>:COMMONLIB_OPTION_INI=1>;$<$<BOOL:OFF>:COMMONLIB_OPTION_JSON=1>" "json")
expect_missing("plain definitions" "COMMONLIB_OPTION_INI=1;COMMONLIB_OPTION_JSON=1" "")
expect_missing("package without definitions" "_defs-NOTFOUND" "ini;json")

# The dependency gate: each stamped package must match the bundle's major.minor.
file(MAKE_DIRECTORY "${_tmp}/deps")
file(WRITE "${_tmp}/deps/DEPENDENCY_VERSIONS.txt" "fmt 12.2.0\nspdlog 1.17.0\n")
function(expect_deps name fmt spdlog dir want)
    set(fmt_VERSION "${fmt}")
    set(spdlog_VERSION "${spdlog}")
    _commonlib_prebuilt_deps_compatible("${dir}" got)
    if(got STREQUAL want)
        message(STATUS "PASS ${name}")
    else()
        message(SEND_ERROR "FAIL ${name}: compatible=${got}, expected ${want}")
    endif()
endfunction()

expect_deps("same fmt and spdlog minors" 12.2.1 1.17.0 "${_tmp}/deps" TRUE)
expect_deps("older fmt minor" 12.1.0 1.17.0 "${_tmp}/deps" FALSE)
expect_deps("older spdlog minor" 12.2.0 1.16.0 "${_tmp}/deps" FALSE)
expect_deps("unstamped bundle" 12.1.0 1.16.0 "${_tmp}/legacy" TRUE)

# spdlog's format backend and wide-char options must match the bundle's stamp exactly.
file(MAKE_DIRECTORY "${_tmp}/opts")
file(WRITE "${_tmp}/opts/DEPENDENCY_VERSIONS.txt"
    "spdlog 1.17.0
spdlog_options SPDLOG_FMT_EXTERNAL,SPDLOG_WCHAR_TO_UTF8_SUPPORT
")
function(expect_options name options want)
    set(spdlog_VERSION 1.17.0)
    set(spdlog_ABI_OPTIONS "${options}")
    _commonlib_prebuilt_deps_compatible("${_tmp}/opts" got)
    if(got STREQUAL want)
        message(STATUS "PASS ${name}")
    else()
        message(SEND_ERROR "FAIL ${name}: compatible=${got}, expected ${want}")
    endif()
endfunction()

expect_options("same spdlog options" "SPDLOG_FMT_EXTERNAL,SPDLOG_WCHAR_TO_UTF8_SUPPORT" TRUE)
expect_options("std::format spdlog" "SPDLOG_USE_STD_FORMAT,SPDLOG_WCHAR_TO_UTF8_SUPPORT" FALSE)
expect_options("spdlog without wchar" "SPDLOG_FMT_EXTERNAL" FALSE)
expect_options("spdlog not found" "NOTFOUND" TRUE)
expect_deps("options-stamped bundle, versions only" 12.2.0 1.17.0 "${_tmp}/deps" TRUE)

# The options come from spdlog's exported definitions and its tweakme.h, sorted and de-duplicated.
file(WRITE "${_tmp}/opts/spdlog/tweakme.h"
    "// #define SPDLOG_USE_STD_FORMAT
#define SPDLOG_WCHAR_TO_UTF8_SUPPORT
#define SPDLOG_FMT_EXTERNAL
")
commonlib_spdlog_options("SPDLOG_COMPILED_LIB;SPDLOG_FMT_EXTERNAL" "${_tmp}/opts" got)
if(got STREQUAL "SPDLOG_FMT_EXTERNAL,SPDLOG_WCHAR_TO_UTF8_SUPPORT")
    message(STATUS "PASS spdlog options from definitions and tweakme.h")
else()
    message(SEND_ERROR "FAIL spdlog options from definitions and tweakme.h: got '${got}'")
endif()

file(REMOVE_RECURSE "${_tmp}")
