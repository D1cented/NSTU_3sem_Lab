# ============================================================================
#  Makefile — сборка игры «Сапёр» и тестов
#  Требования: g++ (C++17), библиотека SFML 2.x (graphics, window, system)
#
#  Сборка:            make
#  Запуск игры:       ./minesweeper
#  Запуск тестов:     ./test_logic
# ============================================================================
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

SFML_CFLAGS := $(shell pkg-config --cflags sfml-graphics 2>/dev/null)
SFML_LIBS   := $(shell pkg-config --libs sfml-graphics 2>/dev/null)
ifeq ($(SFML_LIBS),)
  SFML_LIBS := -lsfml-graphics -lsfml-window -lsfml-system
endif

CORE_SRC := src/Cells.cpp src/GameField.cpp src/Game.cpp src/TextureManager.cpp
GUI_SRC  := $(CORE_SRC) src/Renderer.cpp src/main.cpp

all: minesweeper test_logic

# графическая версия игры
minesweeper: $(GUI_SRC) src/*.h
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) $(GUI_SRC) -o $@ $(SFML_LIBS)

# консольные тесты логики (окно не открывается)
test_logic: tests/test_logic.cpp $(CORE_SRC) src/*.h
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) tests/test_logic.cpp $(CORE_SRC) -o $@ $(SFML_LIBS)

clean:
	rm -f minesweeper test_logic

.PHONY: all clean
