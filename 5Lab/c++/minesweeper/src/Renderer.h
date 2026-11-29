// ============================================================================
//  Renderer.h — отрисовка игры (SFML): поле, HUD, меню, экран результата
//
//  Рендерер ничего не знает о внутренней логике ячеек: он просит каждую
//  ячейку нарисовать себя через виртуальный метод Cells::draw (полиморфизм).
// ============================================================================
#pragma once

#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "Difficulty.h"
#include "Game.h"
#include "TextureManager.h"

// Преобразование UTF-8 (исходники программы) в sf::String.
// Без этого SFML трактует std::string как ANSI и кириллица превращается
// в квадраты «▯▯▯»: русский текст нужно передавать ТОЛЬКО через utf8().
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
