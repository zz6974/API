#include "api/infra/net/WebrtcSession.h"
#include "api/common/Logger.h"

using namespace api::infra;
#define SD_H264_RATE 25 // 25fps 普通视频帧率

WebRTCSession::WebRTCSession(SOCKET clientId, std::string SDP,
                             std::optional<uint32_t> videoSsrc,
                             std::optional<uint32_t> audioSsrc,
                             SignalSender sender)
    : clientId_(clientId),
      videoSsrc_(videoSsrc), audioSsrc_(audioSsrc),
      signalSender_(std::move(sender)),
      connection_(std::make_shared<WebRTCConnection>()) {
    if (!connection_->SetupPeerConnect()) {
        LOG_ERROR("WebRTCSession: SetupPeerConnect failed");
        return;
    }
    connection_->SetOnSignal([this](const std::string& json) { signalSender_(json); });
    connection_->SetOnConnected([this]() { markConnected(); });

    if (videoSsrc_) connection_->SetupVideoTrack(*videoSsrc_);
    if (audioSsrc_) connection_->SetupAudioTrack(*audioSsrc_);

    connection_->SetupDataChannel("control");
    connection_->SetRemoteDescription(SDP);
}

WebRTCSession::~WebRTCSession() {
    Close();
}

void WebRTCSession::start() {
    streaming_ = true;
}

void WebRTCSession::markOffering() {
    std::lock_guard<std::mutex> lock(mu_);
    state_ = SignalingState::Offering;
}

void WebRTCSession::markAnswering() {
    std::lock_guard<std::mutex> lock(mu_);
    state_ = SignalingState::Answering;
}

void WebRTCSession::markConnected() {
    std::lock_guard<std::mutex> lock(mu_);
    state_ = SignalingState::Connected;
}


void WebRTCSession::markClosed() {
    std::lock_guard<std::mutex> lock(mu_);
    state_ = SignalingState::Closed;
}

SignalingState WebRTCSession::GetSignalingState() {
    std::lock_guard<std::mutex> lock(mu_);
    return state_;
}

void WebRTCSession::Close() {
    if (closed_.exchange(true)) {
        return;
    }
    if (connection_) {
        connection_->Close();
    }
}

SOCKET WebRTCSession::ClientId() const {
    return clientId_;
}

void WebRTCSession::OnRemoteSdp(const std::string& sdp) {
    if (!connection_) {
        return;
    }
    connection_->SetRemoteDescription(sdp);
}

void WebRTCSession::OnRemoteCandidate(const std::string& candidate,
                                      const std::string& mid) {
    if (!connection_) {
        return;
    }
    connection_->AddRemoteCandidate(rtc::Candidate(candidate , mid));
}

void WebRTCSession::Watch(std::shared_ptr<app::ICameraChannel> channel) {
    if (!channel || closed_) {
        return;
    }
    channel_ = std::move(channel);
    if (streaming_.exchange(true)) {
        return;
    }
}

bool WebRTCSession::IsOpen() const {
    return !closed_;
}


