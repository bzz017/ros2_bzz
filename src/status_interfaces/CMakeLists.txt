cmake_minimum_required(VERSION 3.8)
project(status_interfaces)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(builtin_interfaces REQUIRED)  # 引入builtin_interfaces包，用于获取内置的ROS接口
find_package(rosidl_default_generators REQUIRED)  # 引入rosidl_default_generators包，用于生成默认的ROS接口,如C++、Python等

# cmake函数，用于生成ROS接口代码 
rosidl_generate_interfaces(
  ${PROJECT_NAME}  # 生成的接口文件的名称
  msg/SystemStatus.msg  # 消息文件的路径
  DEPENDENCIES builtin_interfaces  # 依赖的其他接口包
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
