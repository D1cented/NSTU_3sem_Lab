#include "ShopTask.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>
#include <unordered_set>

#include "common/Input.h"
#include "common/Timer.h"

namespace {

ShopResult processRange(const std::vector<Purchase>& data, size_t begin, size_t end,
                        const std::string& productName) {
    ShopResult result;
    for (size_t i = begin; i < end; ++i) {
        const Purchase& p = data[i];
        if (p.product == productName) {
            result.soldQuantity += p.quantity;
            result.totalCost += p.price * p.quantity;
            result.foundEntries++;
            result.receipts.push_back(p.receipt);
        }
    }
    return result;
}

// Один и тот же чек может встретиться дважды, если товар купили два раза в одном чеке.
// В итоговом списке чеков только раз
void uniqueReceipts(std::vector<int>& receipts) {
    std::unordered_set<int> seen;
    seen.reserve(receipts.size());
    std::vector<int> unique;
    unique.reserve(receipts.size());
    for (int receipt : receipts) {
        if (seen.insert(receipt).second) {
            unique.push_back(receipt);
        }
    }
    receipts = std::move(unique);
}

void printReceipts(const ShopResult& result) {
    std::cout << "Номера чеков: ";
    if (result.receipts.empty()) {
        std::cout << "нет\n";
        return;
    }
    const size_t show = std::min<size_t>(result.receipts.size(), 20);
    for (size_t i = 0; i < show; ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << result.receipts[i];
    }
    if (result.receipts.size() > show) {
        std::cout << " ... (всего " << result.receipts.size() << ")";
    }
    std::cout << "\n";
}

}  // namespace

std::vector<Purchase> generatePurchases(int count) {
    const std::vector<std::string> names = {
        "Молоко", "Хлеб", "Сыр", "Яйцо", "Кофе", "Чай", "Сахар", "Масло",
    };

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> productDist(0, static_cast<int>(names.size()) - 1);
    std::uniform_int_distribution<int> priceCents(2000, 50000);  // 20.00 .. 500.00
    std::uniform_int_distribution<int> quantityDist(1, 5);

    std::vector<Purchase> data;
    data.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        Purchase p;
        p.receipt = 1000 + i / 5;  // по 5 покупок в одном чеке
        p.product = names[static_cast<size_t>(productDist(rng))];
        p.price = priceCents(rng) / 100.0;
        p.quantity = quantityDist(rng);
        data.push_back(p);
    }
    return data;
}

ShopResult processSingle(const std::vector<Purchase>& data, const std::string& productName) {
    ShopResult result = processRange(data, 0, data.size(), productName);
    uniqueReceipts(result.receipts);
    return result;
}

ShopResult processParallel(const std::vector<Purchase>& data, const std::string& productName, int threadsCount) {
    if (threadsCount <= 1 || data.empty()) {
        return processSingle(data, productName);
    }

    const size_t chunk = (data.size() + static_cast<size_t>(threadsCount) - 1) / static_cast<size_t>(threadsCount);
    std::vector<ShopResult> parts(static_cast<size_t>(threadsCount));

    std::vector<std::thread> threads;
    threads.reserve(static_cast<size_t>(threadsCount));
    for (int t = 0; t < threadsCount; ++t) {
        const size_t begin = std::min(static_cast<size_t>(t) * chunk, data.size());
        const size_t end = std::min(begin + chunk, data.size());
        threads.emplace_back([&, t, begin, end] {
            // Каждый поток пишет только в свой parts[t] 
            parts[static_cast<size_t>(t)] = processRange(data, begin, end, productName);
        });
    }
    for (auto& th : threads) {
        th.join();
    }

    // Сливаем части в главном потоке, уже после всех join.
    ShopResult result;
    for (const auto& part : parts) {
        result.soldQuantity += part.soldQuantity;
        result.totalCost += part.totalCost;
        result.foundEntries += part.foundEntries;
        result.receipts.insert(result.receipts.end(), part.receipts.begin(), part.receipts.end());
    }
    uniqueReceipts(result.receipts);
    return result;
}

void runShopDemo() {
    int count = readInt("Размер массива покупок (Enter = 1000000): ", 1000000);
    int threadsCount = readInt("Число параллельных потоков (Enter = 4): ", 4);
    std::string productName = readText("Товар T (Enter = Молоко): ", "Молоко");
    if (count < 0) count = 0;
    if (threadsCount < 1) threadsCount = 1;
    if (threadsCount > 64) threadsCount = 64;

    std::vector<Purchase> data = generatePurchases(count);

    Timer timer;
    timer.start();
    ShopResult single = processSingle(data, productName);
    const double msSingle = timer.elapsedMs();

    timer.start();
    ShopResult parallel = processParallel(data, productName, threadsCount);
    const double msParallel = timer.elapsedMs();

    std::cout << "\nТовар: " << productName << "\n";
    std::cout << "Найдено записей: " << single.foundEntries << "\n";
    std::cout << "Количество проданного товара: " << single.soldQuantity << "\n";
    std::cout << std::fixed << std::setprecision(2)
              << "Стоимость проданного товара: " << single.totalCost << "\n";
    printReceipts(single);

    std::cout << "Время без многопоточности: " << msSingle << " мс\n";
    std::cout << "Время с многопоточностью (потоков: " << threadsCount << "): " << msParallel << " мс\n";
    if (msParallel > 0.0) {
        std::cout << "Ускорение: " << (msSingle / msParallel) << " раза\n";
    }

    const bool same = single.soldQuantity == parallel.soldQuantity
        && single.receipts == parallel.receipts
        && std::abs(single.totalCost - parallel.totalCost) < 0.01;
    std::cout << "Проверка (один поток vs много потоков): " << (same ? "совпало" : "НЕ совпало") << "\n";
}
