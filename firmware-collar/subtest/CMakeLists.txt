cmake_minimum_required(VERSION 3.16)
# Same chip and memory settings as the collar firmware.
set(SDKCONFIG_DEFAULTS "${CMAKE_CURRENT_LIST_DIR}/../sdkconfig.defaults")
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(cownect_collar_subtest)
