#include "../../../../include/api/infra/net/WebRTC.h"
#include "api/common/Logger.h"
#include "nlohmann/json.hpp"
#include <rtc/rtppacketizationconfig.hpp>
#include <rtc/h264rtpdepacketizer.hpp>

bool api::infra::WebSocketTransport::init(const std::string &ip, int port) {
    if (!m_webSocket.Init(ip , port)) {
        LOG_ERROR("Failed to init websocket server");
        return false;
    }
    m_bind.URL = "/ws";
    m_bind.OnOpenFun = [this](CTL::WebClient& client) {
        LOG_INFO("WebSocket opened:{}" , client.GetID()); };
    m_bind.OnCloseFun = [this](CTL::WebClient& client) { LOG_INFO("WebSocket closed:{}" , client.GetID()); };
    m_bind.OnErrorFun = [this](CTL::WebClient& client) { LOG_INFO("WebSocket error:{}" , client.GetID()); };
    m_bind.OnMessageFun = [this](CTL::WebClient& client) {
        auto buffer = client.GetBuffer();
        const std::string json(buffer.begin() , buffer.end());
        try {
            const auto obj = nlohmann::json::parse(json);
            const std::string type = obj.value("type", "");
            if (type == "offer" || type == "answer") {
                if (m_onSignal) m_onSignal(client.GetID(), type, json);
            } else if (type == "candidate") {
                if (m_onSignal) m_onSignal(client.GetID(), type, json);
            }
        } catch (const std::exception& e){
            LOG_ERROR("WebSocket message parse failed: {}", e.what());
        }
};
    m_webSocket.InitBind(m_bind);
    m_running = true;
    return true;
}

void api::infra::WebSocketTransport::Run() {
    if (!m_running) return;
    m_thread = std::thread([this]() {
        m_webSocket.Running();
    });
}

void api::infra::WebSocketTransport::Stop() {
    m_running = false;
    m_thread.join();
}

bool api::infra::WebSocketTransport::SendSignal(SOCKET clientId, const std::string &json) {
    auto client = m_webSocket.getClient(clientId);
    if (!client) {
        LOG_ERROR("Client not found");
        return false;
    }
    return client->SendText(json.c_str());
}

void api::infra::WebSocketTransport::SetOnSignal(onSignalFunc func) {
    m_onSignal = std::move(func);
}

void api::infra::WebSocketTransport::SetOnClose(onCloseFunc func) {
    m_onClose = std::move(func);
}

void api::infra::WebSocketTransport::SetOnOpen(onOpenFunc func) {
    m_onOpen = std::move(func);
}

api::infra::WebRTCConnection::~WebRTCConnection() {
    Close();
}

bool api::infra::WebRTCConnection::SetupPeerConnect() {
    rtc::Configuration config;
    config.disableAutoNegotiation = true;
    config.iceServers.emplace_back("stun:stun.l.google.com:19302");
    m_peerConnection = std::make_shared<rtc::PeerConnection>(config);

    m_peerConnection->onLocalDescription([this](const rtc::Description& description) {
        nlohmann::json msg;
        msg["type"] = description.type() == rtc::Description::Type::Offer ? "offer" : "answer";
        msg["sdp"] = std::string(description);
        if (m_onSignal) m_onSignal(msg.dump());
    });

    m_peerConnection->onLocalCandidate([this](const rtc::Candidate& candidate) {
        nlohmann::json msg;
        msg["type"] = "candidate";
        msg["candidate"] = std::string(candidate);
        msg["mid"] = candidate.mid();
        if (m_onSignal) m_onSignal(msg.dump());
    });

    m_peerConnection->onStateChange([this](rtc::PeerConnection::State state) {
        if (state == rtc::PeerConnection::State::Connected && m_onConnected) {
            m_onConnected();
        } else if ((state == rtc::PeerConnection::State::Failed ||
                    state == rtc::PeerConnection::State::Closed) && m_onClosed) {
            m_onClosed();
        }
    });

    m_peerConnection->onTrack([this](const std::shared_ptr<rtc::Track>& track) {
        if (!track) {
            return;
        }
        const auto media = track->description();
        LOG_INFO("WebRTCConnection: incoming track mid=%s type=%s dir=%d",
                 track->mid().c_str(), media.type().c_str(),
                 static_cast<int>(media.direction()));
        if (media.type() == "video") {
            // 拆包器必须在 onFrame 注册之前挂载：把 RTP 载荷重组为 Annex-B 完整 NAL
            track->setMediaHandler(std::make_shared<rtc::H264RtpDepacketizer>());
            m_videoStream = std::make_shared<VideoStream>(track, m_threadPool);
            m_videoStream->GetLastVideoFrame();
        } else if (media.type() == "audio") {
            m_audioStream = std::make_shared<AudioStream>(track, m_threadPool);
            m_audioStream->GetLastAudioFrame();
        }
    });
    return m_peerConnection != nullptr;
}

