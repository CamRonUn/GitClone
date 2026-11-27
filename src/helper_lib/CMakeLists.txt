set(name helpers)

add_library(${name}
        Sha256/sha256.cpp
        Sha256/sha256.h
        Compression/LZ77.cpp
        Compression/LZ77.h
        Compression/HuffMan/HuffmanEncoding.cpp
        Compression/HuffMan/HuffmanEncoding.h
        Compression/HuffMan/HuffManNode.cpp
        Compression/HuffMan/HuffManNode.h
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


