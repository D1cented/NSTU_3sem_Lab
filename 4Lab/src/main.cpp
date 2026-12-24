#include <iostream>

#include "common/Input.h"
#include "tasks/race/RaceTask.h"
#include "tasks/readers_writers/ReadersWriters.h"
#include "tasks/shop/ShopTask.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    while (true) {
        std::cout << "\n=== Лабораторная работа №4. Многопоточность ===\n";
        std::cout << "1 - Гонка потоков и примитивы синхронизации (задание 1)\n";
        std::cout << "2 - Покупки в магазине, вариант 15 (задание 2)\n";
        std::cout << "3 - Читатели-писатели с приоритетом, вариант 3 (задание 3)\n";
        std::cout << "0 - Выход\n";

        const int choice = readInt("Выберите пункт: ", 0);
        if (choice == 0) {
            break;
        } else if (choice == 1) {
            runRaceDemo();
        } else if (choice == 2) {
            runShopDemo();
        } else if (choice == 3) {
            runReadersWritersDemo();
        } else {
            std::cout << "Такого пункта нет.\n";
        }
    }
    return 0;
}
