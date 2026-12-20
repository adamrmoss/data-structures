set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO adamrmoss/data-structures
    REF "v${VERSION}"
    SHA512 1c7f1217dde0b9502c1a140a8f2d13c273771ffd7e93555e6f032827a4b432e9039389fe2ccf26f11ac638d3bfcb543ff2540046a6145a70791696cb2b27e330
    HEAD_REF main
)

vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DBUILD_TESTING=OFF
)

vcpkg_cmake_install()

vcpkg_cmake_config_fixup(PACKAGE_NAME moss-data-structures CONFIG_PATH share/moss-data-structures)

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug")
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/lib")

vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
