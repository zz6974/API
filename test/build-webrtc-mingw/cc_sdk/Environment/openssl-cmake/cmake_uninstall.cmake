IF(NOT EXISTS "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/install_manifest.txt")
  MESSAGE(FATAL_ERROR "Cannot find install manifest:
\"D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/install_manifest.txt\"")
ENDIF(NOT EXISTS "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/install_manifest.txt")

FILE(READ "D:/Project/CPP_Porject/API/API/test/build-webrtc-mingw/cc_sdk/Environment/openssl-cmake/install_manifest.txt" files)
STRING(REGEX REPLACE "\n" ";" files "${files}")
FOREACH(file ${files})
  MESSAGE(STATUS "Uninstalling \"$ENV{DESTDIR}${file}\"")
  IF(EXISTS "$ENV{DESTDIR}${file}")
    EXEC_PROGRAM(
      "D:/python/Lib/site-packages/cmake/data/bin/cmake.exe" ARGS "-E remove \"$ENV{DESTDIR}${file}\""
      OUTPUT_VARIABLE rm_out
      RETURN_VALUE rm_retval
      )
    IF(NOT "${rm_retval}" STREQUAL 0)
      MESSAGE(FATAL_ERROR "Problem when removing \"$ENV{DESTDIR}${file}\"")
    ENDIF(NOT "${rm_retval}" STREQUAL 0)
  ELSE(EXISTS "$ENV{DESTDIR}${file}")
    MESSAGE(STATUS "File \"$ENV{DESTDIR}${file}\" does not exist.")
  ENDIF(EXISTS "$ENV{DESTDIR}${file}")
ENDFOREACH(file)
