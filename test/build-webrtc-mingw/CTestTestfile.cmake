# CMake generated Testfile for 
# Source directory: D:/Project/CPP_Porject/API/API/test
# Build directory: D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[webrtc_signaling]=] "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/api_test_webrtc.exe")
set_tests_properties([=[webrtc_signaling]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/Project/CPP_Porject/API/API/test/CMakeLists.txt;51;add_test;D:/Project/CPP_Porject/API/API/test/CMakeLists.txt;0;")
subdirs("cc_sdk")
subdirs("_deps/libdatachannel-build")
