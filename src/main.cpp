#include "api/AppContext.h"
#include "api/common/Config.h"
#include "api/common/Logger.h"
#include <rtc/rtc.hpp>
#include <filesystem>

int main(int argc, char* argv[]) {
    system("chcp 65001");

    api::common::Logger::Instance().SetLevel(api::common::Logger::Level::kInfo);

    // 以可执行文件所在目录为基准找 config.json，不再依赖启动时的工作目录
    std::filesystem::path exeDir;
    try {
        exeDir = std::filesystem::canonical(argv[0]).parent_path();
    } catch (const std::filesystem::filesystem_error&) {
        exeDir = std::filesystem::current_path(); // 兜底：退回工作目录
    }
    auto configPath = (exeDir / "config.json").string();

    // 加载运行配置；失败时回退默认配置
    auto config = api::common::ServerConfig::LoadFromJson(configPath);
    if (config.IsFail()) {
        LOG_WARN("加载 %s 失败(%s)，使用默认配置",
                 configPath.c_str(), config.Message().c_str());
        config = api::common::Result<api::common::ServerConfig>::Ok(
            api::common::ServerConfig::Default());
    }

    api::AppContext app;
    if (!app.Init(config.Value())) {
        LOG_ERROR("应用初始化失败");
        return 1;
    }

    app.Run(); // 阻塞运行 HTTP 服务，进程结束前不返回
    return 0;
}
