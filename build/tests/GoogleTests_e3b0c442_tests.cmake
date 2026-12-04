add_test([=[sha256_test.size_test]=]  /Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests [==[--gtest_filter=sha256_test.size_test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[sha256_test.size_test]=]
  PROPERTIES
    
    _CMAKE_TEST_BUILD_DEPENDS [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests]==]
    DEF_SOURCE_LINE [==[/Users/camerontaylor/CLionProjects/GitClone/tests/helper_tests/sha256_test.cpp:8]==]
    WORKING_DIRECTORY [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[sha256_test.mutation_test]=]  /Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests [==[--gtest_filter=sha256_test.mutation_test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[sha256_test.mutation_test]=]
  PROPERTIES
    
    _CMAKE_TEST_BUILD_DEPENDS [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests]==]
    DEF_SOURCE_LINE [==[/Users/camerontaylor/CLionProjects/GitClone/tests/helper_tests/sha256_test.cpp:13]==]
    WORKING_DIRECTORY [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[sha256_test.same_string_test]=]  /Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests [==[--gtest_filter=sha256_test.same_string_test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[sha256_test.same_string_test]=]
  PROPERTIES
    
    _CMAKE_TEST_BUILD_DEPENDS [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests]==]
    DEF_SOURCE_LINE [==[/Users/camerontaylor/CLionProjects/GitClone/tests/helper_tests/sha256_test.cpp:21]==]
    WORKING_DIRECTORY [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[sha256_test.empty_test]=]  /Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests [==[--gtest_filter=sha256_test.empty_test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[sha256_test.empty_test]=]
  PROPERTIES
    
    _CMAKE_TEST_BUILD_DEPENDS [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests/GoogleTests]==]
    DEF_SOURCE_LINE [==[/Users/camerontaylor/CLionProjects/GitClone/tests/helper_tests/sha256_test.cpp:29]==]
    WORKING_DIRECTORY [==[/Users/camerontaylor/CLionProjects/GitClone/build/tests]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
set(GoogleTests_TESTS [==[sha256_test.size_test]==] [==[sha256_test.mutation_test]==] [==[sha256_test.same_string_test]==] [==[sha256_test.empty_test]==])