bool api::infra::WebRTCConnection::SetupVideoTrack(uint32_t ssrc) {
    if (!m_peerConnection) {
        LOG_ERROR("Peer connection not found");
        return false;
    }
    rtc::Description::Video video;
    video.addH264Codec(96);
    video.addSSRC(ssrc, "video");
    m_videoStream= std::make_shared<VideoStream>(
        m_peerConnection -> addTrack(static_cast<rtc::Description::Media>(video)),
        m_threadPool);
    m_videoStream -> SetupPacketizer(ssrc , "video" , 96);
    return m_videoStream != nullptr;
}

bool api::infra::WebRTCConnection::SetupAudioTrack(uint32_t ssrc) {
    if (!m_peerConnection) {
        LOG_ERROR("SetupAudioTrack failed: PeerConnection not initialized");
        return false;
    }
    rtc::Description::Audio audio;
    audio.addOpusCodec(111);
    audio.addSSRC(ssrc, "audio-send");
    m_audioStream = std::make_shared<AudioStream>(m_peerConnection->addTrack(audio), m_threadPool);

    m_audioStream->SetupPacketizer(ssrc, "audio-send", 111);
    return m_audioStream != nullptr;
}

bool api::infra::WebRTCConnection::SetupDataChannel(const std::string& label) {
      if (!m_peerConnection) {
        LOG_ERROR("SetupDataChannel failed: PeerConnection not initialized");
        return false;
    }
    //onDataChannel:接收通道注册方     , CreatChannel : 通道主动发起方
    m_peerConnection->onDataChannel([this, label](const std::shared_ptr<rtc::DataChannel>& channel) {
        if (!channel || channel->label() != label) {
            LOG_WARN("WebRTCConnection: ignore unexpected data channel label=%s",
                     channel ? channel->label().c_str() : "null");
            return;
        }
        LOG_INFO("WebRTCConnection: incoming data channel '%s'", channel->label().c_str());
        m_dataChannel = std::make_shared<DataChannel>(channel);
        m_dataChannel->SetupCallbacks(
            [this](const std::vector<char>& message, bool isBinary) {
                LOG_INFO("DataChannel message received, isBinary=%d, size=%zu", isBinary, message.size());
                if (m_onMessage) m_onMessage(message, isBinary);
            },
            [this]() {
                LOG_INFO("DataChannel opened");
                m_running = true;
            },
            [this]() {
                LOG_INFO("DataChannel closed");
                m_running = false;
            });
    });
    return true;
}


void api::infra::WebRTCConnection::SendText(const std::string &text) {
    if (!m_dataChannel || !m_dataChannel->IsOpen()) {
        LOG_ERROR("DataChannel not open");
        return;
    }
    try {
        m_dataChannel -> SendText(text);
    }
    catch (const std::exception &e) {
        LOG_ERROR("DataChannel send failed: %s", e.what());
    }
}

void api::infra::WebRTCConnection::SendBinary(const void *data, size_t size) {
    if (!m_dataChannel || !m_dataChannel->IsOpen()) {
        LOG_ERROR("DataChannel not open");
        return;
    }
    try {
        m_dataChannel -> SendBinary(data ,size);
    }
    catch (const std::exception &e) {
        LOG_ERROR("DataChannel send failed: %s", e.what());
    }
}

