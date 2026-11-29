
/*  TextureManager.h — загрузка текстур и шрифта

  Текстуры (PNG-файлы) лежат физически на диске в папке assets/:
      closed.png, empty.png, flag.png, mine.png, exploded.png,
      wrong.png, num1.png ... num8.png, font.ttf
  Если файл не найден, создаётся простая запасная текстура.
*/
#pragma once

#include <map>
#include <string>

#include <SFML/Graphics.hpp>

class TextureManager {
public:
    explicit TextureManager(const std::string& assetsDir = "assets");

    // получить текстуру по имени ("closed", "num1", "mine", ...)
    const sf::Texture& get(const std::string& name) const;

    // шрифт для текста интерфейса
    const sf::Font& font() const { return font_; }
    bool hasFont() const { return hasFont_; }

private:
    sf::Texture& loadOrCreate(const std::string& name);
    static sf::Texture makeFallback(const std::string& name);

    std::string dir_;
    std::map<std::string, sf::Texture> textures_;
    sf::Font font_;
    bool hasFont_ = false;
};
