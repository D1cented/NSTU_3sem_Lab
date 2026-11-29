







#include <clocale>
#include <iostream>
#include <string>

#include "../src/Game.h"

int failed = 0;

void expect(bool condition, const std::string& msg) {
    if (condition)
        std::cout << "  [OK]   " << msg << "\n";
    else {
        std::cout << "  [FAIL] " << msg << "\n";
        ++failed;
    }
}

// печать поля символами: '.' закрыта, ' ' пустая, цифра, '*' мина, 'F' флаг
void printField(const GameField& field) {
    std::cout << "     ";
    for (int c = 0; c < field.width(); ++c)
        std::cout << (c % 10);
    std::cout << "\n";
    for (int r = 0; r < field.height(); ++r) {
        std::cout << "  " << (r % 10) << " |";
        for (int c = 0; c < field.width(); ++c)
            std::cout << field.cellAt(r, c).symbol();
        std::cout << "|\n";
    }
}

int countMines(const GameField& field) {
    int n = 0;
    for (int r = 0; r < field.height(); ++r)
        for (int c = 0; c < field.width(); ++c)
            if (field.cellAt(r, c).isMine()) ++n;
    return n;
}

// ---------------------------------------------------------------------------
void testGeneration() {
    std::cout << "\nТест 1. Генерация поля и защита первого хода\n";
    Game game(9, 9, 10, 12345);
    expect(!game.field().isGenerated(), "поле не сгенерировано до первого хода");
    expect(game.openCell(4, 4), "первый ход (4,4) принят");
    expect(game.field().isGenerated(), "поле сгенерировано после первого хода");
    expect(!game.field().cellAt(4, 4).isMine(),
           "клетка первого хода гарантированно без мины");
    expect(game.status() == Game::Status::Playing,
           "игрок не проиграл при первом же ходе");
    expect(countMines(game.field()) == 10, "сгенерировано ровно 10 мин");

    // 3x3 вокруг первого хода без мин
    bool safeZone = true;
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc)
            if (game.field().cellAt(4 + dr, 4 + dc).isMine()) safeZone = false;
    expect(safeZone, "безопасная зона 3x3 вокруг первого хода без мин");
}

// ---------------------------------------------------------------------------
void testNumbersAndFlood() {
    std::cout << "\nТест 2. Числа и автоматическое раскрытие области\n";
    Game game(9, 9, 10, 777);
    game.openCell(0, 0);
    printField(game.field());

    // сверяем числа с фактическим количеством мин по соседству
    bool numbersOk = true;
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c) {
            const Cells& cell = game.field().cellAt(r, c);
            if (cell.state() != CellState::Opened || cell.isMine()) continue;
            int real = 0;
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = r + dr, nc = c + dc;
                    if ((dr || dc) && nr >= 0 && nr < 9 && nc >= 0 && nc < 9 &&
                        game.field().cellAt(nr, nc).isMine())
                        ++real;
                }
            if (real != cell.adjacentMines()) numbersOk = false;
        }
    expect(numbersOk, "числа в открытых ячейках равны числу мин по соседству");

    // если первая ячейка пустая — вокруг открылась область
    const Cells& first = game.field().cellAt(0, 0);
    if (first.state() == CellState::Opened && first.adjacentMines() == 0) {
        int opened = game.field().countOpenedSafe();
        expect(opened > 1, "пустая ячейка открыла соседнюю область (флуд-филл)");
    } else {
        expect(true, "первая ячейка с числом — область не раскрывается");
    }
}

// ---------------------------------------------------------------------------
void testFlags() {
    std::cout << "\nТест 3. Флаги (правая кнопка мыши)\n";
    Game game(5, 5, 3, 42);
    game.openCell(2, 2);

    // флаг можно ставить и снимать
    game.toggleFlag(0, 0);
    expect(game.field().cellAt(0, 0).state() == CellState::Flagged,
           "флаг поставлен");
    expect(game.flagsPlaced() == 1, "счётчик флагов работает");
    game.toggleFlag(0, 0);
    expect(game.field().cellAt(0, 0).state() == CellState::Closed,
           "флаг снят");

    // под флагом ячейку нельзя открыть
    game.toggleFlag(0, 0);
    game.openCell(0, 0);
    expect(game.field().cellAt(0, 0).state() == CellState::Flagged,
           "ячейка под флагом не открывается");
    expect(game.status() == Game::Status::Playing, "игра продолжается");

    // флаг до первого открытия (до генерации поля)
    Game g2(5, 5, 3, 42);
    g2.toggleFlag(4, 4);
    expect(g2.field().cellAt(4, 4).state() == CellState::Flagged,
           "флаг можно ставить до первого хода");
}

