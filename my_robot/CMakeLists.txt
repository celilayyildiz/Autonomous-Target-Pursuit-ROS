cmake_minimum_required(VERSION 3.0.2)
project(my_robot)

## Compile as C++11
add_compile_options(-std=c++11)

## Gerekli paketleri bul (Hocanın istediği 1.4 adımı için Gazebo şart)
find_package(catkin REQUIRED)
find_package(gazebo REQUIRED)

catkin_package()

## Gazebo dizinlerini sisteme tanıt (Header hatalarını çözer)
include_directories(${GAZEBO_INCLUDE_DIRS})
link_directories(${GAZEBO_LIBRARY_DIRS})

## System dependencies are found with CMake's conventions
# find_package(Boost REQUIRED COMPONENTS system)

################################################
## Declare ROS messages, services and actions ##
################################################

## Generate messages in the 'msg' folder
# add_message_files(
#   FILES
#   Message1.msg
# )

## Generate services in the 'srv' folder
# add_service_files(
#   FILES
#   Service1.srv
# )

## Generate added messages and services with any dependencies listed here
# generate_messages(
#   DEPENDENCIES
#   std_msgs
# )

###################################
## catkin specific configuration ##
###################################
catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES my_robot
#  CATKIN_DEPENDS other_catkin_pkg
)

###########
## Build ##
###########

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

## Plugin kütüphanesini oluştur (Step 1.4)
add_library(welcome_message SHARED src/welcome_message.cpp)

## Kütüphaneyi Gazebo ile bağla
target_link_libraries(welcome_message ${GAZEBO_LIBRARIES})

#############
## Install ##
#############

# install(TARGETS welcome_message
#   ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
#   LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
#   RUNTIME DESTINATION ${CATKIN_GLOBAL_BIN_DESTINATION}
# )

#############
## Testing ##
#############

# catkin_add_gtest(${PROJECT_NAME}-test test/test_my_robot.cpp)
