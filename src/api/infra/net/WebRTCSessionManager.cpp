#include <utility>

#include "../../../../include/api/infra/net/WebRTCSessionManager.h"

#include "json.hpp"
#include "json_fwd.hpp"

api::infra::WebRTCSessionManager::~WebRTCSessionManager() {
    Stop();
}

void api::infra::WebRTCSessionManager::Start() {
    if (running_.exchange(true)) {
        return;
    }
    acceptThread_ = std::thread(&WebRTCSessionManager::AcceptLoop, this);
}

void api::infra::WebRTCSessionManager::Stop() {
    if (!running_.exchange(false)) {
        return;
    }
    signalCv_.notify_all();
    if (acceptThread_.joinable()) {
        acceptThread_.join();
    }
    std::lock_guard<std::mutex> lock(mu_);
    for (auto& [id, session] : sessions_) {
        if (session) {
            session->Close();
        }
    }
    sessions_.clear();
}

void api::infra::WebRTCSessionManager::HandleOffer(SOCKET clientId, const std::string &json) {
    try {

        const auto obj = nlohmann::json::parse(json);
        const std::string sdp = obj.value("sdp", "");
        if (sdp.empty()) {
            LOG_ERROR("WebRTCSessionManager: offer without sdp, client=%lld",
                      static_cast<long long>(clientId));
            return;
        }
        std::optional<uint32_t> videoSsrc, audioSsrc;
        if (obj.contains("videoSsrc")) {
            videoSsrc = obj["videoSsrc"].get<uint32_t>();
        }
        if (obj.contains("audioSsrc")) {
            audioSsrc = obj["audioSsrc"].get<uint32_t>();
        }
        if (!videoSsrc || !audioSsrc) {
            const auto ssrcs = ParseSsrcFromSdp(sdp);
            if (!videoSsrc && !ssrcs.empty()) videoSsrc = ssrcs[0];
            if (!audioSsrc && ssrcs.size() > 1) audioSsrc = ssrcs[1];
        }

        LOG_INFO("WebRTCSessionManager: receive offer client=%lld videoSsrc=%u audioSsrc=%u",
                 static_cast<long long>(clientId),
                 videoSsrc.value_or(0), audioSsrc.value_or(0));

        auto session = CreateSession(clientId, sdp, videoSsrc, audioSsrc);
        if (!session) {
            LOG_ERROR("WebRTCSessionManager: create session failed, client=%lld",
                      static_cast<long long>(clientId));
            return;
        }
        session->markAnswering();
    } catch (const std::exception& e) {
        LOG_ERROR("WebRTCSessionManager: handle offer failed: %s", e.what());
    }
}

//对 offer 的响应,必须基于 offer 产生
void api::infra::WebRTCSessionManager::HandleAnswer(SOCKET clientId, const std::string &json) {
    auto session = Find(clientId);
    if (!session) {
        LOG_WARN("WebRTCSessionManager: answer for unknown client=%lld",
                static_cast<long long>(clientId));
        return;
    }
    try {
        const auto obj = nlohmann::json::parse(json);
        const std::string sdp = obj.value("sdp", "");
        if (sdp.empty()) {
            return;
        }
        session->OnRemoteSdp(sdp);
    } catch (const std::exception& e) {
        LOG_ERROR("WebRTCSessionManager: handle answer failed: %s", e.what());
    }
}

void api::infra::WebRTCSessionManager::HandleCandidate(SOCKET clientId, const std::string &json) {
    auto session = Find(clientId);
    if (!session) {
        LOG_WARN("WebRTCSessionManager: candidate for unknown client=%lld",
                static_cast<long long>(clientId));
        return;
    }
    try {
        const auto obj = nlohmann::json::parse(json);
        const std::string candidate = obj.value("candidate", "");
        if (candidate.empty()) {
            return;
        }
        session->OnRemoteCandidate(candidate, obj.value("mid", ""));
    } catch (const std::exception& e) {
        LOG_ERROR("WebRTCSessionManager: handle candidate failed: %s", e.what());
    }
}

