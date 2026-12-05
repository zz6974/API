#ifndef API_ITHREADPOOL_H
#define API_ITHREADPOOL_H

#include <condition_variable>
#include <functional>
#include <queue>
#include <thread>
#include "api/common/Logger.h"

class IThreadPool {
public:
    using Task = std::function<void()>;
    using Clock = std::chrono::steady_clock;

    explicit IThreadPool(size_t threads) : stop(false) {
        for (size_t i = 0; i < threads; i++) {
            workers.emplace_back([this] {
                WorkLoop();
            });
        };
    }

    virtual ~IThreadPool() {Stop();};

    void post(Task task) {
        std::lock_guard<std::mutex> lock(queue_mutex);
        tasks.push(std::move(task));
        condition.notify_one();
    }

    void WorkLoop() {
        while (true) {
            Task task;
            {
                std::unique_lock<std::mutex> lock(queue_mutex);
                condition.wait(lock, [this] { return stop || !tasks.empty(); });
                if (stop && tasks.empty()) {
                    return;
                }
                task = std::move(tasks.front());
                tasks.pop();
            }
            try {
                task();
            } catch (const std::exception& e) {
                LOG_ERROR(e.what());
            }
        }
    };

    void Stop() {
        bool expected = false;
        stop.compare_exchange_strong(expected, true);
        condition.notify_all();
        for (auto& worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
    };

    virtual void AddTask(Task task) = 0;

private:
    std::vector<std::thread> workers;
    std::queue<Task> tasks;
    std::mutex queue_mutex;
    std::condition_variable condition;
    std::atomic<bool> stop;
};


#endif //API_ITHREADPOOL_H
