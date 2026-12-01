# Compiler flags
# --------------
include(SetCompilerFlags)


# Options (disabled by default)
# -----------------------------
option(ENABLE_OPENMP   "Enable OpenMP parallelization"    OFF)
option(ENABLE_PTHREAD  "Enable Pthreads parallelization"  OFF)
option(ENABLE_MPI      "Enable MPI parallelization"       OFF)
option(ENABLE_AUTODIFF "Enable autodiff interface"        OFF)
option(ENABLE_FLTK     "Enable FLTK for GUI"              OFF)
option(ENABLE_PETSC    "Enable PETSc linear solvers"      OFF)
option(ENABLE_BLAS     "Enable BLAS for linear algebra"   OFF)
option(ENABLE_LAPACK   "Enable Lapack for linear algebra" OFF)
option(ENABLE_EIGEN    "Enable Eigen for linear algebra"  OFF)
option(ENABLE_SUPERLU  "Enable SuperLU solver"            OFF)
include(EnableBilOptions)


# Extra-libraries (alternatives to options)
# -----------------------------------------
include(SetExtralibs)
set_extralibs(BIL_EXTRALIBS BILEXTRALIBS_INSTALL_RPATH)


# External-libraries (enabling options)
# -------------------------------------

unset(BIL_EXTERNLIBS)
unset(BIL_EXTERNINCS)
if(ENABLE_OPENMP)
  find_package(OpenMP)
  if(OpenMP_FOUND)
    Message(STATUS "Compiler supports OpenMP.")
    set(HAVE_OPENMP TRUE)
    #target_link_libraries(${BIL_EXE} OpenMP::OpenMP_C)
    list(APPEND BIL_EXTERNLIBS OpenMP::OpenMP_C)
    # the sources are compiled as C++
    if(TARGET OpenMP::OpenMP_CXX)
      list(APPEND BIL_EXTERNLIBS OpenMP::OpenMP_CXX)
    endif()
  else()
    Message(STATUS "Compiler doesn't support OpenMP.")
    if(APPLE)
      Message(STATUS "On macOS, Apple Clang has no OpenMP: install libomp (brew install libomp) "
                     "and configure with -DOpenMP_ROOT=$(brew --prefix libomp), or use GCC.")
    endif()
  endif()
endif()


if(ENABLE_PTHREAD)
  find_package(Threads)
  if(Threads_FOUND)
    Message(STATUS "Compiler supports Pthread.")
    set(HAVE_PTHREAD TRUE)
    #target_link_libraries(${BIL_EXE} Threads::Threads)
    list(APPEND BIL_EXTERNLIBS Threads::Threads)
  else()
    Message(STATUS "Compiler doesn't support Pthread.")
  endif()
endif()


if(ENABLE_MPI)
  find_package(MPI)
  if(MPI_FOUND)
    Message(STATUS "Compiler supports MPI.")
    set(HAVE_MPI TRUE)
    #target_link_libraries(${BIL_EXE} MPI::MPI_CXX)
    list(APPEND BIL_EXTERNLIBS MPI::MPI_CXX)
  else()
    Message(STATUS "Compiler doesn't support MPI.")
  endif()
else()
  string(FIND "${BIL_EXTRALIBS}" "dist" dist)
  string(FIND "${BIL_EXTRALIBS}" "libpetsc" libpetsc)
  if(${dist} GREATER -1 OR ${libpetsc} GREATER -1)
    Message(FATAL_ERROR "Please enable MPI.")
  endif()
endif()


if(ENABLE_AUTODIFF)
  UNSET(AUTODIFF_PATH CACHE)
  find_path(AUTODIFF_PATH forward/real.hpp PATHS ${CMAKE_INSTALL_FULL_INCLUDEDIR}/autodiff)
  if(AUTODIFF_PATH)
    Message(STATUS "Compiler supports autodiff.")
    set(HAVE_AUTODIFF TRUE)
  else()
    Message(FATAL ERROR "Compiler doesn't support autodiff.")
    Message("Execute the following steps (assuming you are in the root of the source code)")
    Message("cd src/Libraries/autodiff/ForTheRecord/autodiff-main")
    Message("mkdir .build && cd .build")
    Message("cmake ..")
    Message("sudo make install")
  endif()
  
  find_package(Eigen3 REQUIRED)
  if(Eigen3_FOUND)
    Message(STATUS "Compiler supports Eigen3.")
  else()
    Message(FATAL ERROR "Compiler doesn't support Eigen3.")
  endif()
endif()


