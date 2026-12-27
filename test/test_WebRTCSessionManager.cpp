// ============================================================
// WebRTC 信令闭环测试（进程内运行，无网络依赖）
//  - 用 libdatachannel 造一个"假浏览器"生成合法 offer
//  - 注入 FakeSender 代替 transport，捕获 Manager 回发的信令
//  - 不修改项目任何源代码，由 test/CMakeLists.txt 独立构建
// ============================================================
#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "api/infra/net/WebRTCSessionManager.h"
#include "nlohmann/json.hpp"

namespace {

int g_failures = 0;

#define CHECK(cond, name)                                                     \
    do {                                                                      \
        if (cond) {                                                           \
            std::cout << "[PASS] " << name << std::endl;                      \
        } else {                                                              \
            std::cout << "[FAIL] " << name << " (line " << __LINE__ << ")"    \
                      << std::endl;                                           \
            ++g_failures;                                                     \
        }                                                                     \
    } while (0)

/**
 * @brief 假信令出口：代替 transport 捕获 Manager 回发的信令
 */
class FakeSender {
public:
    struct Message {
        SOCKET clientId = -1;
        std::string json;
    };

    void OnSend(SOCKET clientId, const std::string& json) {
        std::lock_guard<std::mutex> lock(mu_);
        messages_.push_back({clientId, json});
        cv_.notify_all();
    }

    /** @brief 等待至少 count 条消息（带超时防挂死） */
    bool WaitFor(size_t count, int timeoutMs = 5000) {
        std::unique_lock<std::mutex> lock(mu_);
        return cv_.wait_for(lock, std::chrono::milliseconds(timeoutMs),
                            [&] { return messages_.size() >= count; });
    }

    /** @brief 等待包含指定 type 的信令（候选与 answer 到达顺序不定） */
    bool WaitForSignal(const std::string& type, int timeoutMs = 5000) {
        std::unique_lock<std::mutex> lock(mu_);
        return cv_.wait_for(lock, std::chrono::milliseconds(timeoutMs), [&] {
            for (const auto& m : messages_) {
                try {
                    if (nlohmann::json::parse(m.json).value("type", "") == type) {
                        return true;
                    }
                } catch (const std::exception&) {
                }
            }
            return false;
        });
    }

    std::vector<Message> Snapshot() {
        std::lock_guard<std::mutex> lock(mu_);
        return messages_;
    }

private:
    std::mutex mu_;
    std::condition_variable cv_;
    std::vector<Message> messages_;
};

/**
 * @brief 假浏览器：进程内的 libdatachannel 对端，负责生成合法 offer
 */
class FakeBrowser {
public:
    FakeBrowser() {
        rtc::Configuration config;
        config.disableAutoNegotiation = true; // 浏览器侧显式控制 offer 时机
        pc_ = std::make_shared<rtc::PeerConnection>(config);
    }

