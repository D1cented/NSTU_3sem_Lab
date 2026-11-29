
//  реализация правил игры «Сапёр»

#include "Game.h"

bool Game::openCell(int row, int col) {
    if (isOver()) return false;

    OpenResult result = field_.openCell(row, col);
    if (result == OpenResult::Ignored) return false;

    if (result == OpenResult::Boom) {
        // игрок открыл мину — проигрыш; показываем всё поле
        status_ = Status::Lost;
        boomRow_ = row;
        boomCol_ = col;
        field_.revealAll(boomRow_, boomCol_);
        return true;
    }
    checkWin();
    return true;
}

void Game::toggleFlag(int row, int col) {
    if (isOver()) return;
    field_.toggleFlag(row, col);
    checkWin();
}

// Проверка условий победы:
//  1) открыты все ячейки без мин;  2) флаги стоят на всех минах
void Game::checkWin() {
    if (!field_.isGenerated()) return;
    if (field_.allSafeOpened() || field_.allMinesFlagged()) {
        status_ = Status::Won;
        field_.revealAll(-1, -1);   // показать оставшиеся мины
    }
}
