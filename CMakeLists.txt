cmake_minimum_required(VERSION 3.30)
set(CMAKE_C_STANDARD 23)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)

project(calc)
aux_source_directory(src SRC_DIR)
add_executable(${PROJECT_NAME} ${SRC_DIR})