    bool MakeOffer() {
        // 与真实浏览器一致：video/audio 媒体行 + 数据通道
        rtc::Description::Video video;
        video.addH264Codec(96);
        video.addSSRC(1001, "video-send");
        pc_->addTrack(video);
        rtc::Description::Audio audio;
        audio.addOpusCodec(111);
        audio.addSSRC(1002, "audio-send");
        pc_->addTrack(audio);
        pc_->createDataChannel("control");

        pc_->setLocalDescription();
        // onLocalDescription 是异步回调，但 localDescription() 在
        // setLocalDescription() 返回后立即可用，直接同步读取
        for (int i = 0; i < 50; ++i) {
            if (const auto desc = pc_->localDescription()) {
                offerSdp_ = std::string(*desc);
                return true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        return false;
    }

    const std::string& OfferSdp() const { return offerSdp_; }

private:
    std::shared_ptr<rtc::PeerConnection> pc_;
    std::string offerSdp_;
};

/**
 * @brief 纯函数测试：SDP 解析 ssrc（含同一 ssrc 多行属性去重）
 */
void TestParseSsrcFromSdp() {
    std::cout << "\n== TestParseSsrcFromSdp ==\n";
    api::infra::WebRTCSessionManager manager;

    const std::string sdp =
        "v=0\r\n"
        "m=video 9 UDP/TLS/RTP/SAVPF 96\r\n"
        "a=ssrc:1001 cname:video\r\n"
        "a=ssrc:1001 msid:stream track\r\n"
        "m=audio 9 UDP/TLS/RTP/SAVPF 111\r\n"
        "a=ssrc:1002 cname:audio\r\n";
    const auto ssrcs = manager.ParseSsrcFromSdp(sdp);
    CHECK(ssrcs.size() == 2, "解析出 2 个去重后的 ssrc");
    if (ssrcs.size() == 2) {
        CHECK(ssrcs[0] == 1001 && ssrcs[1] == 1002, "ssrc 值与顺序正确");
    }

    const auto empty = manager.ParseSsrcFromSdp("v=0\r\nno ssrc line\r\n");
    CHECK(empty.empty(), "无 a=ssrc 时返回空");
}

/**
 * @brief 核心闭环测试：offer 进来 -> 创建会话 -> answer 定向回发
 */
void TestOfferAnswerLoop() {
    std::cout << "\n== TestOfferAnswerLoop ==\n";
    api::infra::WebRTCSessionManager manager;
    auto fake = std::make_shared<FakeSender>();
    manager.SetSignalSender([fake](SOCKET clientId, const std::string& json) {
        fake->OnSend(clientId, json);
    });
    manager.Start();

    FakeBrowser browser;
    CHECK(browser.MakeOffer(), "假浏览器生成 offer");

    nlohmann::json offer;
    offer["type"] = "offer";
    offer["sdp"] = browser.OfferSdp();
    offer["videoSsrc"] = 1001;
    offer["audioSsrc"] = 1002;
    manager.OnSignal(42, "offer", offer.dump());

    CHECK(fake->WaitForSignal("answer"), "Manager 回发了 answer");
    const auto msgs = fake->Snapshot();
    const auto it = std::find_if(msgs.begin(), msgs.end(), [](const auto& m) {
        try {
            return nlohmann::json::parse(m.json).value("type", "") == "answer";
        } catch (const std::exception&) {
            return false;
        }
    });
    if (it == msgs.end()) {
        manager.Stop();
        return;
    }

    CHECK(it->clientId == 42, "answer 定向回发 clientId=42");
    const auto obj = nlohmann::json::parse(it->json);
    CHECK(obj.value("type", "") == "answer", "回发类型为 answer");
    CHECK(!obj.value("sdp", "").empty(), "answer 携带非空 SDP");

    CHECK(manager.Find(42) != nullptr, "会话已登记到 sessions_");
    const auto ids = manager.GetClientIds(static_cast<SOCKET>(-1));
    CHECK(ids.size() == 1 && ids[0] == 42, "GetClientIds 返回新会话");

    manager.Stop();
}

/**
 * @brief 路由与防御测试：未知客户端候选 / 未知信令类型
 */
void TestCandidateRouting() {
    std::cout << "\n== TestCandidateRouting ==\n";
    api::infra::WebRTCSessionManager manager;
    auto fake = std::make_shared<FakeSender>();
    manager.SetSignalSender([fake](SOCKET clientId, const std::string& json) {
        fake->OnSend(clientId, json);
    });
    manager.Start();

    nlohmann::json cand;
    cand["type"] = "candidate";
    cand["candidate"] = "candidate:1 1 udp 2122260223 192.168.1.1 54321 typ host";
    cand["mid"] = "0";
    manager.OnSignal(999, "candidate", cand.dump());
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    CHECK(fake->Snapshot().empty(), "未知客户端的候选被丢弃且不回发");

    manager.OnSignal(999, "garbage", "{}");
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    CHECK(fake->Snapshot().empty(), "未知信令类型被丢弃且不崩溃");

    manager.Stop();
}

} // namespace

int main() {
    TestParseSsrcFromSdp();
    TestOfferAnswerLoop();
    TestCandidateRouting();

    std::cout << "\n"
              << (g_failures == 0 ? "== ALL TESTS PASSED =="
                                  : "== TESTS FAILED ==")
              << std::endl;
    return g_failures == 0 ? 0 : 1;
}
