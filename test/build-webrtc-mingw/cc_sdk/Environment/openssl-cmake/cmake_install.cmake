# Install script for directory: D:/Project/CPP_Porject/API/API/CC_SDK/Environment/openssl-cmake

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

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/crypto/cmake_install.cmake")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/ssl/cmake_install.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/openssl" TYPE FILE FILES
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/__DECC_INCLUDE_EPILOGUE.H"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/__DECC_INCLUDE_PROLOGUE.H"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/aes.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/applink.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/asn1.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/asn1err.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/asn1t.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/async.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/asyncerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/bio.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/bioerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/blowfish.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/bn.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/bnerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/buffer.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/buffererr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/camellia.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/cast.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/cmac.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/cms.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/cmserr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/comp.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/comperr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/conf.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/conf_api.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/conferr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/crypto.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/cryptoerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ct.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/cterr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/des.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/dh.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/dherr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/dsa.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/dsaerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/dtls1.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/e_os2.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ebcdic.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ec.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ecdh.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ecdsa.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ecerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/engine.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/engineerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/err.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/evp.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/evperr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/hmac.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/idea.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/kdf.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/kdferr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/lhash.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/md2.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/md4.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/md5.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/mdc2.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/modes.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/obj_mac.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/objects.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/objectserr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ocsp.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ocsperr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/opensslconf.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/opensslv.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ossl_typ.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pem.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pem2.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pemerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pkcs12.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pkcs12err.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pkcs7.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/pkcs7err.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rand.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rand_drbg.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/randerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rc2.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rc4.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rc5.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ripemd.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rsa.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/rsaerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/safestack.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/seed.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/sha.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/srp.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/srtp.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ssl.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ssl2.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ssl3.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/sslerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/stack.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/store.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/storeerr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/symhacks.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/tls1.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ts.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/tserr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/txt_db.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/ui.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/uierr.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/whrlpool.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/x509.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/x509_vfy.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/x509err.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/x509v3.h"
    "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/include/openssl/x509v3err.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/openssl" TYPE FILE FILES
    "D:/Project/CPP_Porject/API/API/CC_SDK/Environment/openssl-cmake/FAQ"
    "D:/Project/CPP_Porject/API/API/CC_SDK/Environment/openssl-cmake/LICENSE"
    "D:/Project/CPP_Porject/API/API/CC_SDK/Environment/openssl-cmake/README"
    "D:/Project/CPP_Porject/API/API/CC_SDK/Environment/openssl-cmake/README.ENGINE"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share" TYPE DIRECTORY FILES "D:/Project/CPP_Porject/API/API/CC_SDK/Environment/openssl-cmake/doc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/openssl.pc")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
