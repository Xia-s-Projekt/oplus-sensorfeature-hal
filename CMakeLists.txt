cmake_minimum_required(VERSION 3.16)
project(OplusSensorFeatureReconstruction CXX)

#
# Host side compile check for the reconstructed OnePlus sensor feature HAL.
#
# The real build happens inside an AOSP tree with Soong; see Android.bp. There is
# no AOSP on a plain host, so this file builds the same sources against the
# small platform shim in build/shim/. The point is to type check the
# reconstruction: every signature in the tree has to agree with every other one.
#
#   cmake -S . -B build/host && cmake --build build/host
#

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wno-unused-parameter -Wno-unused-variable)

file(GLOB SENSORFEATURE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
list(SORT SENSORFEATURE_SOURCES)

add_library(sensorfeature STATIC ${SENSORFEATURE_SOURCES})
target_include_directories(sensorfeature PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/build/shim
)
target_compile_definitions(sensorfeature PUBLIC SENSORFEATURE_HOST_BUILD=1)

add_library(sensorfeature_shim STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/build/shim/shim.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/build/shim/hwm_shim.cpp
)
target_include_directories(sensorfeature_shim PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/build/shim)

add_executable(vendor.oplus.hardware.oplusSensor-V1-service
    ${CMAKE_CURRENT_SOURCE_DIR}/src/service.cpp
)
target_link_libraries(vendor.oplus.hardware.oplusSensor-V1-service PRIVATE sensorfeature sensorfeature_shim)
target_include_directories(vendor.oplus.hardware.oplusSensor-V1-service PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/build/shim
)
