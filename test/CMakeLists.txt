enable_testing()

add_executable(test_fn_is_complete_sql test_fn_is_complete_sql.cpp)
target_link_libraries(test_fn_is_complete_sql PRIVATE GTest::gtest_main)
# add_test(NAME unit_test COMMAND test_fn_is_complete_sql)
include(GoogleTest)
gtest_discover_tests(test_fn_is_complete_sql)