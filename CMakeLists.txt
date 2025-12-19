cmake_minimum_required(VERSION 3.10)
project(lab4)

set(CMAKE_C_STANDARD 11)
include_directories(include)

add_library(method1 SHARED src/method1.c)
add_library(method2 SHARED src/method2.c)
target_link_libraries(method1 m)  
target_link_libraries(method2 m) 

add_executable(program1 programs/program1.c)
target_link_libraries(program1 method1)

add_executable(program2 programs/program2.c)
find_library(DL_LIBRARY dl)
if(DL_LIBRARY)
    target_link_libraries(program2 ${DL_LIBRARY})
endif()

