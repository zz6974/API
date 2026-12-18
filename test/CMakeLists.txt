# ============================================================
# WebRTC 信令闭环测试 —— 独立构建工程
#
# 不修改主项目任何源代码。在 test 目录下独立配置与构建：
#   cd test
#   cmake -S . -B build-webrtc
#   cmake --build build-webrtc --target api_test_webrtc
#   ctest --test-dir build-webrtc --output-on-failure
# ============================================================
cmake_minimum_required(VERSION 4.2)
project(api_webrtc_test)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- 复用主项目的 CC_SDK（提供 CC_API / openssl 等 target）----
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../CC_SDK ${CMAKE_BINARY_DIR}/cc_sdk)

# ---- 复用主项目的 libdatachannel 源码（依赖 ssl/crypto 由 CC_SDK 提供）----
include(FetchContent)
set(NO_EXAMPLES ON CACHE BOOL "" FORCE)
set(NO_TESTS    ON CACHE BOOL "" FORCE)
set(NO_MEDIA    OFF CACHE BOOL "" FORCE)    # 启用媒体：H264/Opus 打包依赖
set(ENABLE_OPENSSL OFF CACHE BOOL "" FORCE) # libsrtp 用内置 cipher
# libsrtp 默认把警告当错误，MinGW 下 ntohl() 与 %08x 的格式警告会升级为编译错误
set(ENABLE_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(libdatachannel
    SOURCE_DIR     ${CMAKE_CURRENT_SOURCE_DIR}/../Enviroment/libdatachannel
    DOWNLOAD_COMMAND "")
FetchContent_MakeAvailable(libdatachannel)

set(API_INC_DIR  ${CMAKE_CURRENT_SOURCE_DIR}/../include)
set(NLOHMANN_INC ${CMAKE_CURRENT_SOURCE_DIR}/../CC_SDK/Environment/mirrors_nlohmann_json/include)

enable_testing()

# ---- 测试目标：直接编译被测的 3 个源文件，不动主项目构建 ----
add_executable(api_test_webrtc
    test_WebRTCSessionManager.cpp
    ../src/api/infra/net/WebRTC.cpp
    ../src/api/infra/net/WebRTCSessionManager.cpp
    ../src/api/infra/net/WebrtcSession.cpp
)
target_include_directories(api_test_webrtc PRIVATE
    ${API_INC_DIR}
    ${CC_API_INC}
    ${NLOHMANN_INC}
)
target_link_libraries(api_test_webrtc PRIVATE CC_API datachannel-static)

add_test(NAME webrtc_signaling COMMAND api_test_webrtc)