void api::infra::WebRTCConnection::SetRemoteDescription(const std::string &sdp, rtc::Description::Type type) {
    if (!m_peerConnection) {
        LOG_ERROR("PeerConnection not initialized");
        return;
    }
    try {
        m_peerConnection -> setRemoteDescription(rtc::Description(sdp, type));
    }
    catch (const std::exception &e) {
        LOG_ERROR("PeerConnection setRemoteDescription failed: %s", e.what());
    }
}

void api::infra::WebRTCConnection::SetLocalDescription(rtc::Description::Type type) {
    if (!m_peerConnection) {
        LOG_ERROR("PeerConnection not initialized");
        return;
    }
    try {
        m_peerConnection -> setLocalDescription(type);
    }
    catch (const std::exception &e) {
        LOG_ERROR("PeerConnection setLocalDescription failed: %s", e.what());
    }
}

void api::infra::WebRTCConnection::AddRemoteCandidate(const std::string &candidate, const std::string &mid) {
    if (!m_peerConnection) {
        LOG_ERROR("PeerConnection not initialized");
        return;
    }
    try {
        m_peerConnection -> addRemoteCandidate(rtc::Candidate(candidate, mid));
    }
    catch (const std::exception &e) {
        LOG_ERROR("PeerConnection addRemoteCandidate failed: %s", e.what());
    }
}

bool api::infra::WebRTCConnection::IsDataChannelOpen() const {
    return m_dataChannel->IsOpen();
}

bool api::infra::WebRTCConnection::IsOpen() const {
    return m_running;
}

void api::infra::WebRTCConnection::SetOnSignal(onSignalFunc func) {
    m_onSignal = std::move(func);
}

void api::infra::WebRTCConnection::SetOnMessage(onMessageFunc func) {
    m_onMessage = std::move(func);
}

void api::infra::WebRTCConnection::SetOnConnected(onConnectedFunc func) {
    m_onConnected = std::move(func);
}

void api::infra::WebRTCConnection::SetOnClosed(onClosedFunc func) {
    m_onClosed = std::move(func);
}

void api::infra::WebRTCConnection::Close() {
    m_running = false;
    if (m_videoStream) m_videoStream->close();
    if (m_audioStream) m_audioStream->close();
    if (m_dataChannel) m_dataChannel->close();
    if (m_peerConnection) m_peerConnection->close();
}

void api::infra::MediaStream::close() {
    if (!m_track) return;
    try {
        m_track->close();
    }catch (const std::exception &e) {
        LOG_ERROR("MediaStream close failed: %s", e.what());
    }
    m_started = false;
    m_paused = false;
    LOG_INFO("MediaStream closed");
}

void api::infra::MediaStream::start() {
    if (!m_track) {
        return;
    }
    m_started = true;
    m_paused = false;
    scheduleNext();
    LOG_INFO("MediaStream started, mid=%s", m_track->mid().c_str());
}

void api::infra::MediaStream::pause() {
    m_paused = true;
}

void api::infra::MediaStream::resume() {
    m_paused = false;
}

bool api::infra::MediaStream::send(const rtc::binary &data) {
    if (!m_track || !m_track->isOpen() || m_paused) {
        return false;
    }
    try {
        return m_track->send(data);
    } catch (const std::exception& e) {
        LOG_ERROR("MediaStream send failed: %s", e.what());
        return false;
    }
}

std::string api::infra::MediaStream::GetStreamInfo() {
    return m_track ->description();
}

bool api::infra::MediaStream::IsOpen() const {
    return m_track -> isOpen();
}

bool api::infra::MediaStream::IsPaused() const {
    return m_track -> isClosed();
}

api::common::Result<CTL::ByteArray> api::infra::VideoStream::GetQueueVideoFrame() {

    return video_queue.Poll();
}

