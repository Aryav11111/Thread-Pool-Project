#include <thread>
#include <future>
#include <iostream>
#include <queue>
#include <functional>
#include <mutex>
#include <vector>
#include <stdexcept>
#include <condition_variable>

int main() {
    // Queue to store tasks as a void function
    std::queue<std::function<void()>> tasks;

    // Packages the task so the return value can be used by future
    // Uses a shared pointer so task doesn't die after enqueue
    auto task = std::make_shared<std::packaged_task<int()>>([] {
        return 42;
    });

    // Stores the future return value of the task
    std::future<int> result = task->get_future();

    // Pushes task lambda into queue, converting to void return type
    tasks.push([task] {
        (*task)();
    });

    // Stores and remove current job to work on
    auto work = tasks.front();
    tasks.pop();

    std::cout << result.get() << "\n";
}


class ThreadPool {
    // Variables not accessible by users
    private:
        std::queue<std::function<void()>> tasks;
        std::vector<std::thread> workers;
        std::mutex mtx;
        std::condition_variable cd;
        bool shutdown = false;
    public:
        explicit ThreadPool(size_t numThreads) {
            if (numThreads == 0) {
                throw std::invalid_argument("Must have at least one thread");
            }

            for (size_t i = 0; i < numThreads; i++) {
                workers.emplace_back([this] {
                    while (true) {
                        std::function<void()> job;

                    }
                });
            }
        }
}   