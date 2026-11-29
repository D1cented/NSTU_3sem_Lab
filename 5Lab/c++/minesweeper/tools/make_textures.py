#!/usr/bin/env python3
"""Генератор текстур для игры «Сапёр» (тайлы 32x32, PNG).
Запуск: python3 tools/make_textures.py
Результат — PNG-файлы в папке assets/ (физически на диске).
"""
from PIL import Image, ImageDraw, ImageFont

SIZE = 32
OUT = "assets"

BASE = (192, 192, 192)       # цвет закрытой клетки
LIGHT = (255, 255, 255)      # светлая грань
DARK = (128, 128, 128)       # тёмная грань
INNER = (185, 185, 185)      # фон открытой клетки

FONT_PATH = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"

NUM_COLORS = {
    1: (0, 0, 255), 2: (0, 128, 0), 3: (255, 0, 0), 4: (0, 0, 128),
    5: (128, 0, 0), 6: (0, 128, 128), 7: (0, 0, 0), 8: (128, 128, 128),
}


def tile_closed() -> Image.Image:
    """Закрытая ячейка: серая с объёмной рамкой."""
    img = Image.new("RGB", (SIZE, SIZE), BASE)
    d = ImageDraw.Draw(img)
    # светлая грань сверху и слева
    d.rectangle([0, 0, SIZE - 1, 1], fill=LIGHT)
    d.rectangle([0, 0, 1, SIZE - 1], fill=LIGHT)
    # тёмная грань снизу и справа
    d.rectangle([0, SIZE - 2, SIZE - 1, SIZE - 1], fill=DARK)
    d.rectangle([SIZE - 2, 0, SIZE - 1, SIZE - 1], fill=DARK)
    return img


def tile_empty() -> Image.Image:
    """Открытая пустая ячейка: плоский фон с тонкой рамкой."""
    img = Image.new("RGB", (SIZE, SIZE), INNER)
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, SIZE - 1, SIZE - 1], outline=DARK)
    return img


def draw_mine(d: ImageDraw.ImageDraw, cx=16, cy=16, color=(0, 0, 0)):
    """Рисует мину: круг, лучи и блик."""
    r = 7
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=color)
    # лучи
    for x1, y1, x2, y2 in [
        (cx - 11, cy, cx + 11, cy),
        (cx, cy - 11, cx, cy + 11),
        (cx - 8, cy - 8, cx + 8, cy + 8),
        (cx - 8, cy + 8, cx + 8, cy - 8),
    ]:
        d.line([x1, y1, x2, y2], fill=color, width=2)
    # блик
    d.point((cx - 3, cy - 3), fill=(255, 255, 255))
    d.point((cx - 4, cy - 3), fill=(255, 255, 255))
    d.point((cx - 3, cy - 4), fill=(255, 255, 255))


def tile_flag() -> Image.Image:
    """Флаг: закрытая ячейка с красным флажком."""
    img = tile_closed()
    d = ImageDraw.Draw(img)
    d.polygon([(17, 7), (17, 17), (8, 12)], fill=(255, 0, 0))   # полотнище
    d.rectangle([15, 7, 17, 23], fill=(0, 0, 0))                # древок
    d.rectangle([10, 23, 22, 26], fill=(0, 0, 0))               # основание
    return img


def tile_mine(bg=INNER, exploded=False) -> Image.Image:
    """Мина на открытом фоне (optionally красный фон — взрыв)."""
    img = Image.new("RGB", (SIZE, SIZE), (255, 0, 0) if exploded else bg)
    d = ImageDraw.Draw(img)
    if not exploded:
        d.rectangle([0, 0, SIZE - 1, SIZE - 1], outline=DARK)
    draw_mine(d)
    return img


def tile_wrong() -> Image.Image:
    """Ошибочный флаг: мина с красным крестом."""
    img = tile_mine()
    d = ImageDraw.Draw(img)
    d.line([5, 5, 27, 27], fill=(255, 0, 0), width=3)
    d.line([27, 5, 5, 27], fill=(255, 0, 0), width=3)
    return img


def tile_number(n: int) -> Image.Image:
    """Открытая ячейка с цифрой n (сколько мин в соседних клетках)."""
    img = tile_empty()
    d = ImageDraw.Draw(img)
    font = ImageFont.truetype(FONT_PATH, 22)
    d.text((16, 17), str(n), fill=NUM_COLORS[n], font=font, anchor="mm")
    return img


def main():
    tile_closed().save(f"{OUT}/closed.png")
    tile_empty().save(f"{OUT}/empty.png")
    tile_flag().save(f"{OUT}/flag.png")
    tile_mine().save(f"{OUT}/mine.png")
    tile_mine(exploded=True).save(f"{OUT}/exploded.png")
    tile_wrong().save(f"{OUT}/wrong.png")
    for n in range(1, 9):
        tile_number(n).save(f"{OUT}/num{n}.png")
    print("Текстуры сгенерированы в папке assets/")


if __name__ == "__main__":
    main()
