cmake_minimum_required(VERSION 3.20)

project(LimitOrderBook
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(limit_order_book
    src/main.cpp
    src/order_book.cpp
)

target_include_directories(limit_order_book
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if (MSVC)
    target_compile_options(limit_order_book PRIVATE /W4)
else()
    target_compile_options(limit_order_book PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
