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

    enum class SignalingState {
        Offering,    // 本端已发 Offer，等待 Answer
        Answering,   // 本端已发 Answer，等待连接
        Connected,   // 连接已建立，可以传输数据
        Closed       // 会话已关闭
    }; // 会话的状态

class WebRTCSession {
public:

    using SignalSender = std::function<void(const std::string&)>;
    /**
     * @param clientId   信令客户端 ID（SDK 回调里的 SOCKET）
     * @param videoSsrc / audioSsrc 由 Manager 分配，保证跨会话唯一
     * @param sender     信令出口：会话产生 SDP/候选时回调它，由 Manager 负责发 WS
     */
    WebRTCSession(SOCKET clientId, std::string SDP, std::optional<uint32_t> videoSsrc ,
                  std::optional<uint32_t> audioSsrc ,
                  SignalSender sender);

    ~WebRTCSession();
    void start();

    void markOffering();
    void markAnswering();
    void markConnected();
    void markClosed ();

    bool SendDataText(std::string &text);
    bool SendDataBinary(const std::vector<char>& data , size_t size);
    void SetDataChannel(std::function<void(const std::vector<char>&, bool)> onMessage);

    /// 协商完成：ICE/DTLS 连接已建立（等价于 GetSignalingState() == Connected）
    SignalingState GetSignalingState() ;
    void OnRemoteSdp(const std::string& sdp);
    void OnRemoteCandidate(const std::string& candidate, const std::string& mid);
    void Watch(std::shared_ptr<app::ICameraChannel> channel);
    void Close();
    SOCKET ClientId() const;
    bool IsOpen() const;

private:
    SOCKET clientId_;
    std::optional<uint32_t> videoSsrc_, audioSsrc_;
    SignalSender signalSender_;
    SignalingState state_;
    std::mutex mu_;

    std::shared_ptr<app::ICameraChannel> channel_;
    std::shared_ptr<WebRTCConnection> connection_;
    std::function<void(const std::vector<char>&, bool)> dataHandler_;
    std::thread streamThread_;
    std::atomic<bool> streaming_{false};
    std::atomic<bool> closed_{false};
};

} // namespace api::infra


#endif //API_WEBRTCSESSION_H

//// 传输层: 全局一个
// api::infra::WebSocketTransport transport;
// transport.Init(ip, port);
// transport.SetOnSignal([](SOCKET clientId, const std::string& type, const std::string& payload) {
//     // 信令到达: 查表建/找连接, 转发给对应 connection
// });
// transport.Run();
//
// // 连接层: 每浏览器一个
// auto conn = std::make_shared<api::infra::WebRTCConnection>();
// conn->SetupPeerConnection();
// conn->SetOnSignal([&transport, clientId](const std::string& json) {
//     transport.SendSignal(clientId, json);          // 本地 SDP/候选写回 WS
// });
// conn->SetOnMessage([](const std::vector<char>& msg, bool isBinary) {
//     // ★ datachannel 业务代码写这里: 解析指令、调用例、SendText 回传
// });
// conn->SetupVideoTrack(videoSsrc);
// conn->SetupAudioTrack(audioSsrc);
// conn->SetupDataChannel();
