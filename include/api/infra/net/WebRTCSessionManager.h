#ifndef API_WEBRTCSESSIONMANAGER_H
#define API_WEBRTCSESSIONMANAGER_H

#include "api/infra/net/WebrtcSession.h"
#include "api/infra/net/WebRTC.h"
#include "api/app/port/IThreadPool.h"
#include "api/app/port/IQueue.h"

namespace api::infra {
    class WebRTCSessionManager {
    public:
        /// 信令出口回调：会话产生的 SDP/候选按 clientId 定向发回
        using SignalSender = std::function<void(SOCKET clientId, const std::string& json)>;

        WebRTCSessionManager() = default;
        ~WebRTCSessionManager();

        void Start();
        void Stop();
        std::shared_ptr<WebRTCSession> CreateSession(SOCKET clientId, std::string sdp, std::optional<uint32_t> videoSsrc ,
                  std::optional<uint32_t> audioSsrc);
        void CloseSession(SOCKET sessionId);

        /// 信令入口：transport 回调线程调用，仅入队唤醒，重活由接收线程串行处理
        void OnSignal(SOCKET clientId, std::string type, const std::string& json);
        void SetSignalSender(SignalSender onSignal);
        std::vector<SOCKET> GetClientIds(SOCKET clientId) const;
        std::shared_ptr<WebRTCSession> Find(SOCKET clientId);
        std::vector<uint32_t> ParseSsrcFromSdp(const std::string& sdp);
        void HandleOffer(SOCKET clientId, const std::string& json);
        void HandleAnswer(SOCKET clientId, const std::string& json);
        void HandleCandidate(SOCKET clientId, const std::string& json);

    private:
        //接收线程
        void AcceptLoop();

        std::unordered_map<SOCKET, std::shared_ptr<WebRTCSession>> sessions_;
        SignalSender onSignal_;

        std::atomic<bool> running_ = false;
        std::thread acceptThread_;
        mutable std::mutex mu_;
        std::condition_variable signalCv_;
        std::queue<std::function<void()>> taskQueue_;
        std::shared_ptr<app::IThreadPool> audioThreadPool_;
        std::shared_ptr<app::IThreadPool> videoThreadPool_;
    };
}
#endif //API_WEBRTCSESSIONMANAGER_H
