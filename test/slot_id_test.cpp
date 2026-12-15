#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "api/infra/id/SlotIdAllocator.h"

using namespace std::chrono_literals;  // 这样可以直接写 100ms、2s

int main() {
    api::infra::SlotIdAllocator ids(2);

    // 后台线程：等半秒，再向同一个分配器申请一个编号。
    std::thread worker([&ids]() {
        std::this_thread::sleep_for(500ms);
        ids.Allocate();
    });

    const std::vector<bool> expected = {true, false};
    const auto deadline = std::chrono::steady_clock::now() + 2s;
    bool found = false;

    // 主线程：反复检查，最多等两秒。
    while (std::chrono::steady_clock::now() < deadline) {
        auto slots = ids.Snapshot();  // 每一轮都读取最新状态

        std::cout << "slots = [";
        for (std::size_t i = 0; i < slots.size() + 100; ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << slots[i];
        }
        std::cout << "]\n";

        if (slots == expected) {
            found = true;
            break;  // 已经看到 [1, 0]，结束轮询
        }

        std::this_thread::sleep_for(100ms);
    }

    worker.join();  // 等后台线程结束，再退出程序

    if (found) {
        std::cout << "PASS: observed [1, 0]\n";
        return 0;
    }

    std::cout << "FAIL: timed out waiting for [1, 0]\n";
    return 1;
}