if(ENABLE_FLTK)
  # first, try to use fltk-config for fltk >= 1.3 (FindFLTK is buggy on Unix,
  # where e.g. xft and xinerama options are not dealt with)
  # (fltk-config is a shell script: not usable from CMake on native Windows)
  if(NOT WIN32)
    find_program(FLTK_CONFIG_SCRIPT fltk-config)
  endif()
  if(FLTK_CONFIG_SCRIPT)
    execute_process(COMMAND ${FLTK_CONFIG_SCRIPT} --api-version
                    OUTPUT_VARIABLE FLTK_VERSION)
    string(STRIP "${FLTK_VERSION}" FLTK_VERSION)
    if(FLTK_VERSION VERSION_GREATER_EQUAL "1.3.0")
      #add_subdirectory(src/fltk)
      #set_config_option(HAVE_FLTK "Fltk")
      set(HAVE_FLTK TRUE)
      message(STATUS "Using fltk-config script for Fltk " ${FLTK_VERSION})
      execute_process(COMMAND ${FLTK_CONFIG_SCRIPT} --use-gl --use-images --includedir
                      OUTPUT_VARIABLE FLTK_INCLUDE_DIR)
      string(STRIP ${FLTK_INCLUDE_DIR} FLTK_INCLUDE_DIR)
      list(APPEND EXTERNAL_INCLUDES ${FLTK_INCLUDE_DIR})
      execute_process(COMMAND ${FLTK_CONFIG_SCRIPT} --use-gl --use-images --ldflags
                      OUTPUT_VARIABLE FLTK_LIBRARIES)
      string(STRIP ${FLTK_LIBRARIES} FLTK_LIBRARIES)
    endif()
  else()
  # then try the built-in FindFLTK module
    message(STATUS "The fltk-config script for Fltk is not found")
    #set(FLTK_SKIP_FORMS TRUE)
    #set(FLTK_SKIP_FLUID TRUE)
    find_package(FLTK)
    if(FLTK_FOUND)
      Message(STATUS "Compiler supports FLTK.")
      #add_subdirectory(src/fltk)
      #set_config_option(HAVE_FLTK "Fltk")
      set(HAVE_FLTK TRUE)
      #list(APPEND EXTERNAL_INCLUDES ${FLTK_INCLUDE_DIR})
    endif()
  endif()
  # workaround for Fedora/Suse messing up fltk-config (see issue #417)
  if(CMAKE_SYSTEM_NAME MATCHES "Linux")
    string(REGEX MATCH "X11" FLTK_X11 "${FLTK_LIBRARIES}")
    if(NOT FLTK_X11)
      Message(STATUS "The library FLTK_X11 is not found")
      find_package(X11)
      if(X11_FOUND)
        Message(STATUS "Compiler supports X11.")
        #list(APPEND EXTERNAL_INCLUDES ${X11_INCLUDE_DIR})
        #list(APPEND EXTERNAL_LIBRARIES ${X11_LIBRARIES})
      endif()
    endif()
  endif()
endif()


if(ENABLE_PETSC)
  # new-style PETSc installations (in standard system directories)
  find_library(PETSC_LIBS petsc)
  find_path(PETSC_INC "petsc.h" PATH_SUFFIXES include/petsc)
  if(PETSC_LIBS AND PETSC_INC)
    Message(STATUS "Compiler supports PETSC.")
    set(HAVE_PETSC TRUE)
    #target_link_libraries(${BIL_EXE} ${PETSC_LIBS})
    list(APPEND BIL_EXTERNLIBS ${PETSC_LIBS})
    list(APPEND BIL_EXTERNINCS ${PETSC_INC})
    #list(APPEND EXTERNAL_LIBRARIES ${PETSC_LIBS})
    #list(APPEND EXTERNAL_INCLUDES ${PETSC_INC})
  else()
    Message(STATUS "Compiler doesn't support PETSC.")
  endif()
  if(NOT HAVE_MPI)
    Message(FATAL_ERROR "PETSC needs MPI, please enable MPI.")
  endif()
endif()



if(ENABLE_BLAS)
  # use the standard cmake tests (they work with C only; on macOS the
  # Accelerate framework is found, on Windows use e.g. mingw-w64-openblas)
  find_package(BLAS)
  if(BLAS_FOUND)
    Message(STATUS "Compiler supports Blas.")
    set(HAVE_BLAS TRUE)
    #target_link_libraries(${BIL_EXE} ${BLAS_LIBRARIES})
    list(APPEND BIL_EXTERNLIBS ${BLAS_LIBRARIES})
  else()
    Message(STATUS "Compiler doesn't support Blas.")
  endif()