std::shared_ptr<api::infra::WebRTCSession> api::infra::WebRTCSessionManager::CreateSession(SOCKET clientId, std::string sdp, std::optional<uint32_t> videoSsrc,
                  std::optional<uint32_t> audioSsrc) {
    std::shared_ptr<WebRTCSession> old;
    {
        std::lock_guard<std::mutex> lock(mu_);
        auto it = sessions_.find(clientId);
        if (it != sessions_.end()) {
            old = it->second;
            sessions_.erase(it);
        }
    }
    if (old) {
        old->Close();
    }

    auto session = std::make_shared<WebRTCSession>(
        clientId, sdp, videoSsrc, audioSsrc,
        [this, clientId](const std::string& json) {
            SignalSender sender;
            {
                std::lock_guard<std::mutex> lock(mu_);
                sender = onSignal_;
            }
            if (sender) {
                sender(clientId, json);
            }
        });

    {
        std::lock_guard<std::mutex> lock(mu_);
        sessions_[clientId] = session;
    }
    return session;
}

void api::infra::WebRTCSessionManager::CloseSession(SOCKET sessionId) {
    std::shared_ptr<WebRTCSession> session;
    {
        std::lock_guard<std::mutex> lock(mu_);
        auto it = sessions_.find(sessionId);
        if (it == sessions_.end()) {
            return;
        }
        session = it->second;
        sessions_.erase(it);
    }
    if (session) {
        session->Close();
    }
}

void api::infra::WebRTCSessionManager::OnSignal(SOCKET clientId, std::string type, const std::string &json) {
    std::function<void()> task;
    if (type == "offer") {
        task = [this, clientId, json] { HandleOffer(clientId, json); };
    } else if (type == "answer") {
        task = [this, clientId, json] { HandleAnswer(clientId, json); };
    } else if (type == "candidate") {
        task = [this, clientId, json] { HandleCandidate(clientId, json); };
    } else {
        LOG_WARN("WebRTCSessionManager: unknown signal type=%s", type.c_str());
        return;
    }
    {
        std::lock_guard<std::mutex> lock(mu_);
        if (!running_) { return; }
        taskQueue_.push(std::move(task));
    }
    signalCv_.notify_one();
}

void api::infra::WebRTCSessionManager::SetSignalSender(SignalSender onSignal) {
    std::lock_guard<std::mutex> lock(mu_);
    onSignal_ = std::move(onSignal);
}

std::vector<SOCKET> api::infra::WebRTCSessionManager::GetClientIds(SOCKET clientId) const {
    std::lock_guard<std::mutex> lock(mu_);
    std::vector<SOCKET> clientIds;
    for (const auto& [id, session] : sessions_) {
        if (session && session->IsOpen() && id != clientId) {
            clientIds.push_back(id);
        }
    }
    return clientIds;
}

std::shared_ptr<api::infra::WebRTCSession> api::infra::WebRTCSessionManager::Find(SOCKET clientId) {
    std::lock_guard<std::mutex> lock(mu_);
    auto it = sessions_.find(clientId);
    return it != sessions_.end() ? it->second : nullptr;
}

std::vector<uint32_t> api::infra::WebRTCSessionManager::ParseSsrcFromSdp(const std::string &sdp) {
    std::vector<uint32_t> ssrcs;
    const std::string marker = "a=ssrc:";
    size_t pos = 0;
    while ((pos = sdp.find(marker, pos)) != std::string::npos) {
        pos += marker.size();
        size_t end = pos;
        while (end < sdp.size() &&
               std::isdigit(static_cast<unsigned char>(sdp[end]))) {
            ++end;
        }
        if (end > pos) {
            const auto ssrc = static_cast<uint32_t>(std::stoul(sdp.substr(pos, end - pos)));
            if (ssrcs.empty() || ssrcs.back() != ssrc) {
                ssrcs.push_back(ssrc);
            }
        }
        pos = end;
    }
    return ssrcs;
}

void api::infra::WebRTCSessionManager::AcceptLoop() {
    LOG_INFO("WebRTCSessionManager AcceptLoop start");
    while (running_) {
        std::function<void()> msg;
        {
            std::unique_lock<std::mutex> lock(mu_);
            signalCv_.wait(lock, [this] { return !running_ || !taskQueue_.empty(); });
            if (!running_) { return; }
            msg = std::move(taskQueue_.front());
            taskQueue_.pop();
        }
        if (msg) {
            try {
                msg();
            } catch (const std::exception& e) {
                LOG_ERROR("WebRTCSessionManager: task failed: %s", e.what());
            } catch (...) {
                LOG_ERROR("WebRTCSessionManager: task failed with unknown exception");
            }
        }
    }
    LOG_INFO("WebRTCSessionManager AcceptLoop stop");
}
