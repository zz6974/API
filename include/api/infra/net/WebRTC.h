#ifndef API_WEBRTC_H
#define API_WEBRTC_H

#include "rtc/rtc.hpp"
#include "mutex"
#include <functional>
#include <memory>
#include <utility>
#include "CCWebSocket.h"
#include "basic/CCByteArray.h"
#include "api/app/port/IQueue.h"
#include "api/app/port/IThreadPool.h"
#include "api/common/Result.h"
#ifdef _WIN32
#include <windows.h>
#endif

//ssrc: track的唯一标识符
//mid 是 SDP 中媒体行（m-line）的标识符（Media ID）
//SCTP：负责数据通道的传输，提供可靠的、有序的、双向的、流控制、拥塞控制和多路复用。
//RTP：负责媒体数据封装，包含序列号、时间戳、Payload Type、SSRC 等信息。
// RTCP：负责反馈媒体传输状态，例如丢包率、抖动等。
// NACK：请求重传丢失的数据包。
// RTX：用于实现 RTP 数据包重传的机制。
// SRTP：对 RTP 数据进行加密和完整性保护

//构建信令服务器，完成音视频track通道的实现、以及datachannel通道的实现
namespace api::infra {
    class VideoStream;
    class AudioStream;
    class DataChannel;

    //传输层
    class WebSocketTransport {
    public:
        using onSignalFunc = std::function<void(SOCKET clientId,std::string type, const std::string& json)>;
        using onCloseFunc = std::function<void(SOCKET clientId)>;
        using onOpenFunc = std::function<void(SOCKET clientId)>;
        bool init(const std::string& ip, int port);
        void Run();
        void Stop();
        bool SendSignal(SOCKET clientId , const std::string& json);

        void SetOnSignal(onSignalFunc func);
        void SetOnClose(onCloseFunc func);
        void SetOnOpen(onOpenFunc func);
    private:
        CTL::WebSocketServer m_webSocket;
        CTL::WSBind m_bind;
        std::thread m_thread;
        std::atomic<bool> m_running{false};

        onCloseFunc m_onClose;
        onOpenFunc m_onOpen;
        onSignalFunc m_onSignal;
    };

    class WebRTCConnection {
    public:
        using onSignalFunc    = std::function<void(const std::string& json)>;
        using onMessageFunc   = std::function<void(const std::vector<char>& message, bool isBinary)>;
        using onConnectedFunc = std::function<void()>;
        using onClosedFunc    = std::function<void()>;

        WebRTCConnection() = default;
        ~WebRTCConnection();

        /// 注入共享任务调度器:音视频流共用同一个线程池
        void SetThreadPool(std::shared_ptr<app::IThreadPool> threadPool) {
            m_threadPool = std::move(threadPool);
        }

        bool SetupPeerConnect();
        bool SetupVideoTrack(uint32_t ssrc);
        bool SetupAudioTrack(uint32_t ssrc);
        bool SetupDataChannel(const std::string &label);

        void SendText(const std::string& text);
        void SendBinary(const void* data , size_t size);
        void SetRemoteDescription(const std::string& sdp, rtc::Description::Type type);
        void SetLocalDescription(rtc::Description::Type type);
        void AddRemoteCandidate(const std::string& candidate, const std::string& mid = "");

        [[nodiscard]] bool IsDataChannelOpen() const;
        [[nodiscard]] bool IsOpen() const;

        std::shared_ptr<VideoStream> Video() { return m_videoStream; }
        std::shared_ptr<AudioStream> Audio() { return m_audioStream; }
        std::shared_ptr<DataChannel> DataChannelHandle() { return m_dataChannel; }
        void SetOnSignal(onSignalFunc func);
        void SetOnMessage(onMessageFunc func);
        void SetOnConnected(onConnectedFunc func);
        void SetOnClosed(onClosedFunc func);

        void Close();
    private:
        std::shared_ptr<rtc::PeerConnection> m_peerConnection;
        std::shared_ptr<DataChannel> m_dataChannel;
        std::shared_ptr<VideoStream> m_videoStream;
        std::shared_ptr<AudioStream> m_audioStream;
        std::shared_ptr<app::IThreadPool> m_threadPool;   ///< 音视频共享的任务调度器
        std::atomic<bool> m_running{false};

        //承接住传输层的数据
        onSignalFunc m_onSignal;
        onMessageFunc m_onMessage;
        onConnectedFunc m_onConnected;
        onClosedFunc m_onClosed;
    };

