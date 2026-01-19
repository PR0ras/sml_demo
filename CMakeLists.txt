cmake_minimum_required(VERSION 3.20)

set(project_name sml_demo)
project(${project_name} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS "src/*.cc")

add_executable(${project_name} ${SRC_FILES})

target_include_directories(${project_name} PRIVATE include)

add_subdirectory(third_party)


target_link_libraries(${project_name} PRIVATE
   sml fmt GSL nlohmann_json::nlohmann_json magic_enum::magic_enum spdlog
)
