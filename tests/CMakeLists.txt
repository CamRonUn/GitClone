set(this GoogleTests)
project(${this})

set(SOURCE
    helper_tests/sha256_test.cpp
    ../src/Sha256/sha256.h
    ../src/Sha256/sha256.cpp
)

find_package(OpenSSL REQUIRED)
add_executable(${this} ${SOURCE})

target_link_libraries(${this} PRIVATE
        GTest::gtest_main
        OpenSSL::Crypto
)

include(GoogleTest)
gtest_discover_tests(${this})

