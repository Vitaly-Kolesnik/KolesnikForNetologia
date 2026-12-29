#include <iostream>
#include <memory>

#include "database.hpp"

int main() {
    auto real_db = VeryHeavyDatabase();

    std::cout << "=== CacheProxyDB ===" << std::endl;
    auto cached_db = CacheProxyDB(std::addressof(real_db));
    std::cout << cached_db.GetData("key") << std::endl;
    std::cout << cached_db.GetData("key") << std::endl;

    std::cout << "=== TestDB ===" << std::endl;
    auto test_db = TestDB(std::addressof(real_db));
    std::cout << test_db.GetData("key") << std::endl;

    std::cout << "=== OneShotDB (shots = 2) ===" << std::endl;
    auto limit_db = OneShotDB(std::addressof(real_db), 2);
    std::cout << limit_db.GetData("key") << std::endl;
    std::cout << limit_db.GetData("key") << std::endl;
    std::cout << limit_db.GetData("key") << std::endl;

    std::cout << "=== OneShotDB (default shots = 1) ===" << std::endl;
    auto single_db = OneShotDB(std::addressof(real_db));
    std::cout << single_db.GetData("key") << std::endl;
    std::cout << single_db.GetData("key") << std::endl;

    return 0;
}
