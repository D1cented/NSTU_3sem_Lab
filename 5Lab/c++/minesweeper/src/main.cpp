
/*  main.cpp — точка входа: меню, обработка ввода, игровой цикл (SFML)

  Управление:
      ЛКМ          — открыть ячейку
      ПКМ          — поставить/снять флаг
      R / N        — начать заново
      ESC          — вернуться в меню / выход
      ENTER        — подтвердить выбор / новая игра после конца
*/
#include <algorithm>
#include <clocale>
#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

#include "Difficulty.h"
#include "Game.h"
#include "Renderer.h"
#include "TextureManager.h"

namespace {

// параметры запускаемой игры
struct GameConfig {
    int width;
    int height;
    int mines;   // -1 → случайное количество мин
};

// размер клетки на экране подбирается под размер поля
float chooseCellSize(int cols, int rows) {
    constexpr float MAX_W = 1280.f, MAX_H = 860.f;
    float s = std::min(MAX_W / cols, (MAX_H - Renderer::HUD_HEIGHT) / rows);
    return std::clamp(s, 14.f, 32.f);
}


//  Меню пользовательского режима: ввод ширины, высоты и числа мин

std::optional<GameConfig> runCustomMenu(sf::RenderWindow& window,
                                        Renderer& renderer) {
    std::string values[3] = {"16", "16", "40"};
    int active = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) return std::nullopt;
            if (event.type == sf::Event::TextEntered) {
                auto& v = values[active];
                if (event.text.unicode >= '0' && event.text.unicode <= '9' &&
                    v.size() < 3)
                    v += static_cast<char>(event.text.unicode);
                else if (event.text.unicode == 8 && !v.empty())  // Backspace
                    v.pop_back();
            }
            if (event.type == sf::Event::KeyPressed) {
                // Enter/Return обрабатываются вместе (в разных версиях SFML
                // это может быть одна или две клавиши)
                if (event.key.code == sf::Keyboard::Escape) {
                    return std::nullopt;
                } else if (event.key.code == sf::Keyboard::Tab ||
                           event.key.code == sf::Keyboard::Down) {
                    active = (active + 1) % 3;
                } else if (event.key.code == sf::Keyboard::Up) {
                    active = (active + 2) % 3;
                } else if (event.key.code == sf::Keyboard::Return ||
                           event.key.code == sf::Keyboard::Enter) {
                    GameConfig cfg{};
                    cfg.width = std::clamp(
                        values[0].empty() ? 16 : std::stoi(values[0]), 5, 60);
                    cfg.height = std::clamp(
                        values[1].empty() ? 16 : std::stoi(values[1]), 5, 30);
                    int mines = values[2].empty() ? 0 : std::stoi(values[2]);
                    // 0 мин → случайное количество
                    cfg.mines = (mines == 0)
                                    ? -1
                                    : std::clamp(mines, 1,
                                                 cfg.width * cfg.height - 9);
                    return cfg;
                }
            }
        }
        window.clear(sf::Color(30, 30, 50));
        renderer.drawCustomMenu(values, active);
        window.display();
    }
    return std::nullopt;
}


//  Главное меню: выбор уровня сложности

std::optional<GameConfig> runMenu(sf::RenderWindow& window, Renderer& renderer) {
    const auto items = Difficulty::presets();
    int selected = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) return std::nullopt;
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    return std::nullopt;
                } else if (event.key.code == sf::Keyboard::Up) {
                    selected =
                        (selected + static_cast<int>(items.size()) - 1) %
                        static_cast<int>(items.size());
                } else if (event.key.code == sf::Keyboard::Down) {
                    selected = (selected + 1) % static_cast<int>(items.size());
                } else if (event.key.code == sf::Keyboard::Return ||
                           event.key.code == sf::Keyboard::Enter) {
                    const Difficulty& d = items[selected];
                    if (d.width == 0)   // пользовательский режим
                        return runCustomMenu(window, renderer);
                    return GameConfig{d.width, d.height, d.mines};
                }
            }
        }
        window.clear(sf::Color(30, 30, 50));
        renderer.drawMenu(items, selected);
        window.display();
    }
    return std::nullopt;
}


//  Игровая сессия (можно перезапускать без возврата в меню).
//  Возвращает true — вернуться в меню, false — выход из программы.

bool runGame(sf::RenderWindow& window, Renderer& renderer, GameConfig cfg) {
    bool playAgain = true;
    while (playAgain) {
        playAgain = false;
        Game game(cfg.width, cfg.height, cfg.mines);

        // окно подстраивается под размер поля
        float cell = chooseCellSize(cfg.width, cfg.height);
        renderer.setCellSize(cell);
        window.create(sf::VideoMode(static_cast<unsigned>(cfg.width * cell),
                                    static_cast<unsigned>(
                                        cfg.height * cell + Renderer::HUD_HEIGHT)),
                      utf8("Сапёр"));
        window.setFramerateLimit(60);

        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) return false;

                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape) return true;
                    if (event.key.code == sf::Keyboard::R ||
                        event.key.code == sf::Keyboard::N ||
                        ((event.key.code == sf::Keyboard::Return ||
                          event.key.code == sf::Keyboard::Enter) &&
                         game.isOver())) {
                        playAgain = true;   // новая игра с теми же настройками
                        break;
                    }
                }

                if (!game.isOver() &&
                    event.type == sf::Event::MouseButtonPressed) {
                    sf::Vector2i idx = renderer.pixelToCell(
                        event.mouseButton.x, event.mouseButton.y);
                    if (idx.x >= 0 && idx.x < cfg.width && idx.y >= 0 &&
                        idx.y < cfg.height) {
                        if (event.mouseButton.button == sf::Mouse::Left)
                            game.openCell(idx.y, idx.x);
                        else if (event.mouseButton.button == sf::Mouse::Right)
                            game.toggleFlag(idx.y, idx.x);
                    }
                }
            }
            if (playAgain) break;

            window.clear(sf::Color(30, 30, 50));
            renderer.drawBoard(game);
            if (game.isOver()) renderer.drawEndOverlay(game);
            window.display();
        }
    }
    return true;
}

}  // namespace

int main() {
    setlocale(LC_ALL, "");

    sf::RenderWindow window(sf::VideoMode(720, 560), utf8("Сапёр — меню"));
    window.setFramerateLimit(60);

    TextureManager textures("assets");   // текстуры из папки assets/
    Renderer renderer(window, textures);

    // цикл «меню ↔ игра», пока пользователь не закроет окно
    while (window.isOpen()) {
        std::optional<GameConfig> cfg = runMenu(window, renderer);
        if (!cfg) break;
        if (!runGame(window, renderer, *cfg)) break;

        window.create(sf::VideoMode(720, 560), utf8("Сапёр — меню"));
        window.setFramerateLimit(60);
    }
    return 0;
}
