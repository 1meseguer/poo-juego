cmake_minimum_required(VERSION 3.14)
project(totopo_strike LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib 5.0 QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/codigo/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/codigo)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

if (MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()
if (MSVC)
    # visual studio tiene que leer el codigo como utf-8 por las ñ de los comentarios
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

# copia assets junto al ejecutable en cada compilacion, aunque el codigo no haya cambiado
add_custom_target(copiar_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/assets)
add_dependencies(${PROJECT_NAME} copiar_assets)

# visual studio a veces deja el exe en debug o release, ahi tambien se copian
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets)
