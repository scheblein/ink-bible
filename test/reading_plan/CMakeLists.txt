add_executable(ReadingPlanTest
  ReadingPlanTest.cpp
  ${REPO_ROOT}/lib/BibleCanon/ReadingPlan.cpp
)

target_include_directories(ReadingPlanTest PRIVATE ${REPO_ROOT}/lib/BibleCanon)

target_link_libraries(ReadingPlanTest PRIVATE
  crosspoint_test_common
  GTest::gtest_main
)

gtest_discover_tests(ReadingPlanTest)
