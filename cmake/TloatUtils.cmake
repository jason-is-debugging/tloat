# cmake/TloatUtils.cmake

function(tloat_add_library TARGET_NAME LIBRARY_TYPE)
    set(options)
    set(oneValueArgs PUBLIC_INCLUDE_DIR INSTALL_INCLUDE_DIR)
    set(multiValueArgs SOURCES PUBLIC_HEADERS)
    cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    add_library(${TARGET_NAME} ${LIBRARY_TYPE} ${ARG_SOURCES})

    set_target_properties(${TARGET_NAME} PROPERTIES
            POSITION_INDEPENDENT_CODE ON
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
    )

    if(ARG_PUBLIC_HEADERS)
        install(FILES ${ARG_PUBLIC_HEADERS}
                DESTINATION "${ARG_INSTALL_INCLUDE_DIR}"
        )
    endif()

    install(TARGETS ${TARGET_NAME}
            EXPORT TloatTargets
            LIBRARY DESTINATION lib
            ARCHIVE DESTINATION lib
            RUNTIME DESTINATION bin
            INCLUDES DESTINATION "${ARG_INSTALL_INCLUDE_DIR}"
    )
endfunction()


function(tloat_add_executable TARGET_NAME)
    set(options)
    set(oneValueArgs)
    set(multiValueArgs SOURCES)
    cmake_parse_arguments(ARG "${options}" "" "${multiValueArgs}" ${ARGN})

    add_executable(${TARGET_NAME} ${ARG_SOURCES})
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

    install(TARGETS ${TARGET_NAME}
            RUNTIME DESTINATION bin
    )
endfunction()
