cmake_minimum_required(VERSION 3.10)

set(PROJ_NAME console_display)
project(${PROJ_NAME})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SRC_FILES 
		${CMAKE_CURRENT_LIST_DIR}/src/*.cpp
		)

# 添加源文件
add_executable(${PROJ_NAME}
    ${SRC_FILES}
)