endif()


if(ENABLE_LAPACK)
  # use the standard cmake tests (they work with C only)
  find_package(LAPACK)
  if(LAPACK_FOUND)
    Message(STATUS "Compiler supports Lapack.")
    set(HAVE_LAPACK TRUE)
    #target_link_libraries(${BIL_EXE} ${LAPACK_LIBRARIES})
    list(APPEND BIL_EXTERNLIBS ${LAPACK_LIBRARIES})
  else()
    Message(STATUS "Compiler doesn't support Lapack.")
  endif()
endif()


if(ENABLE_SUPERLU)
  find_library(SUPERLU_LIB superlu)
  find_path(SUPERLU_INC "slu_ddefs.h" PATH_SUFFIXES include/superlu)
  if(SUPERLU_LIB AND SUPERLU_INC)
    Message(STATUS "Compiler supports SuperLU.")
    set(HAVE_SUPERLU TRUE)
    #target_link_libraries(${BIL_EXE} ${SUPERLU_LIB})
    list(APPEND BIL_EXTERNLIBS ${SUPERLU_LIB})
    list(APPEND BIL_EXTERNINCS ${SUPERLU_INC})
  else()
    Message(STATUS "Compiler doesn't support SuperLU.")
  endif()
endif()

Message("External libraries (src) = ${BIL_EXTERNLIBS}")


# Bil source files
# ----------------
include(DirsAndSourcesOfBil)
dirs_and_sources_of_bil(BIL_DIRSALL BIL_SRCALL BIL_SRCMAIN)

# Fortran sources are only built when a Fortran compiler is available
if(NOT CMAKE_Fortran_COMPILER)
  list(FILTER BIL_SRCALL EXCLUDE REGEX "\\.[fF](90)?$")
  Message(STATUS "No Fortran compiler: the Fortran sources are skipped.")
endif()


#[[
  Building the shared library target
#]]
 
add_library(${BIL_LIB} SHARED ${BIL_SRCALL})

target_include_directories(${BIL_LIB}
    PRIVATE
    "${BIL_DIRSALL}"
    "${PROJECT_SOURCE_DIR}"
)

# autodiff requires a c++17 enabled compiler
target_compile_features(${BIL_LIB}
    PUBLIC c_std_11 cxx_std_17
)

set_target_properties(${BIL_LIB}
  PROPERTIES 
  INSTALL_RPATH "${BIL_INSTALL_FULL_LIBDIR};${BILEXTRALIBS_INSTALL_RPATH}"
  LIBRARY_OUTPUT_DIRECTORY ${BIL_LIBDIR}
)

if(BIL_WINDOWS)
  # DLL next to the executable, import library in lib, no "lib" prefix
  # (BilWrap.jl/deps/build.jl expects bil-<version>-<type>.dll).
  # With MinGW's ld all the symbols are exported by default: no __declspec needed.
  set_target_properties(${BIL_LIB}
    PROPERTIES 
    PREFIX ""
    RUNTIME_OUTPUT_DIRECTORY ${BIL_DLLDIR}
    ARCHIVE_OUTPUT_DIRECTORY ${BIL_LIBDIR}
  )
endif()

target_link_libraries(${BIL_LIB} PRIVATE ${BIL_EXTERNLIBS} ${BIL_EXTRALIBS})

# Headers of the external libraries (PETSc, SuperLU) outside the system
# directories, e.g. Homebrew, MSYS2 or a custom prefix. PUBLIC so that the
# executable and the julia wrapper get them too.
if(BIL_EXTERNINCS)
  list(REMOVE_DUPLICATES BIL_EXTERNINCS)
  target_include_directories(${BIL_LIB} SYSTEM PUBLIC ${BIL_EXTERNINCS})
endif()

