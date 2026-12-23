cmake_minimum_required(VERSION 4.1)
project(audio_viewer)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(audio_viewer
        AudioLoader.cpp
        AudioLoader.h
        WavLoader.cpp
        WavLoader.h
        RawAudioData.h
        external/dr_wav.h
        external/dr_mp3.h
        external/dr_flac.h
        FLACLoader.cpp
        FLACLoader.h)
