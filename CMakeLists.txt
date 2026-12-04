cmake_minimum_required(VERSION 3.20)

project(CppLabs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_CLANG_TIDY "Run clang-tidy during the build" ON)
option(ENABLE_DEBUG "Add debug symbols (-g)" OFF)

if(ENABLE_CLANG_TIDY)
    set(CMAKE_CXX_CLANG_TIDY "clang-tidy")
endif()

set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_1/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_3/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_3/lab3.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_4/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_4/lab4.cpp
)

set(HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_3/lab3.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lab_4/lab4.h
)

add_executable(lab1 lab_1/main.cpp)
add_executable(lab3 lab_3/main.cpp lab_3/lab3.cpp lab_3/lab3.h)
add_executable(lab4 lab_4/main.cpp lab_4/lab4.cpp lab_4/lab4.h)

foreach(TARGET_NAME lab1 lab3 lab4)
    target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Werror -Wpedantic)
    if(ENABLE_DEBUG)
        target_compile_options(${TARGET_NAME} PRIVATE -g)
    endif()
endforeach()

add_custom_target(
    clang-format
    COMMAND clang-format
            --dry-run
            -Werror
            ${SOURCES}
            ${HEADERS}
)

add_custom_target(
    clang-tidy
    COMMAND clang-tidy
            ${SOURCES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
