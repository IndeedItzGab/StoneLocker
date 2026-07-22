cmake_minimum_required(VERSION 3.15)

project(MyPlugin CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")

include(FetchContent)

FetchContent_Declare(
    endstone
    GIT_REPOSITORY https://github.com/EndstoneMC/endstone.git
    GIT_TAG main
)

FetchContent_MakeAvailable(endstone)

endstone_add_plugin(${PROJECT_NAME}
    src/plugin.cpp
)
target_include_directories(MyPlugin PRIVATE include)