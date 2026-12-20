set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO adamrmoss/data-structures
    REF "v${VERSION}"
    SHA512 00e974211aea7b545a08ec3dcb53b658c3058e0b235336c6fc05541f6058d99a4e47aa1b08c2a6d9394a5a67f8ee0c2d9480d5e6d5ca76af53c3544e7e406898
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
