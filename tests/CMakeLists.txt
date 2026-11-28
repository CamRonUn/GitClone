set(this GoogleTests)
project(${this})

set(SOURCE
    helper_tests/sha256_test.cpp
        helper_tests/HuffMan_Tests.cpp
)

add_executable(${this} ${SOURCE})
add_subdirectory(${CMAKE_SOURCE_DIR}/lib/googletest ${CMAKE_BINARY_DIR}/googletest)

target_link_libraries(${this} PRIVATE
        GTest::gtest_main
        helpers
)

include(GoogleTest)
gtest_discover_tests(${this})

