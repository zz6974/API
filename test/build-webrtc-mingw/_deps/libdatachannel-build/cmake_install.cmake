# Install script for directory: D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/Program Files (x86)/api_webrtc_test")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "D:/qt/Tools/mingw1310_64/bin/objdump.exe")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/rtc" TYPE FILE FILES
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/candidate.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/channel.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/configuration.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/datachannel.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/description.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/mediahandler.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtcpreceivingsession.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/common.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/global.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/message.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/frameinfo.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/peerconnection.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/reliability.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtc.h"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtc.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtp.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/track.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/websocket.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/websocketserver.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtppacketizationconfig.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtcpsrreporter.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtppacketizer.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtpdepacketizer.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/h264rtppacketizer.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/h264rtpdepacketizer.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/nalunit.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/h265rtppacketizer.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/h265nalunit.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/av1rtppacketizer.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rtcpnackresponder.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/utils.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/plihandler.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/pacinghandler.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/rembhandler.hpp"
    "D:/Project/CPP_Porject/API/API/Enviroment/libdatachannel/include/rtc/version.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/LibDataChannel" TYPE FILE FILES
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/LibDataChannelConfig.cmake"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/LibDataChannelConfigVersion.cmake"
    )
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.

endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/_deps/libdatachannel-build/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
