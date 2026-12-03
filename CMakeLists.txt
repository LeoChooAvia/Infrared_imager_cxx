cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/backend/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/backend/include/*.hpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/include/*.hpp
)

set(TARGET
    "Thermal_cxx"
)

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(${TARGET} ${SOURCES} ${HEADERS})

# Убрать ведь есть glob
target_include_directories(${TARGET} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/backend/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src/frontend/include
)