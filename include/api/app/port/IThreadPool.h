#ifndef API_ITHREADPOOL_H
#define API_ITHREADPOOL_H

#include <condition_variable>
#include <functional>
#include <queue>
#include <thread>
#include "api/common/Logger.h"
namespace api::app {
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
        // 延迟执行 , 任务调度队列
        void scheduleAfter(std::chrono::milliseconds delay, Task task) {
            auto time = std::chrono::steady_clock::now() + delay;
            std::lock_guard<std::mutex> lock(queue_mutex);
            time_queue.push({time, std::move(task)});
            condition.notify_one();
        };
        virtual void AddTask(Task task) = 0;

    private:
        struct DelayedItem {
            Clock::time_point due;
            Task task;
            bool operator>(const DelayedItem& o) const { return due > o.due; }
        };
        //priority_queue 以时间作为优先级，优先级别越高先出队 , 任务调度队列
        std::priority_queue<DelayedItem,
            std::vector<DelayedItem>,
            std::greater<>> time_queue;
        std::vector<std::thread> workers;
        // 任务队列
        std::queue<Task> tasks;
        std::mutex queue_mutex;
        std::condition_variable condition;
        std::atomic<bool> stop;
    };
}
#endif //API_ITHREADPOOL_H
