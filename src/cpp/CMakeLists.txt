set(CMAKE_CXX_STANDARD 20)
file(GLOB_RECURSE TLOAT_CPP_FRONTEND_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

file(GLOB_RECURSE TLOAT_CPP_FRONTEND_PUBLIC_HEADERS
        "${CMAKE_SOURCE_DIR}/include/cpp/*.h"
        "${CMAKE_SOURCE_DIR}/include/cpp/*.inl"
)

if(TLOAT_BUILD_SHARED_LIBS)
    set(_cpp_frontend_lib_type SHARED)
else()
    set(_cpp_frontend_lib_type STATIC)
endif()

tloat_add_library(tloat_cpp_frontend ${_cpp_frontend_lib_type}
        SOURCES ${TLOAT_CPP_FRONTEND_SOURCES}
        PUBLIC_HEADERS ${TLOAT_CPP_FRONTEND_PUBLIC_HEADERS}
        PUBLIC_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include"
        INSTALL_INCLUDE_DIR "include"
)

if(NOT TLOAT_BUILD_SHARED_LIBS)
    target_compile_definitions(tloat_cpp_frontend PUBLIC TLOAT_CPP_FRONTEND_STATIC)
endif()

target_include_directories(tloat_cpp_frontend
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(tloat_cpp_frontend
        PUBLIC
        tloat_core
)

if(WIN32)
    target_compile_definitions(tloat_cpp_frontend PRIVATE TLOAT_CPP_FRONTEND_EXPORTS)
endif()
