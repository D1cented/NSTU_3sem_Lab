/*
  Renderer.h — отрисовка игры (SFML): поле, HUD, меню, экран результата
  ячейка рисует себя через Cells::draw
*/
#pragma once

#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "Difficulty.h"
#include "Game.h"
#include "TextureManager.h"

// Преобразование UTF-8 в sf::String.
// Иначе SFML херово
inline sf::String utf8(const std::string& str) {
    return sf::String::fromUtf8(str.begin(), str.end());
}

class Renderer {
public:
    static constexpr float HUD_HEIGHT = 48.f;   // высота панели сверху

    Renderer(sf::RenderWindow& window, const TextureManager& textures)
        : window_(window), textures_(textures) {}

    // размер клетки на экране (подбирается под размер окна)
    void setCellSize(float size) { cellSize_ = size; }
    float cellSize() const { return cellSize_; }

    // --- Игровой экран ---
    void drawBoard(const Game& game);           // HUD + поле
    void drawEndOverlay(const Game& game);      // статистика после конца игры

    // --- Меню ---
    void drawMenu(const std::vector<Difficulty>& items, int selected);
    void drawCustomMenu(const std::string values[3], int activeField);

    // перевод экранных координат мыши в клетку поля (-1,-1 — мимо)
    sf::Vector2i pixelToCell(int x, int y) const;

    // универсальный вывод текста (используется в main.cpp)
    void drawText(const std::string& str, unsigned size, sf::Vector2f pos,
                  sf::Color color = sf::Color::White,
                  bool centered = false) const;

private:
    sf::RenderWindow& window_;
    const TextureManager& textures_;
    float cellSize_ = 32.f;
};
