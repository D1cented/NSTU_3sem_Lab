
//  GameField.cpp — реализация игрового поля

#include "GameField.h"

#include <algorithm>
#include <cassert>
#include <stack>

GameField::GameField(int width, int height, int mineCount, unsigned seed)
    : width_(width),
      height_(height),
      mineCount_(mineCount),
      generated_(false),
      rng_(seed) {
    assert(width > 0 && height > 0);
    // до генерации поле заполнено закрытыми пустыми ячейками-заглушками
    cells_.resize(height_);
    for (auto& row : cells_) {
        row.resize(width_);
        for (auto& cell : row)
            cell = CellFactory::makeClosed(false, 0);
    }
}


//  Подсчёт мин в 8 соседних ячейках 

int GameField::countAdjacentMines(
    int row, int col, const std::vector<std::vector<bool>>& mines) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int r = row + dr, c = col + dc;
            if (r >= 0 && r < height_ && c >= 0 && c < width_ && mines[r][c])
                ++count;
        }
    return count;
}


/*  Генерация поля: случайная раскладка мин.
    Клетка первого хода и её соседи (3x3) гарантированно без мин —
  игрок не может проиграть при первом же ходе.
*/

void GameField::generate(int safeRow, int safeCol) {
    // 1) сколько мин: заданное количество или случайное (10%...30% клеток)
    int total = width_ * height_;
    if (mineCount_ <= 0) {
        std::uniform_int_distribution<int> d(std::max(1, total / 10),
                                             std::max(2, total * 3 / 10));
        mineCount_ = d(rng_);
    }
    // мин не может быть больше, чем клеток за пределами безопасной зоны
    int safeZone = 0;
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc)
            if (inBounds(safeRow + dr, safeCol + dc)) ++safeZone;
    mineCount_ = std::min(mineCount_, total - safeZone);

    // 2) список всех клеток вне безопасной зоны 3x3 вокруг первого хода
    std::vector<std::pair<int, int>> candidates;
    for (int r = 0; r < height_; ++r)
        for (int c = 0; c < width_; ++c) {
            bool safe = std::abs(r - safeRow) <= 1 && std::abs(c - safeCol) <= 1;
            if (!safe) candidates.emplace_back(r, c);
        }

    // 3) перемешиваем и берём первые mineCount_ клеток под мины
    std::shuffle(candidates.begin(), candidates.end(), rng_);
    std::vector<std::vector<bool>> mines(height_,
                                         std::vector<bool>(width_, false));
    for (int i = 0; i < mineCount_; ++i)
        mines[candidates[i].first][candidates[i].second] = true;

    // 4) строим ячейки через фабрику, сохраняя уже поставленные флаги
    for (int r = 0; r < height_; ++r)
        for (int c = 0; c < width_; ++c) {
            bool mine = mines[r][c];
            int adjacent = countAdjacentMines(r, c, mines);
            if (cells_[r][c]->state() == CellState::Flagged)
                cells_[r][c] = std::make_unique<FlaggedCell>(mine, adjacent);
            else
                cells_[r][c] = CellFactory::makeClosed(mine, adjacent);
        }
    generated_ = true;
}


/*  Открытие ячейки. Пустая ячейка (рядом нет мин) автоматически открывает
  всю соседнюю «не заминированную» область до клеток с цифрами.
*/

OpenResult GameField::openCell(int row, int col) {
    if (!inBounds(row, col)) return OpenResult::Ignored;
    if (cells_[row][col]->state() != CellState::Closed)
        return OpenResult::Ignored;   // уже открыта или под флагом
    if (!generated_) generate(row, col);   // защита первого хода

    Cells& cell = *cells_[row][col];

    if (cell.isMine()) {
        cells_[row][col] = cell.reveal();  // OpenedMineCell
        return OpenResult::Boom;
    }

    // итеративный flood fill 
    std::stack<std::pair<int, int>> stack;
    stack.emplace(row, col);
    while (!stack.empty()) {
        auto [r, c] = stack.top();
        stack.pop();
        Cells& cur = *cells_[r][c];
        if (cur.state() != CellState::Closed) continue;

        auto revealed = cur.reveal();                 // полиморфный вызов
        bool isEmpty = !revealed->isMine() && revealed->adjacentMines() == 0;
        cells_[r][c] = std::move(revealed);

        // пустая ячейка «раскрывает» соседей до клеток с цифрами
        if (isEmpty)
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = r + dr, nc = c + dc;
                    if ((dr != 0 || dc != 0) && inBounds(nr, nc) &&
                        cells_[nr][nc]->state() == CellState::Closed &&
                        !cells_[nr][nc]->isMine())
                        stack.emplace(nr, nc);
                }
    }
    return OpenResult::Opened;
}


//  Флаг правой кнопкой мыши

void GameField::toggleFlag(int row, int col) {
    if (!inBounds(row, col)) return;
    cells_[row][col] = cells_[row][col]->toggleFlag();   // вызов
}


//  Показать всё поле после окончания игры

void GameField::revealAll(int boomRow, int boomCol) {
    for (int r = 0; r < height_; ++r)
        for (int c = 0; c < width_; ++c) {
            Cells& cell = *cells_[r][c];
            switch (cell.state()) {
                case CellState::Flagged:
                    if (!cell.isMine())
                        cells_[r][c] = std::make_unique<WrongFlagCell>();
                    break;  // флаг на мине остаётся — мину уже «нашли»
                case CellState::Closed:
                    if (cell.isMine())
                        cells_[r][c] = std::make_unique<OpenedMineCell>(
                            r == boomRow && c == boomCol);
                    break;
                case CellState::Opened:
                    break;  // открытые ячейки не меняются
            }
        }
}


//  Статистика

int GameField::countFlags() const {
    int count = 0;
    for (const auto& row : cells_)
        for (const auto& cell : row)
            if (cell->state() == CellState::Flagged) ++count;
    return count;
}

int GameField::countFoundMines() const {
    int count = 0;
    for (const auto& row : cells_)
        for (const auto& cell : row)
            if (cell->state() == CellState::Flagged && cell->isMine()) ++count;
    return count;
}

int GameField::countOpenedSafe() const {
    int count = 0;
    for (const auto& row : cells_)
        for (const auto& cell : row)
            if (cell->state() == CellState::Opened && !cell->isMine()) ++count;
    return count;
}

bool GameField::allSafeOpened() const {
    return generated_ &&
           countOpenedSafe() == width_ * height_ - mineCount_;
}

bool GameField::allMinesFlagged() const {
    return generated_ && countFoundMines() == mineCount_ &&
           countFlags() == mineCount_;
}
