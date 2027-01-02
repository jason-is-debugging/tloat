cmake_minimum_required(VERSION 4.0)
project(TLOAT
        VERSION 0.1.0
        LANGUAGES C CXX
        DESCRIPTION "Tloat ML Library: C ABI Core + C++ Frontend"
)

set(CMAKE_CXX_STANDARD 20)

# ===== Global Options =====
option(TLOAT_BUILD_SHARED_LIBS "Build tloat_core as shared library" ON)
option(TLOAT_BUILD_CPP_FRONTEND "Build C++ frontend (tloat_cpp)" ON)
option(TLOAT_BUILD_TESTS "Build unit tests" OFF)

# Tests link tloat_core statically by default so the executables run without a
# separate DLL/SO next to them. Users can still force shared libraries by
# passing -DTLOAT_BUILD_SHARED_LIBS=ON explicitly.
if(TLOAT_BUILD_TESTS AND NOT DEFINED TLOAT_BUILD_SHARED_LIBS)
    set(TLOAT_BUILD_SHARED_LIBS OFF CACHE BOOL "Build tloat_core as shared library" FORCE)
endif()

# ===== CMake module path =====
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/TloatUtils.cmake")

# ===== Default build type =====
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()


# ===== Subdirectories =====
add_subdirectory(src/core)

if(TLOAT_BUILD_CPP_FRONTEND)
    add_subdirectory(src/cpp)
endif()

if(TLOAT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ===== Modules =====
add_subdirectory(core)

if(TLOAT_BUILD_CPP_FRONTEND)
    add_subdirectory(cpp)
endif()


# ===== Export / find_package support =====
install(EXPORT TloatTargets
        FILE TloatTargets.cmake
        NAMESPACE TLOAT::
        DESTINATION lib/cmake/TLOAT
)

include(CMakePackageConfigHelpers)
configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/TloatConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/TloatConfig.cmake"
        INSTALL_DESTINATION lib/cmake/TLOAT
)

write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/TloatConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)

install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/TloatConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/TloatConfigVersion.cmake"
        DESTINATION lib/cmake/TLOAT
)
