cmake_minimum_required(VERSION 3.18)

project(blocky C CXX)

option(BLOCKY_STATIC OFF)

set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(thirdparty)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -pedantic-errors -Wextra")
add_subdirectory(conv)
add_subdirectory(gen)
