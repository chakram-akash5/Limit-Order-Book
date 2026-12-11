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

include(CTest)

if (BUILD_TESTING)
    # Test sources are intentionally authored by project contributors.
    # Once tests/*.cpp exists, CMake enables the pinned GoogleTest dependency.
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
                GTest::gtest_main
        )

        target_include_directories(lob_tests
            PRIVATE
                ${CMAKE_CURRENT_SOURCE_DIR}/include
        )

        if (MSVC)
            target_compile_options(lob_tests PRIVATE /W4)
        else()
            target_compile_options(lob_tests PRIVATE
                -Wall
                -Wextra
                -Wpedantic
            )
        endif()

        include(GoogleTest)
        gtest_discover_tests(lob_tests)
    else()
        message(WARNING
            "No unit test sources found in tests/*.cpp. "
            "Add contributor-authored tests to enable GoogleTest."
        )
    endif()
endif()
