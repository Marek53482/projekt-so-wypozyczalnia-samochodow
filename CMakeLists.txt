cmake_minimum_required(VERSION 3.16)
project(Wypozyczalnia LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Threads REQUIRED)

add_library(wspolne STATIC
        src/bledy.cpp
        src/definicje.cpp
        src/stan.cpp
        src/komunikaty.cpp
        src/parametry.cpp
        src/czas.cpp
        src/log.cpp
        src/ipc.cpp
)
target_include_directories(wspolne PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(wspolne PUBLIC Threads::Threads)

add_executable(wypozyczalnia src/main.cpp)
target_link_libraries(wypozyczalnia PRIVATE wspolne)

add_executable(logger src/logger.cpp)
target_link_libraries(logger PRIVATE wspolne)

add_executable(test_semafor testy/test_semafor.cpp)
target_link_libraries(test_semafor PRIVATE wspolne)

add_executable(test_pamiec testy/test_pamiec.cpp)
target_link_libraries(test_pamiec PRIVATE wspolne)

add_executable(test_kolejki testy/test_kolejki.cpp)
target_link_libraries(test_kolejki PRIVATE wspolne)