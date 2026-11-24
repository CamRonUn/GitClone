set(name git)

add_library(${name}
    blop.h
    blop.cpp
)


target_include_directories(${name}
    INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)