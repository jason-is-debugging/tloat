# cpp/CMakeLists.txt — C++20 frontend module (tloat_cpp_frontend)

file(GLOB_RECURSE TLOAT_CPP_FRONTEND_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

set(TLOAT_CPP_PUBLIC_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(TLOAT_BUILD_SHARED_LIBS)
    set(_cpp_frontend_lib_type SHARED)
else()
    set(_cpp_frontend_lib_type STATIC)
endif()

tloat_add_library(tloat_cpp_frontend ${_cpp_frontend_lib_type}
        SOURCES ${TLOAT_CPP_FRONTEND_SOURCES}
        PUBLIC_INCLUDE_DIR "${TLOAT_CPP_PUBLIC_INCLUDE_DIR}"
        INSTALL_INCLUDE_DIR "include"
)

# The C++ frontend headers do not carry explicit dllexport annotations.
# When building as a DLL on Windows, MSVC would otherwise emit no exported
# symbols and skip generating tloat_cpp_frontend.lib, breaking downstream
# targets (e.g. tloat_cpp_tests). Export all frontend symbols automatically.
set_target_properties(tloat_cpp_frontend PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS ON
)

if(NOT TLOAT_BUILD_SHARED_LIBS)
    target_compile_definitions(tloat_cpp_frontend PUBLIC TLOAT_CPP_FRONTEND_STATIC)
endif()

target_link_libraries(tloat_cpp_frontend
        PUBLIC
        tloat_core
)

if(WIN32)
    target_compile_definitions(tloat_cpp_frontend PRIVATE TLOAT_CPP_FRONTEND_EXPORTS)
endif()

if(TLOAT_BUILD_TESTS)
    find_package(GTest CONFIG REQUIRED)
    add_subdirectory(tests)
endif()
