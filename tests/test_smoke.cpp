#include <catch2/catch_test_macros.hpp>
#include <chronos/chronos.hpp>

TEST_CASE("kernel boots") {
  chronos::kernel k{};
  k.boot();
  SUCCEED();
}
