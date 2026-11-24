cmake_minimum_required(VERSION 4.4)
set(this GitClone)
project(${this})

set(CMAKE_CXX_STANDARD 23)

enable_testing()

add_subdirectory(tests)
add_subdirectory(src/git)
add_subdirectory(src/helper_lib)

add_executable(${this} main.cpp)

target_link_libraries(${this} PRIVATE
        helpers
        git
)

