# Prints the spdlog ABI options (see commonlib_spdlog_options) of a vcpkg-installed spdlog, for the
# prebuilt bundle's DEPENDENCY_VERSIONS.txt stamp.
# Run: cmake -DSPDLOG_ROOT=<vcpkg_installed>/<triplet> -P cmake/print-spdlog-options.cmake
cmake_minimum_required(VERSION 3.19)
include("${CMAKE_CURRENT_LIST_DIR}/Prebuilt.cmake")

set(_targets "${SPDLOG_ROOT}/share/spdlog/spdlogConfigTargets.cmake")
if(NOT EXISTS "${_targets}")
    message(FATAL_ERROR "spdlog is not installed under ${SPDLOG_ROOT}")
endif()
file(STRINGS "${_targets}" _lines REGEX "INTERFACE_COMPILE_DEFINITIONS")
set(_defs)
foreach(_line IN LISTS _lines)
    if(_line MATCHES "INTERFACE_COMPILE_DEFINITIONS \"([^\"]*)\"")
        list(APPEND _defs ${CMAKE_MATCH_1})
    endif()
endforeach()
commonlib_spdlog_options("${_defs}" "${SPDLOG_ROOT}/include" _options)
execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "${_options}")
