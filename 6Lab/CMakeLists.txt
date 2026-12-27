cmake_minimum_required(VERSION 3.16)
project(postal_service_lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

add_executable(postal_app main.cpp)
if (MSVC)
    target_compile_options(postal_app PRIVATE /utf-8)
endif()
target_include_directories(postal_app PRIVATE ${PostgreSQL_INCLUDE_DIRS})
target_link_libraries(postal_app PRIVATE ${PostgreSQL_LIBRARIES})
