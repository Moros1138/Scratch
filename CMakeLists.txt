cmake_minimum_required(VERSION 3.20)
project(Scratch)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

# Core Source Files
file(
    GLOB_RECURSE CORE_SOURCE_CXX_FILES
    "core/*.c"
    "core/*.cpp"
    "core/*.h"
    "core/*.hpp"
)

# Game Source Files
file(
    GLOB_RECURSE GAME_SOURCE_CXX_FILES
    "game/*.c"
    "game/*.cpp"
    "game/*.h"
    "game/*.hpp"
)

add_library(game SHARED ${GAME_SOURCE_CXX_FILES})
include_directories(game)

add_executable(${PROJECT_NAME} ${CORE_SOURCE_CXX_FILES})
include_directories(core)

# apple
if(APPLE)
    # OpenGL
    set(OpenGL_GL_PREFERENCE LEGACY)
    find_package(OpenGL REQUIRED)
    include_directories(${OpenGL_INCLUDE_DIRS})
    target_link_libraries(${OutputExecutable} ${OpenGL_LIBRARIES} OpenGL::GL)

    # Carbon
    FIND_LIBRARY(CARBON_LIBRARY Carbon)
    target_link_libraries(${OutputExecutable} ${CARBON_LIBRARY})

    # GLUT
    find_package(GLUT REQUIRED)
    target_link_libraries(${OutputExecutable} ${GLUT_LIBRARIES})

    # Threads
    find_package(Threads REQUIRED)
    target_link_libraries(${OutputExecutable} Threads::Threads)
    include_directories(${Threads_INCLUDE_DIRS})
    
    find_package(PNG REQUIRED)
    target_link_libraries(${OutputExecutable} PNG::PNG)
    include_directories(${PNG_INCLUDE_DIRS})
endif()

# mingw
if(MINGW)
    # Statically link the C/C++ runtime libraries
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -static-libgcc")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libgcc -static-libstdc++")

    # For fully static linking, including dependencies like libwinpthread
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -static")

    target_link_libraries(${PROJECT_NAME} user32)
    target_link_libraries(${PROJECT_NAME} gdi32)
    target_link_libraries(${PROJECT_NAME} opengl32)
    target_link_libraries(${PROJECT_NAME} gdiplus)
    target_link_libraries(${PROJECT_NAME} shlwapi)
    target_link_libraries(${PROJECT_NAME} dwmapi)
    target_link_libraries(${PROJECT_NAME} stdc++fs)
endif()

# linux
if(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
    target_link_libraries(${PROJECT_NAME} X11)
    target_link_libraries(${PROJECT_NAME} GL)
    target_link_libraries(${PROJECT_NAME} png)
    target_link_libraries(${PROJECT_NAME} stdc++fs)
    target_link_libraries(${PROJECT_NAME} pthread)
    target_link_libraries(${PROJECT_NAME} dl)
endif()

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX .html)
    
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
        file(GLOB ASSET_FILES "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")
        if(ASSET_FILES)
            target_link_options(${PROJECT_NAME} PRIVATE --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/assets@assets)
        endif()
    endif()

    target_link_options(${PROJECT_NAME} PRIVATE -sALLOW_MEMORY_GROWTH=1)
    target_link_options(${PROJECT_NAME} PRIVATE -sMAX_WEBGL_VERSION=2)
    target_link_options(${PROJECT_NAME} PRIVATE -sMIN_WEBGL_VERSION=2)
    target_link_options(${PROJECT_NAME} PRIVATE -sUSE_LIBPNG=1)
    target_link_options(${PROJECT_NAME} PRIVATE -sSTACK_SIZE=131072)
    target_link_options(${PROJECT_NAME} PRIVATE -sEXPORTED_RUNTIME_METHODS=HEAPF32)

    if($<CONFIG> STREQUAL "Debug")
        target_compile_options(${PROJECT_NAME} PRIVATE -sASSERTIONS=1)
        target_compile_options(${PROJECT_NAME} PRIVATE -sNO_DISABLE_EXCEPTION_CATCHING)

        target_link_options(${PROJECT_NAME} PRIVATE -sLLD_REPORT_UNDEFINED)
        target_link_options(${PROJECT_NAME} PRIVATE -sEXCEPTION_STACK_TRACES=1)
        target_link_options(${PROJECT_NAME} PRIVATE -sASSERTIONS=1)
        target_link_options(${PROJECT_NAME} PRIVATE -sNO_DISABLE_EXCEPTION_CATCHING)
    endif()

    # remove index.html, if exist
    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND}
        ARGS -E remove -f ${CMAKE_BINARY_DIR}/index.html
    )
    
    # rename output.html to index.html
    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND}
        ARGS -E rename ${CMAKE_BINARY_DIR}/$<CONFIG>/${PROJECT_NAME}.html ${CMAKE_BINARY_DIR}/$<CONFIG>/index.html
    )
endif()

# assets, if not emscripten
if(NOT EMSCRIPTEN)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
        file(GLOB_RECURSE ASSET_FILES "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")
        if(ASSET_FILES)
            add_custom_command(
                TARGET ${PROJECT_NAME}
                POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/$<CONFIG>/assets
                COMMENT "Copying assets to build directory"
            )
        endif()
    endif()
endif()
