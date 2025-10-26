cmake_minimum_required(VERSION 3.12)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(SOURCE_FILES src/snake_game.cpp main.cpp)
    add_executable(SnakeGame ${SOURCE_FILES})
    target_include_directories(SnakeGame PRIVATE include)
    
    # Windows 特定设置
    if(MSVC)
        target_compile_options(SnakeGame PRIVATE "/W4")
    endif()
else()
    message(WARNING "This game is primarily designed for Windows")
endif()