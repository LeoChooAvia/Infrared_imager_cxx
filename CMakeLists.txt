cmake_minimum_required(VERSION 3.16)
project(Thermal_cxx LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE BACKEND_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/backend/src/*.cpp"
)

file(GLOB_RECURSE FRONTEND_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/src/*.cpp"
)

set(SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main_front.cpp"
    ${FRONTEND_SOURCES}
    ${BACKEND_SOURCES}
)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/backend/include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/backend/include/*.hpp"
)

add_executable(Thermal_cxx ${SOURCES} ${HEADERS})

target_include_directories(Thermal_cxx PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/backend/include"
)

target_compile_options(Thermal_cxx PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/utf-8 /W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic>
)

option(INFRARED_USE_SYSTEM_FLTK "Use an installed FLTK when available" ON)

if(INFRARED_USE_SYSTEM_FLTK)
    find_package(FLTK QUIET)
endif()

if(FLTK_FOUND)
    message(STATUS "Using installed FLTK")
    target_include_directories(Thermal_cxx PRIVATE ${FLTK_INCLUDE_DIRS})
    target_link_libraries(Thermal_cxx PRIVATE ${FLTK_LIBRARIES})
else()
    include(FetchContent)

    set(FLTK_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_TEST OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_FLUID OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_FLUID_SHARED OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_FORMS OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_GL OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_IMAGES OFF CACHE BOOL "" FORCE)

    message(STATUS "FLTK not found, downloading and building it (static)")
    FetchContent_Declare(
        fltk
        URL https://github.com/fltk/fltk/archive/refs/tags/release-1.4.3.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(fltk)

    target_link_libraries(Thermal_cxx PRIVATE fltk)
endif()

if(MINGW)
    target_link_options(Thermal_cxx PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()

if(WIN32 AND FLTK_FOUND AND FLTK_BASE_LIBRARY_RELEASE)
    get_filename_component(_fltk_lib_dir "${FLTK_BASE_LIBRARY_RELEASE}" DIRECTORY)
    get_filename_component(_fltk_prefix "${_fltk_lib_dir}" DIRECTORY)
    set(_fltk_bin "${_fltk_prefix}/bin")
    get_filename_component(_compiler_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)

    set(_runtime_dlls
        "${_compiler_bin}/libgcc_s_seh-1.dll"
        "${_compiler_bin}/libstdc++-6.dll"
        "${_compiler_bin}/libwinpthread-1.dll"
    )
    file(GLOB _fltk_dlls
        "${_fltk_bin}/libfltk-[0-9]*.dll"
        "${_fltk_bin}/libfltk.dll"
    )
    list(APPEND _runtime_dlls ${_fltk_dlls})

    foreach(_dll IN LISTS _runtime_dlls)
        if(EXISTS "${_dll}")
            add_custom_command(TARGET Thermal_cxx POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${_dll}" "$<TARGET_FILE_DIR:Thermal_cxx>"
                VERBATIM)
        endif()
    endforeach()
endif()

set_target_properties(Thermal_cxx PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}"
)
