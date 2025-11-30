cmake_minimum_required(VERSION 3.20)
project(PacmanPursuit)

SET(CMAKE_CXX_STANDARD 14)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_EXTENSIONS OFF)

set(STACK_PROTECTOR_SUPPORTED 0 CACHE BOOL "")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fstack-protector")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fstack-protector")

# Find SFML 2.6.1
# You can set SFML_DIR manually if CMake can't find it:
# cmake -DSFML_DIR="C:/SFML/lib/cmake/SFML" ..
set(SFML_DIR "" CACHE PATH "Path to SFML cmake config")
find_package(SFML 2.6.1 COMPONENTS system window graphics audio REQUIRED)

file(GLOB CODE_FILES *.h *.hpp *.cpp)
SET(APP_NAME main)
SET(APP_FILES ${CODE_FILES} )

add_executable(${APP_NAME} ${APP_FILES})
target_link_libraries(${APP_NAME} SFML::System SFML::Window SFML::Graphics SFML::Audio)

# Copy assets
file(COPY ${PROJECT_SOURCE_DIR}/assets DESTINATION ${PROJECT_BINARY_DIR})
file(COPY ${PROJECT_SOURCE_DIR}/music DESTINATION ${PROJECT_BINARY_DIR})
