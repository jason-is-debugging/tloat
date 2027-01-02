# core/CMakeLists.txt — C ABI core module (tloat_core)
# Consumers can use C11, C++, or any language able to call the C ABI.

file(GLOB_RECURSE TLOAT_CORE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

set(TLOAT_CORE_PUBLIC_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(TLOAT_CORE_PRIVATE_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")

if(TLOAT_BUILD_SHARED_LIBS)
    set(_core_lib_type SHARED)
else()
    set(_core_lib_type STATIC)
endif()

tloat_add_library(tloat_core ${_core_lib_type}
        SOURCES ${TLOAT_CORE_SOURCES}
        PUBLIC_INCLUDE_DIR "${TLOAT_CORE_PUBLIC_INCLUDE_DIR}"
        PRIVATE_INCLUDE_DIRS "${TLOAT_CORE_PRIVATE_INCLUDE_DIR}"
        INSTALL_INCLUDE_DIR "include"
)

if(NOT TLOAT_BUILD_SHARED_LIBS)
    target_compile_definitions(tloat_core PUBLIC TLOAT_CORE_STATIC)
endif()

if(WIN32)
    target_compile_definitions(tloat_core PRIVATE TLOAT_CORE_EXPORTS)
endif()

if(TLOAT_BUILD_TESTS)
    find_package(GTest CONFIG REQUIRED)
    add_subdirectory(tests)
endif()
