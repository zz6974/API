//
// Created by ZhuanZ（无密码） on 2026/11/27.
//


#include "api/infra/net/WebrtcSession.h"

#include "api/common/Logger.h"

using namespace api::infra;

#define SD_H264_RATE 25 // 25fps 普通视频帧率

WebRTCSession::WebRTCSession(SOCKET clientId, std::string SDP,
                             SignalSender sender)
    : clientId_(clientId), signalSender_(std::move(sender)) {
    if (!SetupPeerConnection()) {
        LOG_ERROR("WebRTCSession: SetupPeerConnection failed");
        return;
    }
    pc_->setRemoteDescription(SDP);
    SetupDataChannel();
    SetupVideoTrack();
    SetupAudioTrack();
}

WebRTCSession::~WebRTCSession() {
    Close();
}

void WebRTCSession::start() {
    streaming_ = true;
    if (video_) streamThread_ = std::thread([this]() { VideoLoop(); });
    if (audio_) streamThread_ = std::thread([this]() { AudioLoop(); });
}

void WebRTCSession::Close() {
    if (closed_.exchange(true)) {
        return;
    }
    if (pc_) {
        pc_->close();
    }
}

SOCKET WebRTCSession::ClientId() const {
    return clientId_;
}

void WebRTCSession::OnRemoteSdp(const std::string& sdp) {
    if (!pc_) {
        return;
    }
    pc_->setRemoteDescription(sdp);
}

void WebRTCSession::OnRemoteCandidate(const std::string& candidate,
                                      const std::string& mid) {
    if (!pc_) {
        return;
    }
    pc_->addRemoteCandidate(candidate);
}

void WebRTCSession::Watch(std::shared_ptr<app::ICameraChannel> channel) {
    if (!channel || closed_) {
        return;
    }
    channel_ = std::move(channel);
    if (streaming_.exchange(true)) {
        return;
    }
    streamThread_ = std::thread([this]() { VideoLoop(); });
}

void WebRTCSession::VideoLoop() {
    static constexpr auto interval = std::chrono::milliseconds(1000 / SD_H264_RATE);
    auto nextTick = std::chrono::steady_clock::now();
    while (!closed_) {
        auto frame = channel_->GetLatestFrame();
        if (!frame.empty()) {
            frameQueue_.Add(CTL::ByteArray(frame.data(), frame.size()));
        }
        nextTick += interval;
        std::this_thread::sleep_until(nextTick);
    }
}

void WebRTCSession::AudioLoop() {
    static constexpr auto interval = std::chrono::milliseconds(20);
    auto nextTick = std::chrono::steady_clock::now();
    while (!closed_) {
        auto frame = audioQueue_.Poll();
        if (frame) {
            //处理音频
        }
        nextTick += interval;
        std::this_thread::sleep_until(nextTick);
    }

}

bool WebRTCSession::SetupPeerConnection() {
    rtc::Configuration config;
    config.iceServers.emplace_back("stun:stun.l.google.com:19302");
    pc_ = std::make_shared<rtc::PeerConnection>(config);
    return pc_ != nullptr;
}

bool WebRTCSession::SetupDataChannel() {
    if (!pc_) {
        return false;
    }
    dc_ = pc_->createDataChannel("control");
    return dc_ != nullptr;
}

bool WebRTCSession::SetupVideoTrack() {
    if (!pc_) {
        return false;
    }
    rtc::Description::Video video;
    video.addH264Codec(96);
    video.addSSRC(videoSsrc_, "stream-send");
    video_ = std::make_shared<VideoStream>(pc_->addTrack(video));
    return video_ != nullptr;
}

bool WebRTCSession::SetupAudioTrack() {
    if (!pc_) {
        return false;
    }
    rtc::Description::Audio audio;
    audio.addOpusCodec(111);
    audio.addSSRC(audioSsrc_, "stream-send");
    audio_ = std::make_shared<AudioStream>(pc_->addTrack(audio));
    audio_->SetupReceiver(audioQueue_);
    return audio_ != nullptr;
}

bool WebRTCSession::IsOpen() const {
    return !closed_;
}
