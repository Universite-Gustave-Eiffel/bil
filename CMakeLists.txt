cmake_minimum_required(VERSION 3.16)

# disable in-source builds
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
  message(FATAL_ERROR "In-source build detected!")
endif()

# if CMAKE_BUILD_TYPE is specified use it; otherwise set the default
# build type to "Release" prior to calling project().
if(NOT CMAKE_BUILD_TYPE)
#  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Choose build type")
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose build type" FORCE)
endif()


# set the project name
# Fortran is optional (only src/Libraries/hsl.f needs it): it is enabled
# below when a Fortran compiler is available. This matters on macOS and
# Windows where no Fortran compiler is installed by default.
project(bil LANGUAGES C CXX)

include(CheckLanguage)
check_language(Fortran)
if(CMAKE_Fortran_COMPILER)
  enable_language(Fortran)
endif()


# Supported toolchains
# --------------------
# Bil is written in a C style compiled as C++ and relies on GCC's -fpermissive.
# Use GCC (Linux, macOS via Homebrew, MinGW-w64/MSYS2 on Windows) or Clang.
# The Microsoft compiler (cl, clang-cl) is not supported.
if(MSVC)
  message(FATAL_ERROR
    "The Microsoft compiler is not supported. On Windows please use MinGW-w64 "
    "(e.g. MSYS2 UCRT64 or CLANG64) with the Ninja or 'MinGW Makefiles' generator.")
endif()

# Windows-like platforms: shared libraries are DLLs, which are located through
# the PATH or the directory of the executable (no RPATH).
if(WIN32 OR CYGWIN OR MSYS)
  set(BIL_WINDOWS TRUE)
else()
  set(BIL_WINDOWS FALSE)
endif()


# Add the CMake directory for custon CMake modules
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/cmake")


# Bil full path
# -------------
set(BIL_PATH ${CMAKE_CURRENT_SOURCE_DIR})


# Bil informations
# ----------------
include(SetBilInfos)


# Directories of Bil
# ------------------
set(BIL_LIBDIR     ${BIL_PATH}/lib)
set(BIL_BINDIR     ${BIL_PATH}/bin)
set(BIL_SRCDIR     ${BIL_PATH}/src)
set(BIL_INCLUDEDIR ${BIL_PATH}/include)

# Where the shared libraries are written in the build tree.
# On Windows the DLLs must sit next to the executable (bin), the import
# libraries go to lib.
if(BIL_WINDOWS)
  set(BIL_DLLDIR ${BIL_BINDIR})
else()
  set(BIL_DLLDIR ${BIL_LIBDIR})
endif()


# Installation directories
# ------------------------
include(GNUInstallDirs)
set(BIL_INSTALL_FULL_LIBDIR     ${CMAKE_INSTALL_FULL_LIBDIR})
set(BIL_INSTALL_FULL_BINDIR     ${CMAKE_INSTALL_FULL_BINDIR})
set(BIL_INSTALL_FULL_MAN1DIR    ${CMAKE_INSTALL_FULL_MANDIR}/man1)
set(BIL_INSTALL_FULL_DOCDIR     ${CMAKE_INSTALL_FULL_DOCDIR})
set(BIL_INSTALL_FULL_INFODIR    ${CMAKE_INSTALL_FULL_INFODIR})
set(BIL_INSTALL_FULL_INCLUDEDIR ${CMAKE_INSTALL_FULL_INCLUDEDIR}/bil)

# Where the shared libraries are installed (DLLs go with the executables)
if(BIL_WINDOWS)
  set(BIL_INSTALL_FULL_DLLDIR ${BIL_INSTALL_FULL_BINDIR})
else()
  set(BIL_INSTALL_FULL_DLLDIR ${BIL_INSTALL_FULL_LIBDIR})
endif()


# Library of Bil
# ----------------
set(BIL_LIB bil-${BIL_VERSION}-${CMAKE_BUILD_TYPE})


# Bil executable
# --------------
# The name of the target. The file is named ${BIL_LIB}.exe on every platform
# (see src/CMakeLists.txt).
set(BIL_EXE ${BIL_LIB}.exe)



# the executable and the library
add_subdirectory(src)

# the documentations
add_subdirectory(doc)

# the wrappers
add_subdirectory(jlwrap)



# Custom targets
# --------------


# Target rules for memcheck through valgrind (Linux, and macOS Intel).
# To pass the variable "foo" to make, use the command-line: make memcheck arg="foo"
find_program(VALGRIND valgrind)
if(VALGRIND)
  add_custom_target(memcheck
    COMMAND ${VALGRIND} --tool=memcheck --leak-check=full --read-var-info=yes ${BIL_EXE} ${arg}
  )
endif()


# Redirect stdout and stderr to bil.log
add_custom_target(tolog
  #COMMAND make > bil.log 2>&1
  COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} > bil.log 2>&1
)


# Epilogue
message("")
message("Bil has been configured for the OS: " ${BIL_OS})
message("with the following options: " ${BIL_CONFIG_OPTIONS})
message("")
message("C compiler:    ${CMAKE_C_COMPILER}")
message("C++ compiler:  ${CMAKE_CXX_COMPILER}")
if(CMAKE_Fortran_COMPILER)
  message("Fortran compiler:    ${CMAKE_Fortran_COMPILER}")
else()
  message("Fortran compiler:    none (Fortran sources are skipped)")
endif()
message("C compiler flags:    ${CMAKE_C_FLAGS}")
message("C++ compiler flags:  ${CMAKE_CXX_FLAGS}")
message("Fortran compiler flags:  ${CMAKE_Fortran_FLAGS}")
if(CMAKE_BUILD_TYPE)
  message("Build type:  ${CMAKE_BUILD_TYPE}")
endif()
if(CMAKE_BUILD_PARALLEL_LEVEL)
  message("Build parallel level:  ${CMAKE_BUILD_PARALLEL_LEVEL}")
endif()
message("Install prefix:  ${CMAKE_INSTALL_PREFIX}")
message("")
if(BIL_WINDOWS)
  message("Run 'cmake-gui ${CMAKE_CURRENT_SOURCE_DIR}' to fine-tune the configuration.")
else()
  message("Run 'ccmake ${CMAKE_CURRENT_SOURCE_DIR}' to fine-tune the configuration.")
endif()
message("")
