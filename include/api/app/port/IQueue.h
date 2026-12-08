#ifndef API_IQUEUE_H
#define API_IQUEUE_H

#include <deque>
#include <mutex>
#include <utility>
#include "api/common/Result.h"

namespace api::app
{
    template <typename T>
    class IQueue
    {
    public:
        void Add(const T& item) {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push_back(item);
        }

        void AddFirst(const T& item) {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push_front(item);
        }

        /**
         * @brief 拿取队首元素并出队
         * @return 成功携带队首元素；队空时返回 kNotFound 失败
         */
        common::Result<T> Poll() {
            std::lock_guard<std::mutex> lock(mutex_);
            if (queue_.empty()) {
                return common::Result<T>::Fail(common::ErrorCode::kNotFound, "queue empty");
            }
            T item = std::move(queue_.front());
            queue_.pop_front();
            return common::Result<T>::Ok(std::move(item));
        }

        /**
         * @brief 拿取队尾元素并出队
         * @return 成功携带队尾元素；队空时返回 kNotFound 失败
         */
        common::Result<T> PollBack() {
            std::lock_guard<std::mutex> lock(mutex_);
            if (queue_.empty()) {
                return common::Result<T>::Fail(common::ErrorCode::kNotFound, "queue empty");
            }
            T item = std::move(queue_.back());
            queue_.pop_back();
            return common::Result<T>::Ok(std::move(item));
        }

        bool IsEmpty() const {
            std::lock_guard<std::mutex> lock(mutex_);
            return queue_.empty();
        }

        int Size() const {
            std::lock_guard<std::mutex> lock(mutex_);
            return static_cast<int>(queue_.size());
        }

    private:
        mutable std::mutex mutex_;
        std::deque<T> queue_;
    };
}

#endif //API_IQUEUE_H
