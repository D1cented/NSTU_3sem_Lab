// ============================================================================
//  GameField.h — игровое поле: генерация мин, открытие ячеек, флаги
//
//  Сетка хранит объекты базового класса Cells (полиморфные ячейки).
//  Поле генерируется ПОСЛЕ первого открытия ячейки (защита первого хода):
//  пока игрок не открыл первую клетку, мин на поле нет.
// ============================================================================
#pragma once

#include <memory>
#include <random>
#include <vector>

#include "Cells.h"

// Результат открытия ячейки
enum class OpenResult { Ignored, Opened, Boom };

class GameField {
public:
    // mineCount = -1 → количество мин выбирается случайно при генерации
    GameField(int width, int height, int mineCount,
              unsigned seed = std::random_device{}());

    // Открыть ячейку. Первый вызов генерирует поле (клетка и её соседи
    // гарантированно без мин). Возвращает Boom, если открыта мина.
    OpenResult openCell(int row, int col);

    // Поставить/снять флаг (правая кнопка мыши)
    void toggleFlag(int row, int col);

    // Показать всё поле после окончания игры: мины, взрыв, ошибочные флаги
    void revealAll(int boomRow, int boomCol);

    bool isGenerated() const { return generated_; }
    int width() const { return width_; }
    int height() const { return height_; }
    int mineCount() const { return mineCount_; }

    // Доступ к ячейке (полиморфный объект)
    const Cells& cellAt(int row, int col) const { return *cells_[row][col]; }

    // --- Статистика ---
    int countFlags() const;        // всего флагов на поле
    int countFoundMines() const;   // флаги, стоящие точно на минах
    int countOpenedSafe() const;   // сколько ячеек без мин открыто

    // --- Условия победы ---
    bool allSafeOpened() const;    // открыты все ячейки без мин
    bool allMinesFlagged() const;   // флаги стоят точно на всех минах

private:
    void generate(int safeRow, int safeCol);   // раскладка мин (первый ход)
    int countAdjacentMines(int row, int col,
                           const std::vector<std::vector<bool>>& mines) const;
    bool inBounds(int row, int col) const {
        return row >= 0 && row < height_ && col >= 0 && col < width_;
    }

    int width_;
    int height_;
    int mineCount_;       // сколько мин будет сгенерировано (-1 → случайно)
    bool generated_;
    std::mt19937 rng_;
    std::vector<std::vector<std::unique_ptr<Cells>>> cells_;
};
