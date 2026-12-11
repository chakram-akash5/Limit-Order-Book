cmake_minimum_required(VERSION 3.20)

project(LimitOrderBook
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(lob_enable_warnings target)
    if (MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()
endfunction()

# Reusable matching-engine core. Application and tests link against this target.
add_library(lob_core
    src/order_book.cpp
)

target_include_directories(lob_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

lob_enable_warnings(lob_core)

add_executable(limit_order_book
    src/main.cpp
)

target_link_libraries(limit_order_book
    PRIVATE
        lob_core
)

lob_enable_warnings(limit_order_book)

include(CTest)

if (BUILD_TESTING)
    # Test sources are intentionally authored by project contributors.
    file(GLOB_RECURSE LOB_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp"
    )

    if (LOB_TEST_SOURCES)
        include(FetchContent)

        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE
        )

        FetchContent_MakeAvailable(googletest)

        add_executable(lob_tests ${LOB_TEST_SOURCES})

        target_link_libraries(lob_tests
            PRIVATE
                lob_core
                GTest::gtest_main
        )

        lob_enable_warnings(lob_tests)

        include(GoogleTest)
        gtest_discover_tests(lob_tests)
    else()
        message(WARNING
            "No unit test sources found in tests/*.cpp. "
            "Add contributor-authored tests to enable GoogleTest."
        )
    endif()
endif()
