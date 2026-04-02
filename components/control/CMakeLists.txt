# 指定组件名称
project(control)

# 由SCFI提供的CMake宏，为特定于SCFI生成系统所必需的信息
scfi_package()

# 生成 .pb.cc 文件列表
file(GLOB_RECURSE PROTO_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/protos/include/**/*.pb.cc)
add_library(protos STATIC ${PROTO_SRCS})
target_include_directories(protos PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/protos/include)

# 指定组件生成类型
# ${scfi_SOURCES}为SCFI解析component.xml文件后自动添加源文件集合的变量
# add_XX(${PROJECT_NAME} ${scfi_SOURCES} <cpp1>, <cpp2>, ..., <cppN>)

add_executable(${PROJECT_NAME} ${scfi_SOURCES})
include_directories(${PROJECT_NAME} PRIVATE /usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/usr/include)
include_directories(${PROJECT_NAME} PRIVATE /usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/usr/include/eigen3)
include_directories(
    include
    include/common
    include/generated
    protos/include
    ../../generated/includes
)

# 指定目标引用哪些头文件路径
target_link_libraries(${PROJECT_NAME} PRIVATE  protos qpOASES osqp glog gflags protobuf visual)
# ${scfi_INCLUDE_DIRS}为SCFI解析component.xml文件后自动添加头文件路径的变量
# target_include_directories(${PROJECT_NAME} PRIVATE ${scfi_INCLUDE_DIRS} <dir1>, <dir2>, ..., <dirN>)
target_include_directories(${PROJECT_NAME} PRIVATE ${scfi_INCLUDE_DIRS})

# 指定目标链接到哪些库
# ${scfi_LIBRARIES}为SCFI解析component.xml文件后自动链接库的变量
# target_link_libraries(${PROJECT_NAME} PUBLIC ${scfi_LIBRARIES} <lib1>, <lib2>, ... <libN>)
target_link_libraries(${PROJECT_NAME} PRIVATE ascend_hal "-Wl,--no-as-needed")
#  移除没必要要的符号引用
target_link_libraries(${PROJECT_NAME} PUBLIC ${scfi_LIBRARIES} "-Wl,--as-needed")
# 该命令用于初始化SCFI组件包安装/导出信息
scfi_install()