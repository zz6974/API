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
      state_(SignalingState::Answering),
      connection_(std::make_shared<WebRTCConnection>()) {
    if (!connection_->SetupPeerConnect()) {
        LOG_ERROR("WebRTCSession: SetupPeerConnect failed");
        return;
    }
    connection_->SetOnSignal([this](const std::string& json) { signalSender_(json); });
    connection_->SetOnConnected([this]() { markConnected(); });
    connection_->SetOnClosed([this]() { markClosed(); });

    // connection_->SetThreadPool(/*Manager 传入的全局池*/);

    if (videoSsrc_) connection_->SetupVideoTrack(*videoSsrc_);
    if (audioSsrc_) connection_->SetupAudioTrack(*audioSsrc_);

    connection_->SetupDataChannel("control");
    connection_->SetOnMessage([this](const std::vector<char>& msg, bool isBinary) {
        if (dataHandler_) {
            dataHandler_(msg, isBinary);
        } else {
            LOG_WARN("WebRTCSession: no data channel handler, message dropped (size=%zu)", msg.size());
        }
    });
    connection_->SetRemoteDescription(SDP, rtc::Description::Type::Offer);
    connection_->SetLocalDescription(rtc::Description::Type::Answer);
}

WebRTCSession::~WebRTCSession() {
    Close();
}

void WebRTCSession::start() {
    streaming_ = true;
    if (connection_) {
        if (auto video = connection_->Video()) video->start();
        if (auto audio = connection_->Audio()) audio->start();
    }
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

bool WebRTCSession::SendDataText(std::string &text) {
    if (!connection_ || closed_)
        return false;
    connection_->SendText(text);
    return true;
}

bool WebRTCSession::SendDataBinary(const std::vector<char> &data, size_t size) {
    if (!connection_ || closed_)
        return false;
    connection_->SendBinary(data.data(), size);
    return true;
}

void WebRTCSession::SetDataChannel(std::function<void(const std::vector<char> &, bool)> onMessage) {
    std::lock_guard<std::mutex> lock(mu_);
    dataHandler_ = std::move(onMessage);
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
    connection_->SetRemoteDescription(sdp, rtc::Description::Type::Answer);
}

void WebRTCSession::OnRemoteCandidate(const std::string& candidate,
                                      const std::string& mid) {
    if (!connection_) {
        return;
    }
    connection_->AddRemoteCandidate(candidate, mid);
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


