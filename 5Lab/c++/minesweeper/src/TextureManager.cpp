
//  TextureManager.cpp — загрузка текстур и шрифта

#include "TextureManager.h"

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

TextureManager::TextureManager(const std::string& assetsDir) : dir_(assetsDir) {
    // все текстуры, которые использует игра
    const std::string names[] = {
        "closed", "empty", "flag", "mine", "exploded", "wrong",
        "num1", "num2", "num3", "num4", "num5", "num6", "num7", "num8"};
    for (const std::string& name : names)
        loadOrCreate(name);

    // шрифт: сначала файл из проекта, затем системные шрифты

    const std::string fontPaths[] = {
        dir_ + "/font.ttf",
        dir_ + "/font.otf",
        std::string("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"),
        std::string("/usr/share/fonts/TTF/DejaVuSans.ttf"),
        std::string("/usr/share/fonts/dejavu/DejaVuSans.ttf"),
        std::string("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"),
        std::string("/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf"),
        std::string("/usr/share/fonts/truetype/freefont/FreeSans.ttf"),
        std::string("C:/Windows/Fonts/arial.ttf"),
        std::string("C:/Windows/Fonts/segoeui.ttf"),
        std::string("/System/Library/Fonts/Supplemental/Arial.ttf")};
    for (const std::string& path : fontPaths) {
        if (!fs::exists(path)) continue;
        if (font_.loadFromFile(path)) {
            hasFont_ = true;
            std::cout << "Шрифт загружен: " << path << "\n";
            break;
        }
        std::cerr << "Предупреждение: не удалось загрузить шрифт " << path << "\n";
    }
    if (!hasFont_) {
        std::cerr << "Предупреждение: шрифт не найден, текст не будет "
                     "отображаться. Проверьте, что файл assets/font.ttf "
                     "находится рядом с программой\n";
    }
}

sf::Texture& TextureManager::loadOrCreate(const std::string& name) {
    auto& texture = textures_[name];
    const std::string path = dir_ + "/" + name + ".png";
    if (!fs::exists(path) || !texture.loadFromFile(path)) {
        std::cerr << "Предупреждение: текстура " << path
                  << " не найдена, используется запасная\n";
        texture = makeFallback(name);
    }
    return texture;
}

const sf::Texture& TextureManager::get(const std::string& name) const {
    return textures_.at(name);
}

// Простая запасная текстура 32x32, если PNG-файл отсутствует
sf::Texture TextureManager::makeFallback(const std::string& name) {
    sf::Image image;
    image.create(32, 32, sf::Color(192, 192, 192));
    sf::Color fill(192, 192, 192);
    if (name == "empty") fill = sf::Color(185, 185, 185);
    else if (name == "mine" || name == "wrong") fill = sf::Color(60, 60, 60);
    else if (name == "exploded") fill = sf::Color(220, 30, 30);
    else if (name == "flag") fill = sf::Color(150, 150, 150);
    if (name.rfind("num", 0) == 0) fill = sf::Color(30, 30, 160);
    for (unsigned x = 1; x < 31; ++x)
        for (unsigned y = 1; y < 31; ++y)
            image.setPixel(x, y, fill);

    sf::Texture texture;
    texture.loadFromImage(image);
    return texture;
}