void api::infra::VideoStream::GetLastVideoFrame() {
    std::lock_guard<std::mutex> lock(video_mu);
    m_track -> onFrame([this](const rtc::binary& frame,rtc::FrameInfo) {
       std::lock_guard<std::mutex> lock(video_mu);
        video_queue.Add(CTL::ByteArray(frame.data() , frame.size()));
    });
}

void api::infra::VideoStream::scheduleNext() {
    auto now = std::chrono::steady_clock::now();
    V_nextDue += V_interval;
    if (now - V_nextDue > V_interval) V_nextDue = now + V_interval;
    auto delay = std::chrono::duration_cast<std::chrono::milliseconds>(V_nextDue - now);
    std::weak_ptr<VideoStream> weak = std::dynamic_pointer_cast<VideoStream>(shared_from_this());
    thread_pool_->scheduleAfter(delay , [weak] {
        if (auto self = weak.lock(); self && self -> IsRunning()) {
            self -> GetLastVideoFrame();
            self -> scheduleNext();
        }
    }
    );
}

api::common::Result<CTL::ByteArray> api::infra::AudioStream::GetQueueAudioFrame() {
    std::lock_guard<std::mutex> lock(audio_mu);
    return audio_queue.Poll();
}

void api::infra::AudioStream::GetLastAudioFrame() {
    std::lock_guard<std::mutex> lock(audio_mu);
    m_track -> onFrame([this](const rtc::binary& frame,rtc::FrameInfo) {
       std::lock_guard<std::mutex> lock(audio_mu);
        audio_queue.Add(CTL::ByteArray(frame.data() , frame.size()));
    });
}
// 时间推进逻辑：固定速率执行，确保音频帧的及时获取和处理，避免帧丢失和延迟
// now 记录现在时间 ， nextDue 记录下次执行时间，interval 记录时间间隔
void api::infra::AudioStream::scheduleNext() {
    auto now = std::chrono::steady_clock::now();
    A_nextDue += A_interval;
    if (now - A_nextDue > A_interval) A_nextDue = now + A_interval;
    auto delay = std::chrono::duration_cast<std::chrono::milliseconds>(A_nextDue - now);
    std::weak_ptr<AudioStream> weak = std::dynamic_pointer_cast<AudioStream>(shared_from_this());
    thread_pool_->scheduleAfter(delay , [weak] {
        if (auto self = weak.lock(); self && self -> IsRunning()) {
            self -> GetLastAudioFrame();
            self -> scheduleNext();
        }
    }
    );
}

// bool api::infra::VideoStream::SetFrameRate(int fps) {
// }

void api::infra::DataChannel::SetupCallbacks(std::function<void(const std::vector<char> &, bool)> onMessage,
                                             std::function<void()> onOpen, std::function<void()> onClose) {
    if (!m_channel) return;

    m_channel->onOpen([onOpen = std::move(onOpen)]() {
        LOG_INFO("DataChannel opened");
        if (onOpen) onOpen();
    });
    m_channel->onClosed([onClose = std::move(onClose)]() {
        LOG_INFO("DataChannel closed");
        if (onClose) onClose();
    });
    m_channel->onMessage([onMessage = std::move(onMessage)](rtc::message_variant data) {
        std::vector<char> message;
        bool isBinary = false;
        if (std::holds_alternative<std::string>(data)) {
            const auto& text = std::get<std::string>(data);
            message.assign(text.begin(), text.end());
        } else {
            const auto& bin = std::get<rtc::binary>(data);
            message.assign(reinterpret_cast<const char*>(bin.data()),
                           reinterpret_cast<const char*>(bin.data()) + bin.size());
            isBinary = true;
        }
        if (onMessage) onMessage(message, isBinary);
    });
}

bool api::infra::DataChannel::SendText(const std::string &text) {
    return m_channel -> send(text);
}

bool api::infra::DataChannel::SendBinary(const void *data, size_t size) {
    return m_channel -> send(rtc::binary(static_cast<const std::byte*>(data), static_cast<const std::byte*>(data) + size));
}

bool api::infra::DataChannel::IsOpen() const {
    return m_channel -> isOpen();
}