set(BIL_INSTALL_PERMISSIONS OWNER_READ OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

install(TARGETS ${BIL_LIB}
  LIBRARY DESTINATION ${BIL_INSTALL_FULL_LIBDIR}
          PERMISSIONS ${BIL_INSTALL_PERMISSIONS}
          OPTIONAL
  RUNTIME DESTINATION ${BIL_INSTALL_FULL_DLLDIR}
          PERMISSIONS ${BIL_INSTALL_PERMISSIONS}
          OPTIONAL
  ARCHIVE DESTINATION ${BIL_INSTALL_FULL_LIBDIR}
          OPTIONAL)



#[[
  Install the headers
#]]

include(AppendBilFiles)
set(BIL_HDRALL ${BIL_PATH}/BilConfig.h;${BIL_PATH}/BilInfo.h;${BIL_PATH}/BilPath.h;${BIL_PATH}/BilVersion.h)
append_bil_files("${BIL_DIRSALL}" "h" BIL_HDRALL)
append_bil_files("${BIL_DIRSALL}" "hpp" BIL_HDRALL)

list(REMOVE_DUPLICATES BIL_HDRALL)
list(SORT BIL_HDRALL COMPARE FILE_BASENAME CASE INSENSITIVE)

install(FILES ${BIL_HDRALL} DESTINATION ${BIL_INSTALL_FULL_INCLUDEDIR})
include(CreateBilHeader)
create_bil_header("${BIL_HDRALL}" "${BIL_INCLUDEDIR}/bil.h")
install(FILES "${BIL_INCLUDEDIR}/bil.h" DESTINATION ${BIL_INSTALL_FULL_INCLUDEDIR})


#[[
  Building the executable target
#]]


add_executable(${BIL_EXE} ${BIL_SRCMAIN})

target_include_directories(${BIL_EXE}
    PRIVATE
    "${BIL_DIRSALL}"
    "${PROJECT_SOURCE_DIR}"
)

target_compile_features(${BIL_EXE}
    PUBLIC c_std_11 cxx_std_17
)

#target_compile_options(${BIL_EXE}
#    PUBLIC
#    -pedantic ${WFLAGS} ${OFLAGS}
#)


# The target is named <lib>.exe; the file is <lib>.exe on every platform
# (CMake would otherwise produce <lib>.exe.exe on Windows).
set_target_properties(${BIL_EXE}
  PROPERTIES 
  OUTPUT_NAME ${BIL_LIB}
  SUFFIX ".exe"
  INSTALL_RPATH "${BIL_INSTALL_FULL_LIBDIR};${BILEXTRALIBS_INSTALL_RPATH}"
  RUNTIME_OUTPUT_DIRECTORY ${BIL_BINDIR}
)

#target_link_libraries(${BIL_EXE} ${BIL_LIB} ${BIL_EXTRALIBS})
target_link_libraries(${BIL_EXE} ${BIL_LIB})


configure_file(${BIL_PATH}/BilConfig.h.in 
               ${BIL_PATH}/BilConfig.h)


include(FeatureSummary)
feature_summary(INCLUDE_QUIET_PACKAGES DESCRIPTION "Found packages:" WHAT ALL)



# One option per list item (a single quoted string is not split into options)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_link_options(${BIL_EXE}
    PUBLIC -O3 -g -gdwarf-3
  )
endif()

install(TARGETS ${BIL_EXE}
  DESTINATION ${BIL_INSTALL_FULL_BINDIR}
  PERMISSIONS ${BIL_INSTALL_PERMISSIONS}
  RUNTIME OPTIONAL)




# Enable RPATH for installed binaries (Linux and macOS; Windows has no RPATH)
if(UNIX)
  set(CMAKE_SKIP_INSTALL_RPATH FALSE)
  # Ensure RPATH is not cleared when installing
  set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)
  # Force the binary to always look in the relative "lib" directory where it's installed
  set(CMAKE_INSTALL_RPATH ${BIL_LIBDIR})
  # Automatically add directories outside the build tree to the install RPATH
  # (This ensures it finds /usr/local/lib without needing ldconfig;
  # on macOS the RPATH entries are resolved through @rpath)
  set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()


# Short name "bil" for the installed executable:
# a symbolic link on Unix, a copy on Windows (symlinks need special privileges there).
if(BIL_WINDOWS)
  install(CODE
    "execute_process(COMMAND ${CMAKE_COMMAND} -E copy_if_different \"\$ENV{DESTDIR}${BIL_INSTALL_FULL_BINDIR}/${BIL_LIB}.exe\" \"\$ENV{DESTDIR}${BIL_INSTALL_FULL_BINDIR}/bil.exe\")"
  )
else()
  install(CODE
    "execute_process(COMMAND ${CMAKE_COMMAND} -E create_symlink ${BIL_LIB}.exe \"\$ENV{DESTDIR}${BIL_INSTALL_FULL_BINDIR}/bil\")"
  )
endif()
#install(CODE
#  "execute_process(COMMAND ${CMAKE_COMMAND} -E create_symlink ${BIL_INSTALL_FULL_BINDIR}/${BIL_EXE} ${BIL_INSTALL_FULL_BINDIR}/bil)"
#)
 




