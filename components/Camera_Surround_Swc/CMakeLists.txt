# 指定组件名称
project(Camera_Surround_Swc)
set(CMAKE_BUILD_TYPE Release)
scfi_package()

add_executable(${PROJECT_NAME} ${scfi_SOURCES})

find_library(ASCENDCL_LIB
    NAMES ascendcl
    PATHS /usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/usr/local/Ascend/runtime/lib64
    NO_DEFAULT_PATH
)



target_include_directories(${PROJECT_NAME} PRIVATE
    ${scfi_INCLUDE_DIRS}
    /usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/usr/include/media/camera
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ascend_hal adb visual mdc_mbuf camera
    ${ASCENDCL_LIB}
    "-Wl,--no-as-needed"
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    ${scfi_LIBRARIES}
    "-Wl,--as-needed"
)

scfi_install()

