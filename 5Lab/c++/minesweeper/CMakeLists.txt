# ============================================================================
#  CMakeLists.txt — сборка игры «Сапёр» (альтернатива Makefile)
#  Требования: CMake 3.10+, C++17, SFML 2.x
#
#  Сборка:
#      mkdir build && cd build
#      cmake .. && make
# ============================================================================
cmake_minimum_required(VERSION 3.10)
project(minesweeper CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2 COMPONENTS graphics window system REQUIRED)

# общая логика игры (модель + текстуры)
set(CORE_SOURCES
    src/Cells.cpp
    src/GameField.cpp
    src/Game.cpp
    src/TextureManager.cpp)

# графическая версия игры
add_executable(minesweeper ${CORE_SOURCES} src/Renderer.cpp src/main.cpp)
target_link_libraries(minesweeper sfml-graphics sfml-window sfml-system)

# консольные тесты логики
add_executable(test_logic tests/test_logic.cpp ${CORE_SOURCES})
target_link_libraries(test_logic sfml-graphics sfml-window sfml-system)

# MSVC по умолчанию читает исходники не в UTF-8 — без флага /utf-8
# русские строки в коде превратятся в «квадраты»
if(MSVC)
    target_compile_options(minesweeper PRIVATE /utf-8)
    target_compile_options(test_logic PRIVATE /utf-8)
endif()

# текстуры и шрифт должны лежать рядом с исполняемым файлом
add_custom_command(TARGET minesweeper POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:minesweeper>/assets)
