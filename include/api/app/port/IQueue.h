#ifndef API_IQUEUE_H
#define API_IQUEUE_H
#include <mutex>
#include <string>
#include <queue>

namespace api::app
{
    template <typename T>
    class IQueue
    {
    public:
        void Add(const T& item) {
            mutex_.lock();
            queue_.push_back(item);
            mutex_.unlock();
        };
        void AddFirst(const T& item) {
            mutex_.lock();
            queue_.push_front(item);
            mutex_.unlock();
        };
        void Poll(const T& item) {
            mutex_.lock();
            queue_.pop_front();
            mutex_.unlock();
        };
        void PollBack(const T& item) {
            mutex_.lock();
            queue_.pop_back();
            mutex_.unlock();
        };
        bool IsEmpty() {
            return queue_.empty();
        };
        int Size() {
            return queue_.size();
        };
    private:
        std::mutex mutex_;
        std::queue<T> queue_;
    };
}

#endif //API_IQUEUE_H
