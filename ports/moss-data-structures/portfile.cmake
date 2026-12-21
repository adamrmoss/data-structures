set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO adamrmoss/data-structures
    REF "v${VERSION}"
    SHA512 9523d02b3cd0bd704cac06e6f1768e188ceb950031f247b0405c67e974afe181979684383e412ac2fbffcf7ca166fb6277c9b280f1fdb84ca58c703387d04d56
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
