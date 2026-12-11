cmake_minimum_required(VERSION 3.16)
project(BookstoreOOP VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(ENABLE_SANITIZERS)
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(bookstore_app src/main.cpp)
target_include_directories(bookstore_app PRIVATE include)

enable_testing()
add_executable(smoke_tests tests/test_smoke.cpp)
target_include_directories(smoke_tests PRIVATE include)
target_link_libraries(smoke_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(smoke_tests)