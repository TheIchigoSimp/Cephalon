cmake_minimum_required(VERSION 3.16)

project(Cephalon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(CURL REQUIRED)

add_executable(cephalon src/main.cpp)

target_link_libraries(cephalon PRIVATE CURL::libcurl)