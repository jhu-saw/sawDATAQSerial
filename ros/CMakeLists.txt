# SPDX-License-Identifier: MIT OR LicenseRef-CISST
# Copyright (c) 2015-2016 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)
project (dataq_serial_ros)

set (ROS1_depends cisst_ros_bridge geometry_msgs roscpp std_msgs roslib)
find_package (catkin REQUIRED COMPONENTS ${ROS1_depends})
catkin_package (CATKIN_DEPENDS ${ROS1_depends})

find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommonQt cisstMultiTask)
find_package (sawDATAQSerial 1.0 REQUIRED)

cisst_set_output_path ()

add_executable (dataq_serial_json src/dataq_serial_json.cpp)
target_include_directories (dataq_serial_json PRIVATE
  ${catkin_INCLUDE_DIRS}
  ${sawDATAQSerial_INCLUDE_DIR})
target_link_directories (dataq_serial_json PRIVATE ${sawDATAQSerial_LIBRARY_DIR})
target_link_libraries (dataq_serial_json PRIVATE
  ${sawDATAQSerial_LIBRARIES}
  ${catkin_LIBRARIES}
  ${cisst_LIBRARIES})

install (TARGETS dataq_serial_json
  RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
