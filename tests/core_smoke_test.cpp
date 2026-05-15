// core_smoke_test.cpp
//
// host 测试基础设施第一个用户——纯逻辑冒烟测试。
//
// 为什么从 clover::DEFER 开始：
//   1. 完全 header-only，不需要链接 krkr2core 实现，避免 GL/EGL/平台依赖。
//   2. 行为简单可观察（lambda 在作用域结束时执行一次）。
//   3. 一旦 PASSED 即证明 Catch2 + ctest + MSVC/Clang 工具链通路全部到位。
//
// 后续 Phase 1 起将在此目录下加入：
//   - tjs2_string_test.cpp     字符串与字节码工具
//   - xp3_archive_test.cpp     归档解包正确性
//   - simd_blend_test.cpp      像素混合 SIMD 输出 vs 参考实现

#include <catch2/catch_test_macros.hpp>

#include "common/Defer.h"

TEST_CASE("DEFER 在作用域结束时执行 lambda", "[defer]") {
    int call_count = 0;
    {
        DEFER(++call_count);
        REQUIRE(call_count == 0);  // lambda 尚未执行
    }
    REQUIRE(call_count == 1);  // 作用域结束后 lambda 应被调用一次
}

TEST_CASE("ScopeGuard::dismiss 可取消执行", "[defer]") {
    int call_count = 0;
    {
        auto guard = clover::make_scope_guard([&]() { ++call_count; });
        guard.dismiss();
    }
    REQUIRE(call_count == 0);  // dismiss 后不应执行
}

TEST_CASE("多个 DEFER 按 LIFO 顺序执行", "[defer]") {
    int order[3] = {0, 0, 0};
    int next_slot = 0;
    {
        DEFER(order[next_slot++] = 1);
        DEFER(order[next_slot++] = 2);
        DEFER(order[next_slot++] = 3);
    }
    // 注册顺序 1→2→3，析构顺序 3→2→1（栈语义）
    REQUIRE(order[0] == 3);
    REQUIRE(order[1] == 2);
    REQUIRE(order[2] == 1);
}
