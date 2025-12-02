cmake_minimum_required(VERSION 3.22)
project(PCBFootprintStudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Core Gui Widgets)

file(GLOB CORE_HEADERS include/core/*.h)
file(GLOB CORE_SOURCES src/core/*.cpp)
file(GLOB IO_HEADERS include/io/*.h)
file(GLOB IO_SOURCES src/io/*.cpp)
file(GLOB UI_HEADERS include/ui/*.h)
file(GLOB UI_SOURCES src/ui/*.cpp)

add_executable(${PROJECT_NAME}
    src/main.cpp
    ${CORE_HEADERS} ${CORE_SOURCES}
    ${IO_HEADERS} ${IO_SOURCES}
    ${UI_HEADERS} ${UI_SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE include)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

install(DIRECTORY resources DESTINATION ${CMAKE_BINARY_DIR})




