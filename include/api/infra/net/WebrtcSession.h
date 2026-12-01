#ifndef API_WEBRTCSESSION_H
#define API_WEBRTCSESSION_H
#include <functional>
#include <memory>
#include <string>
#include <thread>

#include "WebRTC.h"
#include "api/app/port/ICameraChannel.h"
#include "rtc/peerconnection.hpp"

namespace api::infra {
class WebRTCSession {
public:
    using SignalSender = std::function<void(const std::string&)>;

    /**
     * @param clientId   信令客户端 ID（SDK 回调里的 SOCKET）
     * @param videoSsrc / audioSsrc 由 Manager 分配，保证跨会话唯一
     * @param sender     信令出口：会话产生 SDP/候选时回调它，由 Manager 负责发 WS
     */
    WebRTCSession(SOCKET clientId, std::string SDP,
                  SignalSender sender);
    ~WebRTCSession();

    void start();

    void OnRemoteSdp(const std::string& sdp);
    void OnRemoteCandidate(const std::string& candidate, const std::string& mid);
    void Watch(std::shared_ptr<app::ICameraChannel> channel);
    void Close();
    SOCKET ClientId() const;
    bool IsOpen() const;

private:
    bool SetupPeerConnection();
    bool SetupDataChannel();
    bool SetupVideoTrack();
    bool SetupAudioTrack();

    int Frame(int _cpp_par_);

    void VideoLoop();
    void AudioLoop();

    SOCKET clientId_;
    uint32_t videoSsrc_, audioSsrc_;
    SignalSender signalSender_;

    std::shared_ptr<rtc::PeerConnection> pc_;
    std::shared_ptr<rtc::DataChannel> dc_;
    int TrackType; //   1: video, 2: audio
    std::shared_ptr<VideoStream> video_;
    std::shared_ptr<AudioStream> audio_;

    void Frame(std::vector<byte> data, rtc::FrameInfo info);

    std::shared_ptr<app::ICameraChannel> channel_;
    std::thread streamThread_;
    std::atomic<bool> streaming_{false};
    std::atomic<bool> closed_{false};
    CTL::Queue<CTL::ByteArray> frameQueue_;
    CTL::Queue<CTL::ByteArray> audioQueue_;
};

} // namespace api::infra


#endif //API_WEBRTCSESSION_H
