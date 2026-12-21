cmake_minimum_required(VERSION 3.10.0)
project(Sound VERSION 0.1.0 LANGUAGES C CXX)

find_package(SndFile CONFIG REQUIRED)

set(SOURCE_FILES main.cpp func.cpp)
set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_link_libraries(Sound PRIVATE SndFile::sndfile)