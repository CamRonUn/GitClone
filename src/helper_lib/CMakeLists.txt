set(name helpers)

add_library(${name}
        Sha256/sha256.cpp
        Sha256/sha256.h
)

find_package(OpenSSL REQUIRED)

target_include_directories(${name}
        INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(${name}
        PUBLIC
        OpenSSL::Crypto
)


