cmake_minimum_required(VERSION 4.0)
project(TLOAT
        VERSION 0.1.0
        LANGUAGES C CXX
        DESCRIPTION "Tloat ML Library: C ABI Core + C++ Frontend"
)

set(CMAKE_CXX_STANDARD 20)

# ===== Global Options =====
# Self-contained modules: core/ owns the C ABI (C11-consumable), cpp/ owns the
# C++20 frontend built on top of it. Each module provides its own public
# headers, implementation, and tests.
option(TLOAT_BUILD_SHARED_LIBS "Build Tloat libraries as shared libraries" ON)
option(TLOAT_BUILD_CPP_FRONTEND "Build C++ frontend (tloat_cpp_frontend)" ON)
option(TLOAT_BUILD_TESTS "Build unit tests" OFF)

# ===== CMake module path =====
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/TloatUtils.cmake")

# ===== Default build type =====
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

if(TLOAT_BUILD_TESTS)
    enable_testing()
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
