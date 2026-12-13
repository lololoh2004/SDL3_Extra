cmake_minimum_required(VERSION 4.1)
project(SDL3_Extra C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT TARGET SDL3::SDL3)
    find_package(SDL3 QUIET)
endif()


set(SDLE_HEADERS
        include/SDL3_Extra.h
        include/SDL3_Extra/SDLE_term.h
        include/SDL3_Extra/common/SDLE_export.h
)

if(WIN32)
    set(SDLE_PLATFORM_SOURCES
            src/term/win/key_funcs.c
    )
elseif(UNIX)
    set(SDLE_PLATFORM_SOURCES
            src/term/_stub/key_funcs.c
    )
else()
    set(SDLE_PLATFORM_SOURCES
            src/term/_stub/key_funcs.c
    )
endif()

add_library(SDL3_Extra
        ${SDLE_HEADERS}
        ${SDLE_PLATFORM_SOURCES}
)

target_include_directories(SDL3_Extra
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if(BUILD_SHARED_LIBS)
    target_compile_definitions(SDL3_Extra
            PUBLIC  SDLE_SHARED
            PRIVATE SDLE_BUILD_SHARED
    )
endif()

if(TARGET SDL3::SDL3)
    target_link_libraries(SDL3_Extra PUBLIC SDL3::SDL3)
endif()