cmake_minimum_required(VERSION 4.1)
project(SDLE_example CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT TARGET SDL3::SDL3)
    add_library(SDL3::SDL3 SHARED IMPORTED)
    set_target_properties(SDL3::SDL3 PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/SDL_headers"
            IMPORTED_IMPLIB               "${CMAKE_CURRENT_SOURCE_DIR}/SDL3.lib"
            IMPORTED_LOCATION             "${CMAKE_CURRENT_SOURCE_DIR}/SDL3.dll"
    )
endif()

if(NOT TARGET SDL3_Extra)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/.." "${CMAKE_CURRENT_BINARY_DIR}/SDL3_Extra")
endif()

add_executable(SDLE_example main.cpp)

set_target_properties(SDLE_example PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY         "${CMAKE_CURRENT_SOURCE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_CURRENT_SOURCE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(SDLE_example PRIVATE SDL3_Extra SDL3::SDL3)

if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET SDLE_example POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3_Extra>
            "${CMAKE_CURRENT_SOURCE_DIR}"
    )
endif()
