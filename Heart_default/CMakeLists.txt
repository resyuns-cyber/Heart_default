cmake_minimum_required(VERSION 3.16)


project(
    Heart_default
    LANGUAGES CXX
)


# ================================================================
#
# C++ 标准
#
# ================================================================

set(
    CMAKE_CXX_STANDARD
    17
)

set(
    CMAKE_CXX_STANDARD_REQUIRED
    ON
)


# ================================================================
#
# Qt
#
# ================================================================

find_package(
    Qt6
    REQUIRED COMPONENTS
    Core
)


# ================================================================
#
# 创建 DLL 插件
#
# ================================================================

add_library(
    Heart_default
    SHARED

    Heart_default.cpp
    Heart_default.h

    IPlugin.h
)


# ================================================================
#
# Qt 自动处理
#
# ================================================================

set_target_properties(
    Heart_default
    PROPERTIES

    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)


# ================================================================
#
# 链接 Qt
#
# ================================================================

target_link_libraries(
    Heart_default
    PRIVATE

    Qt6::Core
)


# ================================================================
#
# 包含目录
#
# ================================================================

target_include_directories(
    Heart_default
    PRIVATE

    ${CMAKE_CURRENT_SOURCE_DIR}
)