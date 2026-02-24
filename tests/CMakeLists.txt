include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)

add_executable(chronos_tests
  test_smoke.cpp
)
target_link_libraries(chronos_tests PRIVATE chronos::chronos Catch2::Catch2WithMain)

add_test(NAME chronos_tests COMMAND chronos_tests)
