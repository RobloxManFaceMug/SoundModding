cmake_minimum_required(VERSION 3.10.0)
project(Sound VERSION 0.1.0 LANGUAGES C CXX)

find_package(SndFile CONFIG REQUIRED)

add_executable(Sound main.cpp)

target_link_libraries(Sound PRIVATE SndFile::sndfile)