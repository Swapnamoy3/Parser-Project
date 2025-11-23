cmake_minimum_required(VERSION 3.10)
project(ParserProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17")

include_directories(include)

file(GLOB_RECURSE SOURCE_FILES "src/*.cpp")

add_executable(parser_app ${SOURCE_FILES})
