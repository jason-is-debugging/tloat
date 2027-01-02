# cmake/TloatUtils.cmake
# Shared build helpers for the core/ and cpp/ modules.

function(tloat_add_library TARGET_NAME LIBRARY_TYPE)
    set(options)
    set(oneValueArgs PUBLIC_INCLUDE_DIR INSTALL_INCLUDE_DIR)
    set(multiValueArgs SOURCES PRIVATE_INCLUDE_DIRS)
    cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    add_library(${TARGET_NAME} ${LIBRARY_TYPE} ${ARG_SOURCES})

    set_target_properties(${TARGET_NAME} PROPERTIES
            POSITION_INDEPENDENT_CODE ON
            C_STANDARD 11
            C_STANDARD_REQUIRED ON
            C_EXTENSIONS OFF
            CXX_STANDARD 20
            CXX_STANDARD_REQUIRED ON
            CXX_EXTENSIONS OFF
    )

    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /W4)
    else()
        target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    if(NOT ARG_PUBLIC_INCLUDE_DIR)
        message(FATAL_ERROR "tloat_add_library(${TARGET_NAME}) requires PUBLIC_INCLUDE_DIR")
    endif()
    if(NOT ARG_INSTALL_INCLUDE_DIR)
        set(ARG_INSTALL_INCLUDE_DIR "include")
    endif()

    target_include_directories(${TARGET_NAME}
            PUBLIC
            $<BUILD_INTERFACE:${ARG_PUBLIC_INCLUDE_DIR}>
            $<INSTALL_INTERFACE:${ARG_INSTALL_INCLUDE_DIR}>
            PRIVATE
            ${ARG_PRIVATE_INCLUDE_DIRS}
    )

    # Only public headers live under <module>/include/tloat/<module>/, so
    # installing the tree preserves subdirectories (kernel/, core_bridge/,
    # tensor/, ...) without leaking internal implementation headers.
    install(DIRECTORY "${ARG_PUBLIC_INCLUDE_DIR}/"
            DESTINATION "${ARG_INSTALL_INCLUDE_DIR}"
            FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp" PATTERN "*.inl"
    )

    install(TARGETS ${TARGET_NAME}
            EXPORT TloatTargets
            LIBRARY DESTINATION lib
            ARCHIVE DESTINATION lib
            RUNTIME DESTINATION bin
            INCLUDES DESTINATION "${ARG_INSTALL_INCLUDE_DIR}"
    )
endfunction()


function(tloat_configure_test_target TARGET_NAME)
    set_target_properties(${TARGET_NAME} PROPERTIES
            CXX_STANDARD 20
            CXX_STANDARD_REQUIRED ON
            CXX_EXTENSIONS OFF
    )

    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /W4)
    else()
        target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    target_link_libraries(${TARGET_NAME}
            PRIVATE
            GTest::gtest_main
    )
endfunction()
