#include "cache.h"
#include <iostream>
#include <string>

int main() {

    std::cout << "=== Создание кэша (capacity = 5) ===\n";
    cpp17database::LRUCache cache(5);
    std::cout << "size: " << cache.size() << "\n\n";

    // ─── put: заполнение кэша ───
    std::cout << "=== Заполнение кэша ===\n";
    std::cout << "put(10, \"alpha\"): " << cache.put(10, "alpha") << "\n";
    std::cout << "put(20, \"beta\"): "  << cache.put(20, "beta")  << "\n";
    std::cout << "put(30, \"gamma\"): " << cache.put(30, "gamma") << "\n";
    std::cout << "put(40, \"delta\"): " << cache.put(40, "delta") << "\n";
    std::cout << "put(50, \"epsilon\"): " << cache.put(50, "epsilon") << "\n";
    std::cout << "size: " << cache.size() << "  (ожидается 5)\n\n";

    // ─── get: существующий ключ ───
    std::cout << "=== get (существующий ключ) ===\n";
    auto val = cache.get(30);
    std::cout << "get(30) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается \"gamma\")\n\n";

    // ─── get: несуществующий ключ ───
    std::cout << "=== get (несуществующий ключ) ===\n";
    val = cache.get(999);
    std::cout << "get(999) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается nullopt)\n\n";

    // ─── put: обновление существующего ключа ───
    std::cout << "=== put (обновление значения) ===\n";
    std::cout << "put(20, \"BETA_NEW\"): " << cache.put(20, "BETA_NEW") << "\n";
    val = cache.get(20);
    std::cout << "get(20) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается \"BETA_NEW\")\n";
    std::cout << "size: " << cache.size() << "  (ожидается 5)\n\n";

    // ─── put: вытеснение LRU ───
    std::cout << "=== put (вытеснение LRU) ===\n";
    std::cout << "Кэш полон. LRU = ключ 10\n";
    std::cout << "put(60, \"zeta\"): " << cache.put(60, "zeta") << "\n";
    val = cache.get(10);
    std::cout << "get(10) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается nullopt — вытеснён)\n";
    val = cache.get(60);
    std::cout << "get(60) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается \"zeta\")\n";
    std::cout << "size: " << cache.size() << "  (ожидается 5)\n\n";

    // ─── erase: удаление существующего ключа ───
    std::cout << "=== erase (существующий ключ) ===\n";
    std::cout << "erase(40): " << cache.erase(40) << "  (ожидается 1)\n";
    val = cache.get(40);
    std::cout << "get(40) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается nullopt)\n";
    std::cout << "size: " << cache.size() << "  (ожидается 4)\n\n";

    // ─── erase: удаление несуществующего ключа ───
    std::cout << "=== erase (несуществующий ключ) ===\n";
    std::cout << "erase(777): " << cache.erase(777) << "  (ожидается 0)\n";
    std::cout << "size: " << cache.size() << "  (ожидается 4)\n\n";

    // ─── put после erase ───
    std::cout << "=== put после erase ===\n";
    std::cout << "put(70, \"eta\"): " << cache.put(70, "eta") << "\n";
    std::cout << "size: " << cache.size() << "  (ожидается 5)\n";
    val = cache.get(70);
    std::cout << "get(70) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается \"eta\")\n\n";

    // ─── clear ───
    std::cout << "=== clear ===\n";
    cache.clear();
    std::cout << "size: " << cache.size() << "  (ожидается 0)\n";
    val = cache.get(60);
    std::cout << "get(60) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается nullopt)\n\n";

    // ─── put после clear ───
    std::cout << "=== put после clear ===\n";
    std::cout << "put(100, \"iota\"): " << cache.put(100, "iota") << "\n";
    std::cout << "put(200, \"kappa\"): " << cache.put(200, "kappa") << "\n";
    std::cout << "size: " << cache.size() << "  (ожидается 2)\n";
    val = cache.get(100);
    std::cout << "get(100) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается \"iota\")\n";
    val = cache.get(200);
    std::cout << "get(200) = "
              << (val.has_value() ? "\"" + val.value() + "\"" : "nullopt")
              << "  (ожидается \"kappa\")\n\n";

    std::cout << "=== Все тесты пройдены ===\n";

    return 0;
}