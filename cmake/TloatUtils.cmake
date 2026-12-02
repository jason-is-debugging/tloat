# cmake/TloatUtils.cmake

function(tloat_add_library TARGET_NAME LIBRARY_TYPE)
    set(options)
    set(oneValueArgs)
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

    target_include_directories(${TARGET_NAME}
            PUBLIC
            $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
    )

    if(ARG_PUBLIC_HEADERS)
        install(FILES ${ARG_PUBLIC_HEADERS}
                DESTINATION include/core/abi
        )
    endif()

    install(TARGETS ${TARGET_NAME}
            EXPORT TloatTargets
            LIBRARY DESTINATION lib
            ARCHIVE DESTINATION lib
            RUNTIME DESTINATION bin
            INCLUDES DESTINATION include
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
