
/*  Cells.h — иерархия классов ячеек игрового поля

  Базовый класс:  Cells
  Производные классы (раскрытые и нераскрытые ячейки каждого вида):
      ClosedEmptyCell   — нераскрытая пустая ячейка (мин рядом нет)
      ClosedNumberCell  — нераскрытая ячейка с числом
      ClosedMineCell    — нераскрытая ячейка с миной
      OpenedEmptyCell   — раскрытая пустая ячейка
      OpenedNumberCell  — раскрытая ячейка с числом
      OpenedMineCell    — раскрытая ячейка с миной
      FlaggedCell       — нераскрытая ячейка с флагом (правая кнопка мыши)
      WrongFlagCell     — ячейка, раскрытая после проигрыша с ошибочным флагом
*/




#pragma once

#include <memory>
#include <string>

#include <SFML/Graphics.hpp>

class TextureManager;

// Состояние ячейки
enum class CellState { Closed, Opened, Flagged };


//  Базовый класс «Ячейка»

class Cells {
public:
    Cells(bool mine, int adjacent) : mine_(mine), adjacent_(adjacent) {}
    virtual ~Cells() = default;

    // Отрисовка ячейки в заданном прямоугольнике (полиморфный метод)
    virtual void draw(sf::RenderTarget& target, const TextureManager& textures,
                      const sf::FloatRect& rect) const = 0;

    // Символьное представление ячейки (для консольного тестирования)
    virtual std::string symbol() const = 0;

    // Текущее состояние ячейки
    virtual CellState state() const = 0;

    // «Открыть» ячейку: возвращает НОВЫЙ объект раскрытого вида.
    // Каждый производный класс сам решает, каким он станет после открытия.
    virtual std::unique_ptr<Cells> reveal() const = 0;

    // Поставить/снять флаг: возвращает НОВЫЙ объект в новом состоянии.
    virtual std::unique_ptr<Cells> toggleFlag() const = 0;

    // Копия ячейки (для замены объектов в сетке)
    virtual std::unique_ptr<Cells> clone() const = 0;

    bool isMine() const { return mine_; }
    int adjacentMines() const { return adjacent_; }

protected:
    bool mine_;      // есть ли мина в этой ячейке
    int adjacent_;   // сколько мин в 8 соседних ячейках
};


//  НЕРАСКРЫТЫЕ ячейки (Closed...)


// Нераскрытая пустая ячейка (под ней нет мины и нет мин по соседству)
class ClosedEmptyCell : public Cells {
public:
    explicit ClosedEmptyCell() : Cells(false, 0) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return "."; }
    CellState state() const override { return CellState::Closed; }
    std::unique_ptr<Cells> reveal() const override;
    std::unique_ptr<Cells> toggleFlag() const override;
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<ClosedEmptyCell>(*this); }
};

// Нераскрытая ячейка с числом (мин нет, но рядом есть мины)
class ClosedNumberCell : public Cells {
public:
    explicit ClosedNumberCell(int adjacent) : Cells(false, adjacent) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return "."; }
    CellState state() const override { return CellState::Closed; }
    std::unique_ptr<Cells> reveal() const override;
    std::unique_ptr<Cells> toggleFlag() const override;
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<ClosedNumberCell>(*this); }
};

// Нераскрытая ячейка с миной
class ClosedMineCell : public Cells {
public:
    explicit ClosedMineCell() : Cells(true, 0) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return "."; }
    CellState state() const override { return CellState::Closed; }
    std::unique_ptr<Cells> reveal() const override;
    std::unique_ptr<Cells> toggleFlag() const override;
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<ClosedMineCell>(*this); }
};


//  РАСКРЫТЫЕ ячейки (Opened...)


// Раскрытая пустая ячейка (рядом мин нет — вокруг автоматически открывается
// область «не заминированных» клеток)
class OpenedEmptyCell : public Cells {
public:
    explicit OpenedEmptyCell() : Cells(false, 0) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return " "; }
    CellState state() const override { return CellState::Opened; }
    std::unique_ptr<Cells> reveal() const override
        { return clone(); }               // уже раскрыта
    std::unique_ptr<Cells> toggleFlag() const override
        { return clone(); }               // флаг ставится только на закрытые
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<OpenedEmptyCell>(*this); }
};

// Раскрытая ячейка с числом: показывает, сколько мин в соседних ячейках
class OpenedNumberCell : public Cells {
public:
    explicit OpenedNumberCell(int adjacent) : Cells(false, adjacent) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override
        { return std::to_string(adjacent_); }
    CellState state() const override { return CellState::Opened; }
    std::unique_ptr<Cells> reveal() const override { return clone(); }
    std::unique_ptr<Cells> toggleFlag() const override { return clone(); }
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<OpenedNumberCell>(*this); }
};

// Раскрытая ячейка с миной (игрок проиграл). exploded — та самая мина,
// на которую наступил игрок (рисуется на красном фоне)
class OpenedMineCell : public Cells {
public:
    explicit OpenedMineCell(bool exploded = false)
        : Cells(true, 0), exploded_(exploded) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return "*"; }
    CellState state() const override { return CellState::Opened; }
    std::unique_ptr<Cells> reveal() const override { return clone(); }
    std::unique_ptr<Cells> toggleFlag() const override { return clone(); }
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<OpenedMineCell>(*this); }

private:
    bool exploded_;  // взорванная мина (проигрыш)
};


//  Особые состояния


// Нераскрытая ячейка с флагом. Помнит, мина под флагом или нет, - для подсчёта «найденных» мин и проверки условия победы.
class FlaggedCell : public Cells {
public:
    FlaggedCell(bool mine, int adjacent) : Cells(mine, adjacent) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return "F"; }
    CellState state() const override { return CellState::Flagged; }
    std::unique_ptr<Cells> reveal() const override
        { return clone(); }               // под флагом ячейку не открывают
    std::unique_ptr<Cells> toggleFlag() const override;  // снять флаг
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<FlaggedCell>(*this); }
};

// Ячейка, показанная после проигрыша: на ней стоял флаг, но мины не было
class WrongFlagCell : public Cells {
public:
    WrongFlagCell() : Cells(false, 0) {}
    void draw(sf::RenderTarget& target, const TextureManager& textures,
              const sf::FloatRect& rect) const override;
    std::string symbol() const override { return "X"; }
    CellState state() const override { return CellState::Opened; }
    std::unique_ptr<Cells> reveal() const override { return clone(); }
    std::unique_ptr<Cells> toggleFlag() const override { return clone(); }
    std::unique_ptr<Cells> clone() const override
        { return std::make_unique<WrongFlagCell>(*this); }
};


//  CellFactory — фабрика ячеек

class CellFactory {
public:
    static std::unique_ptr<Cells> make(CellState state, bool mine, int adjacent,
                                       bool exploded = false);
    // Нераскрытая ячейка по содержимому (пустая / с числом / с миной)
    static std::unique_ptr<Cells> makeClosed(bool mine, int adjacent);
    // Раскрытая ячейка по содержимому
    static std::unique_ptr<Cells> makeOpened(bool mine, int adjacent,
                                             bool exploded = false);
};
