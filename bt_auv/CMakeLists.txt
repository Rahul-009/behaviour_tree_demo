cmake_minimum_required(VERSION 3.8)
project(bt_auv)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(behaviortree_cpp REQUIRED)


## executables
add_executable(bt_auv
  src/main.cpp
  src/timed_action.cpp
  src/emergency_stop.cpp
)

add_executable(bt_gate_mission
  src/gate_mission_main.cpp
  src/dive_to_depth.cpp
  src/locate_gate.cpp
  src/align_gate.cpp
  src/pass_gate.cpp
  src/stop_thrusters.cpp
)

target_include_directories(bt_auv PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(bt_gate_mission PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

ament_target_dependencies(
  bt_auv
  rclcpp
  behaviortree_cpp
)

ament_target_dependencies(
  bt_gate_mission
  rclcpp
  behaviortree_cpp
)

# installs
install(
  TARGETS bt_auv bt_gate_mission
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY include/
  DESTINATION include
)

install(
  DIRECTORY trees/
  DESTINATION share/${PROJECT_NAME}/trees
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
