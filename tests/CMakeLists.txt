# krkr2 引擎核心模块的 host gtest/Catch2 测试套件
#
# 设计原则：
#   1. 仅测试不依赖 GL 上下文的纯逻辑模块（base、tjs2 字节码、common 工具等）。
#   2. 渲染管线、ANGLE EGL、Flutter 桥接相关测试不在这里，留待 Android 真机集成验证。
#   3. 目标：Windows host 上 ctest 秒级跑完，作为每日开发主要的回归门槛。
cmake_minimum_required(VERSION 3.19)

find_package(Catch2 3 REQUIRED)
include(Catch)

# ---------------------------------------------------------------------------
# core_smoke_test
# 验证：测试基础设施可用（Catch2 链接、ctest 发现、断言生效）。
# 当此测试在 ctest 中出现 PASSED 时说明 host gtest 通路打通。
# ---------------------------------------------------------------------------
add_executable(core_smoke_test
    core_smoke_test.cpp
)

target_include_directories(core_smoke_test PRIVATE
    ${KRKR2CORE_PATH}
    ${KRKR2CORE_PATH}/common
)

target_link_libraries(core_smoke_test PRIVATE
    Catch2::Catch2WithMain
)

target_compile_features(core_smoke_test PRIVATE cxx_std_17)

catch_discover_tests(core_smoke_test)
