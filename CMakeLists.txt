cmake_minimum_required(VERSION 3.25)
project(DesignPatterns LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Collect every .cpp example in the tree and create an executable per file.
# The target name is derived from the relative path (slashes → underscores).
file(GLOB_RECURSE ALL_EXAMPLES CONFIGURE_DEPENDS "*/examples/*.cpp")

foreach(src ${ALL_EXAMPLES})
    file(RELATIVE_PATH rel "${CMAKE_SOURCE_DIR}" "${src}")
    string(REPLACE "/" "_" target_name "${rel}")
    string(REPLACE "\\" "_" target_name "${target_name}")
    string(REPLACE ".cpp" "" target_name "${target_name}")
    add_executable(${target_name} ${src})
endforeach()
