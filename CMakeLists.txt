cmake_minimum_required(VERSION 3.15)
project(MinCircleCPA)

set("SDL3_DIR" "path to SDL/build")

find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3-shared)
set(CMAKE_CXX_STANDARD 17)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lib/*.cpp")

add_executable("MinCircleCPA" "bin/main.cpp" "${MY_SOURCES}")

target_link_libraries(MinCircleCPA PRIVATE SDL3::SDL3)
target_include_directories(MinCircleCPA PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/lib/")

target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}")

# On Windows, copy SDL3.dll to the build directory
if(WIN32)
    add_custom_command(
        TARGET MinCircleCPA POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy $<TARGET_FILE:SDL3::SDL3-shared> $<TARGET_FILE_DIR:MinCircleCPA>
        VERBATIM
    )
endif()