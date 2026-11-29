
//  Renderer.cpp — реализация отрисовки

#include "Renderer.h"

void Renderer::drawText(const std::string& str, unsigned size,
                        sf::Vector2f pos, sf::Color color, bool centered) const {
    if (!textures_.hasFont()) return;
    sf::Text text(utf8(str), textures_.font(), size);
    text.setFillColor(color);
    if (centered) {
        sf::FloatRect bounds = text.getLocalBounds();
        pos.x -= bounds.left + bounds.width / 2.f;
        pos.y -= bounds.top + bounds.height / 2.f;
    }
    text.setPosition(pos);
    window_.draw(text);
}


//  Игровое поле: панель состояния сверху + сетка ячеек

void Renderer::drawBoard(const Game& game) {
    const GameField& field = game.field();

    // --- HUD: мин осталось, флагов, подсказка по управлению ---
    sf::RectangleShape bar(sf::Vector2f(
        static_cast<float>(field.width()) * cellSize_, HUD_HEIGHT));
    bar.setFillColor(sf::Color(50, 50, 70));
    bar.setPosition(0.f, 0.f);
    window_.draw(bar);

    int left = field.mineCount() - field.countFlags();
    drawText("Мины: " + std::to_string(field.mineCount()) +
                 "   Флаги: " + std::to_string(field.countFlags()) +
                 "   Осталось: " + std::to_string(left),
             18, sf::Vector2f(12.f, 12.f), sf::Color::White);
    drawText("ЛКМ — открыть   ПКМ — флаг   R — заново   ESC — меню", 14,
             sf::Vector2f(static_cast<float>(field.width()) * cellSize_ - 12.f,
                          15.f),
             sf::Color(200, 200, 200), false);

    // --- сетка ячеек: каждая ячейка рисует себя 
    for (int r = 0; r < field.height(); ++r)
        for (int c = 0; c < field.width(); ++c) {
            sf::FloatRect rect(c * cellSize_, HUD_HEIGHT + r * cellSize_,
                               cellSize_, cellSize_);
            field.cellAt(r, c).draw(window_, textures_, rect);
        }
}


//  Экран результата: сколько мин найдено и сколько всего сгенерировано

void Renderer::drawEndOverlay(const Game& game) {
    sf::Vector2f center(window_.getView().getCenter());

    sf::RectangleShape panel(sf::Vector2f(520.f, 190.f));
    panel.setFillColor(sf::Color(20, 20, 40, 230));
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(sf::Color::White);
    panel.setPosition(center.x - 260.f, center.y - 95.f);
    window_.draw(panel);

    bool won = game.status() == Game::Status::Won;
    drawText(won ? "ПОБЕДА!" : "ПРОИГРЫШ!", 32,
             sf::Vector2f(center.x, center.y - 55.f),
             won ? sf::Color(80, 220, 80) : sf::Color(230, 70, 70), true);

    drawText("Найдено мин: " + std::to_string(game.foundMines()) + " из " +
                 std::to_string(game.totalMines()) + " сгенерированных",
             20, sf::Vector2f(center.x, center.y), sf::Color::White, true);
    drawText("Открыто ячеек без мин: " + std::to_string(game.openedSafe()),
             18, sf::Vector2f(center.x, center.y + 32.f),
             sf::Color(200, 200, 200), true);
    drawText("ENTER — новая игра      ESC — в меню", 16,
             sf::Vector2f(center.x, center.y + 66.f),
             sf::Color(180, 180, 180), true);
}


//  Главное меню

void Renderer::drawMenu(const std::vector<Difficulty>& items, int selected) {
    sf::Vector2f center(window_.getView().getCenter());
    drawText("ИГРА  «САПЁР»", 42, sf::Vector2f(center.x, 70.f),
             sf::Color::White, true);
    drawText("Выберите уровень сложности  (стрелки + ENTER)", 18,
             sf::Vector2f(center.x, 120.f), sf::Color(190, 190, 190), true);

    float y = 180.f;
    for (size_t i = 0; i < items.size(); ++i) {
        bool active = static_cast<int>(i) == selected;
        if (active) {
            sf::RectangleShape sel(sf::Vector2f(560.f, 42.f));
            sel.setFillColor(sf::Color(60, 60, 100, 220));
            sel.setPosition(center.x - 280.f, y - 6.f);
            window_.draw(sel);
        }
        drawText(items[i].name, 22,
                 sf::Vector2f(center.x, y + 14.f),
                 active ? sf::Color::Yellow : sf::Color::White, true);
        y += 56.f;
    }

    drawText("ESC — выход", 16, sf::Vector2f(center.x, y + 30.f),
             sf::Color(170, 170, 170), true);
}


//  Меню пользовательского режима: три поля ввода

void Renderer::drawCustomMenu(const std::string values[3], int activeField) {
    sf::Vector2f center(window_.getView().getCenter());
    drawText("ПОЛЬЗОВАТЕЛЬСКИЙ РЕЖИМ", 32, sf::Vector2f(center.x, 80.f),
             sf::Color::White, true);

    const char* labels[3] = {"Ширина поля (5..60):",
                             "Высота поля (5..30):",
                             "Количество мин (или 0 — случайно):"};
    float y = 160.f;
    for (int i = 0; i < 3; ++i) {
        if (i == activeField) {
            sf::RectangleShape sel(sf::Vector2f(560.f, 46.f));
            sel.setFillColor(sf::Color(60, 60, 100, 220));
            sel.setPosition(center.x - 280.f, y - 8.f);
            window_.draw(sel);
        }
        drawText(std::string(labels[i]) + "  " + values[i], 22,
                 sf::Vector2f(center.x - 260.f, y + 14.f),
                 i == activeField ? sf::Color::Yellow : sf::Color::White);
        y += 64.f;
    }

    drawText("TAB / СТРЕЛКИ — следующее поле    ENTER — начать    "
             "ESC — назад",
             16, sf::Vector2f(center.x, y + 30.f), sf::Color(190, 190, 190),
             true);
}


//  Перевод пикселей в клетку
sf::Vector2i Renderer::pixelToCell(int x, int y) const {
    int col = static_cast<int>(x / cellSize_);
    int row = static_cast<int>((y - static_cast<int>(HUD_HEIGHT)) / cellSize_);
    return {col, row};
}
