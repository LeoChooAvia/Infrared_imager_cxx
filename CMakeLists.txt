cmake_minimum_required(VERSION 3.20)

project(Thermal_cxx LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(FRONTEND "${CMAKE_CURRENT_SOURCE_DIR}/src/frontend")
set(BACKEND "${CMAKE_CURRENT_SOURCE_DIR}/src/backend")

# бэкенд файлы
file(GLOB_RECURSE BACKEND_HEADERS "${BACKEND}/include/*.hpp")
file(GLOB_RECURSE BACKEND_SOURCES "${BACKEND}/src/*.cpp")

# фронтенд файлы
file(GLOB_RECURSE FRONTEND_HEADERS "${FRONTEND}/include/*.hpp")
file(GLOB_RECURSE FRONTEND_SOURCES "${FRONTEND}/src/*.cpp")

# таргет бэкенда
add_executable(Thermal_back "${CMAKE_CURRENT_SOURCE_DIR}/src/main_back.cpp"
    ${BACKEND_HEADERS}
    ${BACKEND_SOURCES}

    # файлы фронта не нужны
)

target_include_directories(Thermal_back PRIVATE "${BACKEND}/include")

# fltk нужен только фронтенду
find_package(FLTK REQUIRED)

# таргет фронтенда
add_executable(Thermal_front "${CMAKE_CURRENT_SOURCE_DIR}/src/main_front.cpp"
    ${FRONTEND_HEADERS}
    ${FRONTEND_SOURCES}
    ${BACKEND_HEADERS}
    ${BACKEND_SOURCES}
)

target_include_directories(Thermal_front PRIVATE
    "${FRONTEND}/include"
    "${BACKEND}/include"
)

target_include_directories(Thermal_front SYSTEM PRIVATE ${FLTK_INCLUDE_DIR})
target_link_libraries(Thermal_front PRIVATE ${FLTK_LIBRARIES})
