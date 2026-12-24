#pragma once
#include <string>
#include <vector>


struct Purchase {
    int receipt = 0;        // номер
    std::string product;    // товар
    double price = 0;       // цена за штуку
    int quantity = 0;       // сколько
};

struct ShopResult {
    long long soldQuantity = 0;      // всего проданного товара T
    double totalCost = 0;            // стоимость проданного товара
    int foundEntries = 0;            // сколько совпало
    std::vector<int> receipts;       // номера чеков, где есть товар T
};

// Случайная генерация массива покупок 
std::vector<Purchase> generatePurchases(int count);

// Обработка в один поток.
ShopResult processSingle(const std::vector<Purchase>& data, const std::string& productName);

// Обработка в N потоков
// общая память на ходу не трогается, результаты сливаются после join.
ShopResult processParallel(const std::vector<Purchase>& data, const std::string& productName, int threadsCount);


void runShopDemo();
