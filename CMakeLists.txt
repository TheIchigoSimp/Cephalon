cmake_minimum_required(VERSION 3.16)

project(Cephalon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(CURL REQUIRED)

add_executable(cephalon 
    src/main.cpp
    src/http_client.cpp
    src/filewriter.cpp
)

target_include_directories(cephalon
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(cephalon PRIVATE CURL::libcurl)