set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO adamrmoss/data-structures
    REF "v${VERSION}"
    SHA512 d351e9e03f3bc0f0f1907a60d308f72e9b37f11b05e4ad4e91e0965892ceaa2cbc9f20785535a6bc0c8a7018150d94804772007dba34e3497708337952ae93ed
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
