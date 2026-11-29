
//  Cells.cpp — реализация методов иерархии ячеек и фабрики ячеек

#include "Cells.h"
#include "TextureManager.h"

#include <stdexcept>


//  Вспомогательная функция: отрисовать спрайт текстуры name в прямоугольнике

namespace {
void drawSprite(sf::RenderTarget& target, const TextureManager& textures,
                const std::string& name, const sf::FloatRect& rect) {
    sf::Sprite sprite(textures.get(name));
    // масштабируем тайл 32x32 под нужный размер клетки
    float tw = static_cast<float>(sprite.getTexture()->getSize().x);
    float th = static_cast<float>(sprite.getTexture()->getSize().y);
    sprite.setScale(rect.width / tw, rect.height / th);
    sprite.setPosition(rect.left, rect.top);
    target.draw(sprite);
}
}  // namespace


//  ClosedEmptyCell

void ClosedEmptyCell::draw(sf::RenderTarget& target,
                           const TextureManager& textures,
                           const sf::FloatRect& rect) const {
    drawSprite(target, textures, "closed", rect);
}

std::unique_ptr<Cells> ClosedEmptyCell::reveal() const {
    return std::make_unique<OpenedEmptyCell>();
}

std::unique_ptr<Cells> ClosedEmptyCell::toggleFlag() const {
    return std::make_unique<FlaggedCell>(mine_, adjacent_);
}


//  ClosedNumberCell

void ClosedNumberCell::draw(sf::RenderTarget& target,
                            const TextureManager& textures,
                            const sf::FloatRect& rect) const {
    drawSprite(target, textures, "closed", rect);
}

std::unique_ptr<Cells> ClosedNumberCell::reveal() const {
    return std::make_unique<OpenedNumberCell>(adjacent_);
}

std::unique_ptr<Cells> ClosedNumberCell::toggleFlag() const {
    return std::make_unique<FlaggedCell>(mine_, adjacent_);
}


//  ClosedMineCell

void ClosedMineCell::draw(sf::RenderTarget& target,
                          const TextureManager& textures,
                          const sf::FloatRect& rect) const {
    drawSprite(target, textures, "closed", rect);
}

std::unique_ptr<Cells> ClosedMineCell::reveal() const {
    return std::make_unique<OpenedMineCell>();
}
    return std::make_unique<FlaggedCell>(mine_, adjacent_);
}


//  OpenedEmptyCell

void OpenedEmptyCell::draw(sf::RenderTarget& target,
                           const TextureManager& textures,
                           const sf::FloatRect& rect) const {
    drawSprite(target, textures, "empty", rect);
}


//  OpenedNumberCell

void OpenedNumberCell::draw(sf::RenderTarget& target,
                            const TextureManager& textures,
                            const sf::FloatRect& rect) const {
    // цифра запечена в текстуре num1..num8
    drawSprite(target, textures, "num" + std::to_string(adjacent_), rect);
}


//  OpenedMineCell

void OpenedMineCell::draw(sf::RenderTarget& target,
                          const TextureManager& textures,
                          const sf::FloatRect& rect) const {
    drawSprite(target, textures, exploded_ ? "exploded" : "mine", rect);
}


//  FlaggedCell

void FlaggedCell::draw(sf::RenderTarget& target,
                       const TextureManager& textures,
                       const sf::FloatRect& rect) const {
    drawSprite(target, textures, "flag", rect);
}

std::unique_ptr<Cells> FlaggedCell::toggleFlag() const {
    // снятие флага: возвращаем исходную нераскрытую ячейку по содержимому
    return CellFactory::makeClosed(mine_, adjacent_);
}


//  WrongFlagCell

void WrongFlagCell::draw(sf::RenderTarget& target,
                         const TextureManager& textures,
                         const sf::FloatRect& rect) const {
    drawSprite(target, textures, "wrong", rect);
}


//  CellFactory

std::unique_ptr<Cells> CellFactory::makeClosed(bool mine, int adjacent) {
    if (mine) return std::make_unique<ClosedMineCell>();
    if (adjacent > 0) return std::make_unique<ClosedNumberCell>(adjacent);
    return std::make_unique<ClosedEmptyCell>();
}

std::unique_ptr<Cells> CellFactory::makeOpened(bool mine, int adjacent,
                                               bool exploded) {
    if (mine) return std::make_unique<OpenedMineCell>(exploded);
    if (adjacent > 0) return std::make_unique<OpenedNumberCell>(adjacent);
    return std::make_unique<OpenedEmptyCell>();
}

std::unique_ptr<Cells> CellFactory::make(CellState state, bool mine,
                                         int adjacent, bool exploded) {
    switch (state) {
        case CellState::Closed:  return makeClosed(mine, adjacent);
        case CellState::Opened:  return makeOpened(mine, adjacent, exploded);
        case CellState::Flagged: return std::make_unique<FlaggedCell>(mine, adjacent);
    }
    throw std::logic_error("CellFactory: неизвестное состояние ячейки");
}
