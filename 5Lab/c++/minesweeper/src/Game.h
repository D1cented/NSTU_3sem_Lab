
/*  Game.h — модель игры «Сапёр»: состояние, правила, статистика

  Правила (вариант 5):
   * открытие клетки с миной — проигрыш;
   * победа: открыты все клетки без мин ИЛИ флаги стоят на всех минах;
   * после окончания игры видно, сколько мин найдено и сколько всего.
*/

#pragma once

#include "GameField.h"

class Game {
public:
    enum class Status { Playing, Won, Lost };

    // mineCount = -1 → количество мин случайное (задаётся при генерации)
    Game(int width, int height, int mineCount,
         unsigned seed = std::random_device{}())
        : field_(width, height, mineCount, seed) {}

    // Открыть ячейку левой кнопкой: true, если ход состоялся
    bool openCell(int row, int col);
    // Поставить/снять флаг правой кнопкой
    void toggleFlag(int row, int col);

    Status status() const { return status_; }
    bool isOver() const { return status_ != Status::Playing; }

    const GameField& field() const { return field_; }

    // --- Статистика для игрока (выводится после окончания игры) ---
    int totalMines() const { return field_.mineCount(); }
    int foundMines() const { return field_.countFoundMines(); }
    int flagsPlaced() const { return field_.countFlags(); }
    int openedSafe() const { return field_.countOpenedSafe(); }

    // где игрок наступил на мину (для отрисовки взрыва)
    int boomRow() const { return boomRow_; }
    int boomCol() const { return boomCol_; }

private:
    void checkWin();

    GameField field_;
    Status status_ = Status::Playing;
    int boomRow_ = -1, boomCol_ = -1;
};
