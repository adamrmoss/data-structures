cmake_minimum_required(VERSION 3.20)

project(
    data-structures
    VERSION 1.3.0
    DESCRIPTION "Header-only C++ data structures library"
    LANGUAGES CXX
)

include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

add_library(data-structures INTERFACE)
add_library(moss::data-structures ALIAS data-structures)
target_include_directories(
    data-structures
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(data-structures INTERFACE cxx_std_20)

install(
    DIRECTORY src/moss/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/moss
    FILES_MATCHING
    PATTERN "*.hpp"
)

install(
    TARGETS data-structures
    EXPORT moss-data-structuresTargets
)

install(
    EXPORT moss-data-structuresTargets
    FILE moss-data-structuresTargets.cmake
    NAMESPACE moss::
    DESTINATION ${CMAKE_INSTALL_DATADIR}/moss-data-structures
)

configure_package_config_file(
    cmake/moss-data-structuresConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/moss-data-structuresConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_DATADIR}/moss-data-structures"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/moss-data-structuresConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/moss-data-structuresConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/moss-data-structuresConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_DATADIR}/moss-data-structures"
)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    add_executable(
        data-structures-tests
        test/array-list-tests.cpp
        test/binary-search-tree-tests.cpp
        test/character-tests.cpp
        test/collections-tests.cpp
        test/data-structures-tests.cpp
        test/finite-set-tests.cpp
        test/grid-tests.cpp
        test/hash-set-tests.cpp
        test/hash-table-tests.cpp
        test/heap-tests.cpp
        test/input-tests.cpp
        test/linked-list-tests.cpp
        test/number-tests.cpp
        test/object-tests.cpp
        test/output-tests.cpp
        test/string-builder-tests.cpp
        test/string-tests.cpp
        test/text-tests.cpp
        test/tree-set-tests.cpp
    )
    target_link_libraries(data-structures-tests PRIVATE moss::data-structures GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(data-structures-tests)
endif()