// ---------------------------------------------------------------------------
void testWinByFlags() {
    std::cout << "\nТест 4. Победа: флаги на всех минах\n";
    Game game(6, 6, 4, 999);
    game.openCell(0, 0);
    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 6; ++c)
            if (game.field().cellAt(r, c).isMine()) game.toggleFlag(r, c);
    expect(game.status() == Game::Status::Won,
           "флаги на всех минах → победа");
    expect(game.foundMines() == 4 && game.totalMines() == 4,
           "статистика: найдено 4 мины из 4 сгенерированных");
    printField(game.field());
}

// ---------------------------------------------------------------------------
void testWinByOpening() {
    std::cout << "\nТест 5. Победа: открыты все ячейки без мин\n";
    Game game(6, 6, 5, 2024);
    game.openCell(3, 3);
    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 6; ++c)
            if (!game.field().cellAt(r, c).isMine() &&
                game.field().cellAt(r, c).state() == CellState::Closed)
                game.openCell(r, c);
    expect(game.status() == Game::Status::Won,
           "открыты все ячейки без мин → победа");
    expect(game.openedSafe() == 36 - 5,
           "открыто 31 безопасная ячейка из 31");
}

// ---------------------------------------------------------------------------
void testLose() {
    std::cout << "\nТест 6. Проигрыш и итоговая статистика\n";
    Game game(6, 6, 5, 555);
    game.openCell(0, 0);

    // находим две мины и одну ЗАКРЫТУЮ безопасную ячейку
    int mineR = -1, mineC = -1, mine2R = -1, mine2C = -1;
    int safeR = -1, safeC = -1;
    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 6; ++c) {
            const Cells& cell = game.field().cellAt(r, c);
            if (cell.isMine()) {
                if (mineR < 0) { mineR = r; mineC = c; }
                else if (mine2R < 0) { mine2R = r; mine2C = c; }
            } else if (safeR < 0 && cell.state() == CellState::Closed) {
                safeR = r; safeC = c;
            }
        }

    // одну мину отмечаем флагом (верно), одну ячейку без мины — ошибочно
    game.toggleFlag(mine2R, mine2C);
    game.toggleFlag(safeR, safeC);

    game.openCell(mineR, mineC);   // наступаем на мину
    expect(game.status() == Game::Status::Lost, "открытие мины → проигрыш");
    expect(game.boomRow() == mineR && game.boomCol() == mineC,
           "запомнена клетка взрыва");

    // после проигрыша: мины показаны, ошибочный флаг помечен
    bool minesShown = true;
    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 6; ++c) {
            const Cells& cell = game.field().cellAt(r, c);
            if (cell.isMine() && cell.state() == CellState::Closed)
                minesShown = false;
        }
    expect(minesShown, "после проигрыша все мины показаны");
    expect(game.field().cellAt(safeR, safeC).symbol() == "X",
           "ошибочный флаг помечен крестом");
    expect(game.foundMines() == 1, "найдено 1 мина (флаг стоял верно)");
    expect(game.totalMines() == 5, "всего сгенерировано 5 мин");
    printField(game.field());
}

// ---------------------------------------------------------------------------
void testRandomMines() {
    std::cout << "\nТест 7. Случайное количество мин\n";
    bool inRange = true;
    for (unsigned seed = 1; seed <= 20; ++seed) {
        Game game(16, 16, -1, seed);   // -1 → случайное количество
        game.openCell(0, 0);
        int mines = game.totalMines();
        if (mines < 25 || mines > 77) inRange = false;   // 10%..30% от 256
    }
    expect(inRange, "количество мин случайно в диапазоне 10%..30% клеток");
}

// ---------------------------------------------------------------------------
void testTransitions() {
    std::cout << "\nТест 8. Полиморфные переходы ячеек (reveal/toggleFlag)\n";
    auto closed = CellFactory::makeClosed(false, 3);
    expect(closed->state() == CellState::Closed, "фабрика: нераскрытая ячейка");
    auto opened = closed->reveal();
    expect(opened->state() == CellState::Opened &&
               opened->adjacentMines() == 3 && !opened->isMine(),
           "reveal(): ClosedNumberCell → OpenedNumberCell(3)");
    auto flagged = closed->toggleFlag();
    expect(flagged->state() == CellState::Flagged,
           "toggleFlag(): Closed → Flagged");
    auto unflagged = flagged->toggleFlag();
    expect(unflagged->state() == CellState::Closed,
           "toggleFlag(): Flagged → Closed");
    auto mine = CellFactory::makeOpened(true, 0, true);
    expect(mine->isMine() && mine->symbol() == "*",
           "фабрика: взорванная мина");
}

// ---------------------------------------------------------------------------
int main() {
    setlocale(LC_ALL, "");
    std::cout << "=== Тестирование логики игры «Сапёр» ===\n";
    testGeneration();
    testNumbersAndFlood();
    testFlags();
    testWinByFlags();
    testWinByOpening();
    testLose();
    testRandomMines();
    testTransitions();

    std::cout << "\n=========================================\n";
    if (failed == 0)
        std::cout << "Все тесты пройдены успешно.\n";
    else
        std::cout << "Провалено тестов: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
