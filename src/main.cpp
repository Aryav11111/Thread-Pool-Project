#include <iostream>
#include "ThreadPool.hpp"

int main() {
    ThreadPool pool(4);

    auto a = pool.submit([] {
        return 10;
    });

    auto b = pool.submit([] {
        return 20;
    });

    auto c = pool.submit([] {
        return 30;
    });

    std::cout << "Result: " << a.get() + b.get() + c.get() << "\n";
}