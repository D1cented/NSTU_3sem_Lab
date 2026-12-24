cmake_minimum_required(VERSION 3.16)
project(Lab4_Multithreading)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab4
    src/main.cpp
    src/sync/SyncPrimitives.cpp
    src/tasks/race/RaceTask.cpp
    src/tasks/shop/ShopTask.cpp
    src/tasks/readers_writers/ReadersWriters.cpp
)

# Папка src - корень для #include вида "common/Input.h", "tasks/race/RaceTask.h"
target_include_directories(lab4 PRIVATE src)

find_package(Threads REQUIRED)
target_link_libraries(lab4 PRIVATE Threads::Threads)
