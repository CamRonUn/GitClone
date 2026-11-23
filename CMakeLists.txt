cmake_minimum_required(VERSION 4.4)
set(this GitClone)
project(${this})

set(CMAKE_CXX_STANDARD 23)

enable_testing()
add_subdirectory(lib/googletest)
find_package(OpenSSL REQUIRED)

add_executable(untitled main.cpp
        src/git/blop.cpp
        src/git/blop.h
        src/Sha256/sha256.cpp
        src/Sha256/sha256.h
)

target_link_libraries(untitled PRIVATE
        OpenSSL::Crypto
)

add_subdirectory(tests)