    class MediaStream : public std::enable_shared_from_this<MediaStream> {
    public:
        explicit MediaStream(const std::shared_ptr<rtc::Track> &track , std::shared_ptr<app::IThreadPool> thread_pool)
            : m_track(track) , thread_pool_(std::move(thread_pool)) {}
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
        virtual void scheduleNext() = 0;

        [[nodiscard]] bool IsOpen() const;
        [[nodiscard]] bool IsPaused() const;
        [[nodiscard]] bool IsRunning() const { return m_started; }
    protected:
        std::shared_ptr<rtc::Track> m_track;      ///< rtc 媒体通道句柄(供派生类做通道操作)
        std::shared_ptr<app::IThreadPool> thread_pool_;
    private:
        std::atomic<bool> m_started{false};    ///< 启动标志
        std::atomic<bool> m_paused{false};     ///< 暂停标志
        std::thread m_thread;
        std::condition_variable m_condition;
        std::mutex m_mutex;
    };

    class VideoStream : public MediaStream {
    public:
        explicit VideoStream(const std::shared_ptr<rtc::Track> &track , std::shared_ptr<app::IThreadPool> thread_pool)
            : MediaStream(track , std::move(thread_pool)) {}

        /// 通道操作收进流内部:挂载 H264 RTP 打包器
        void SetupPacketizer(uint32_t ssrc, const std::string &cname, uint8_t payloadType) {
            auto rtpConfig = std::make_shared<rtc::RtpPacketizationConfig>(
                ssrc, cname, payloadType, rtc::H264RtpPacketizer::defaultClockRate);
            m_track->setMediaHandler(std::make_shared<rtc::H264RtpPacketizer>(
                rtc::NalUnit::Separator::Length, rtpConfig));
        }
        common::Result<CTL::ByteArray> GetQueueVideoFrame();
        void GetLastVideoFrame();
        void scheduleNext() override;
        bool requestKeyframe() const { return m_track ? m_track->requestKeyframe() : false; }
        // bool SetFrameRate(int fps);
    private:
        rtc::Description::Video video;
        CTL::ByteArray video_binary;
        app::IQueue<CTL::ByteArray> video_queue;
        std::mutex video_mu;
        std::chrono::milliseconds V_interval;
        std::chrono::time_point<std::chrono::steady_clock> V_nextDue;
    };

    class AudioStream : public MediaStream {
    public:
        explicit AudioStream(const std::shared_ptr<rtc::Track> &track , std::shared_ptr<app::IThreadPool> thread_pool)
            : MediaStream(track , std::move(thread_pool)) {}

        /// 通道操作收进流内部:挂载 Opus RTP 打包器
        void SetupPacketizer(uint32_t ssrc, const std::string &cname, uint8_t payloadType) {
            auto rtpConfig = std::make_shared<rtc::RtpPacketizationConfig>(
                ssrc, cname, payloadType, rtc::OpusRtpPacketizer::defaultClockRate);
            m_track->setMediaHandler(std::make_shared<rtc::OpusRtpPacketizer>(rtpConfig));
        }
        /// 通道操作收进流内部:挂载 H264 RTP 打包器
        void SetupReceiver(CTL::Queue<CTL::ByteArray>& queue) {
            m_track->onFrame([&queue](rtc::binary data, rtc::FrameInfo /*info*/) {
                queue.Add(CTL::ByteArray(data.data(), data.size()));
            });
        }
        common::Result<CTL::ByteArray> GetQueueAudioFrame();
        void GetLastAudioFrame();
        void scheduleNext() override;
        bool PushFrame(const void* data, size_t size);
    private:
        rtc::Description::Audio audio;
        CTL::ByteArray binary;
        app::IQueue<CTL::ByteArray> audio_queue;
        std::mutex audio_mu;
        std::chrono::milliseconds A_interval{};
        std::chrono::time_point<std::chrono::steady_clock> A_nextDue;
    };

    class DataChannel {
    public:
        explicit DataChannel(std::shared_ptr<rtc::DataChannel> dc) {
            m_channel = std::move(dc);
        };

        void SetupCallbacks(std::function<void(const std::vector<char>&, bool)> onMessage,
                            std::function<void()> onOpen,
                            std::function<void()> onClose);
        bool SendText(const std::string& text);
        bool SendBinary(const void* data, size_t size);
        void close() const {return m_channel ->close();};
        [[nodiscard]] bool IsOpen() const;
        [[nodiscard]] bool IsClosed() const{ return m_channel ->isClosed(); };
    private:
        std::shared_ptr<rtc::DataChannel> m_channel;

    };

    //承担WebRTC客户端的信令处理、连接建立、数据传输
    class WebRTCClient {
    public:
    private:
    };

}
#endif //API_WEBRTC_H
