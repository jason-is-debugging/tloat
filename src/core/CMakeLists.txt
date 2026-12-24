set(CMAKE_CXX_STANDARD 20)
file(GLOB_RECURSE TLOAT_CORE_SOURCES
        "${CMAKE_SOURCE_DIR}/src/core/*.cpp"
        "${CMAKE_SOURCE_DIR}/src/core/*.h"
)

file(GLOB TLOAT_CORE_PUBLIC_ABI_HEADERS
        "${CMAKE_SOURCE_DIR}/include/core/*.h"
)

if(TLOAT_BUILD_SHARED_LIBS)
    set(_core_lib_type SHARED)
else()
    set(_core_lib_type STATIC)
endif()

tloat_add_library(tloat_core ${_core_lib_type}
        SOURCES ${TLOAT_CORE_SOURCES}
        PUBLIC_HEADERS ${TLOAT_CORE_PUBLIC_ABI_HEADERS}
        PUBLIC_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include/core"
        INSTALL_INCLUDE_DIR "include/core"
)

if(NOT TLOAT_BUILD_SHARED_LIBS)
    target_compile_definitions(tloat_core PUBLIC TLOAT_CORE_STATIC)
endif()

target_include_directories(tloat_core
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

if(WIN32)
    target_compile_definitions(tloat_core PRIVATE TLOAT_CORE_EXPORTS)
endif()
