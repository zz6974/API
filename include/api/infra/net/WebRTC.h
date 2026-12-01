#ifndef API_WEBRTC_H
#define API_WEBRTC_H

#include "rtc/rtc.hpp"
#include "mutex"
#include <functional>
#include <memory>
#include "CCWebSocket.h"
#include "basic/CCByteArray.h"
#include "TL/Queue.h"
#ifdef _WIN32
#include <windows.h>
#endif

//构建信令服务器，完成音视频track通道的实现、以及datachannel通道的实现
namespace api::infra {
    class VideoStream;
    class AudioStream;
    class DataChannel;

    class RTCBind {
        using OnOpenFunc     = std::function<void()>;
        using OnCloseFunc    = std::function<void()>;
        using OnMessageFunc  = std::function<void(const std::string&, bool isBinary)>;
        using OnStateFunc    = std::function<void(int state)>;
        using OnSignalFunc   = std::function<void(const std::string&)>;  // SDP / 候选出口
        using OnErrorFunc    = std::function<void(const std::string&)>;

        OnOpenFunc m_onOpen;
        OnCloseFunc m_onClose;
        OnMessageFunc m_onMessage;
        OnStateFunc m_onState;
        OnSignalFunc m_onLocalDescription;
        OnSignalFunc m_onLocalCandidate;
        OnErrorFunc m_onError;
    };
    class WebRTCServer {
    public:

        WebRTCServer(bool Running = false) : m_Running(Running) {}
        virtual ~WebRTCServer() = default;
        void Run();
        void Stop();
        void start();

        std::shared_ptr<rtc::PeerConnection> onPeerchannel();
        bool InitWebSocket(std::string &ip , int port);
        void SetRemoteDescription(const std::string& sdp);
        void AddRemoteCandidate(const std::string& candidate);

        //信令发送函数
        bool SendSignal(const std::string& json);
        bool SendText(const std::string &text);
        bool SendBinary(const void *data, size_t size);

        //激活通道
        bool SetupDatachannel();
        bool SetupPeerConnection();

        void HandleMessage(const std::string &message, bool isBinary);
    protected:
        std::shared_ptr<rtc::PeerConnection> m_pc;

    private:
        std::shared_ptr<rtc::DataChannel> m_dc;

        rtc::Description::Type m_Type;
        std::atomic<bool> m_Running;
        CTL::WebSocketServer web_server;
        CTL::WSBind m_bind;
        std::thread m_thread;
        SOCKET m_ClientId;

    };
    class MediaStream {
    public:
        explicit MediaStream(const std::shared_ptr<rtc::Track> &track)
            : m_track(track) {}
        virtual ~MediaStream() = default;

        void close(); //关闭流
        void start(); //开始流
        //暂停流
        void pause();
        // 恢复流
        void resume();

        std::shared_ptr<rtc::Track> GetTrack(){return m_track; };

        /// 发送编码帧(内部检查通道打开/暂停状态)
        bool send(const rtc::binary& data);

        std::string GetStreamInfo();

        [[nodiscard]] bool IsOpen() const;
        [[nodiscard]] bool IsPaused() const;
    protected:
        std::shared_ptr<rtc::Track> m_track;      ///< rtc 媒体通道句柄(供派生类做通道操作)
    private:
        std::atomic<bool> m_started{false};    ///< 启动标志
        std::atomic<bool> m_paused{false};     ///< 暂停标志
    };

    class VideoStream : public MediaStream {
    public:
        explicit VideoStream(const std::shared_ptr<rtc::Track> &track)
            : MediaStream(track) {}

        /// 通道操作收进流内部:挂载 H264 RTP 打包器
        void SetupPacketizer(uint32_t ssrc, const std::string &cname, uint8_t payloadType) {
            auto rtpConfig = std::make_shared<rtc::RtpPacketizationConfig>(
                ssrc, cname, payloadType, rtc::H264RtpPacketizer::defaultClockRate);
            m_track->setMediaHandler(std::make_shared<rtc::H264RtpPacketizer>(
                rtc::NalUnit::Separator::Length, rtpConfig));
        }

        bool requestKeyframe() { return m_track ? m_track->requestKeyframe() : false; }

    private:
        rtc::Description::Video video;
    };

    class AudioStream : public MediaStream {
    public:
        explicit AudioStream(const std::shared_ptr<rtc::Track> &track)
            : MediaStream(track) {}

        /// 通道操作收进流内部:挂载 Opus RTP 打包器
        void SetupPacketizer(uint32_t ssrc, const std::string &cname, uint8_t payloadType) {
            auto rtpConfig = std::make_shared<rtc::RtpPacketizationConfig>(
                ssrc, cname, payloadType, rtc::OpusRtpPacketizer::defaultClockRate);
            m_track->setMediaHandler(std::make_shared<rtc::OpusRtpPacketizer>(rtpConfig));
        }

        void SetupReceiver(CTL::Queue<CTL::ByteArray>& queue) {
            m_track->onFrame([&queue](rtc::binary data, rtc::FrameInfo /*info*/) {
                queue.Add(CTL::ByteArray(data.data(), data.size()));
            });
        }
    private:
        rtc::Description::Audio audio;
    };

    class WebRTCClient {
    };

}
#endif //API_WEBRTC_H
