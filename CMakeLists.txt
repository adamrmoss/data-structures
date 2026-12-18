cmake_minimum_required(VERSION 3.20)

project(data-structures LANGUAGES CXX)

add_library(moss INTERFACE)
target_include_directories(
    moss
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(moss INTERFACE cxx_std_20)

install(
    DIRECTORY src/moss/
    DESTINATION include/moss
    FILES_MATCHING
    PATTERN "*.hpp"
)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    add_executable(
        moss-tests
        test/character-tests.cpp
        test/string-tests.cpp
        test/number-tests.cpp
        test/linked-list-tests.cpp
        test/array-list-tests.cpp
    )
    target_link_libraries(moss-tests PRIVATE moss GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(moss-tests)
endif()
