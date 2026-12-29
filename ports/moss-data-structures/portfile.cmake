set(VCPKG_BUILD_TYPE release)

vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO adamrmoss/data-structures
    REF "v${VERSION}"
    SHA512 36348be4fb3237ef1e4c280e5ee3cb2c8cc0e682fc7ae0635b3c796979916dac688d8d1902bc7d907e757895ca4dc5afc0324ded054f5e7dcc60e2ad7956a736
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
