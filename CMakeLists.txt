cmake_minimum_required(VERSION 3.16)
project(BookstoreOOP VERSION 0.8.0 LANGUAGES CXX)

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

add_library(bookstore_core STATIC
    src/Author.cpp
    src/Book.cpp
    src/Customer.cpp
    src/Order.cpp
    src/MediaItem.cpp
    src/PrintedBook.cpp
    src/EBook.cpp
    src/Catalog.cpp
    src/InventoryExporter.cpp
)
target_include_directories(bookstore_core PUBLIC include)

add_executable(bookstore_app src/main.cpp)
target_link_libraries(bookstore_app PRIVATE bookstore_core)

enable_testing()
add_executable(bookstore_tests
    tests/test_smoke.cpp
    tests/test_relations.cpp
    tests/test_inheritance.cpp
    tests/test_interfaces.cpp
    tests/test_operators.cpp
    tests/test_templates.cpp
    tests/test_exceptions.cpp
)
target_link_libraries(bookstore_tests PRIVATE bookstore_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(bookstore_tests)
