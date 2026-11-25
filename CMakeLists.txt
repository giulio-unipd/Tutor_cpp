#Auctor : Sacchetto Giulio

cmake_minimum_required(VERSION 3.10)
project(Tutor LANGUAGES CXX)

#impost C++11
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#path for the directory "Data" (global for every executable)
add_compile_definitions(DATA_DIR="${PROJECT_SOURCE_DIR}/Data/")

#include the folder with file header (global)
include_directories(${PROJECT_SOURCE_DIR}/include)

#executable 1 (tutor app)
add_executable(tutor
	src/tutor_main.cpp
	src/Gate.cpp
	src/Highway.cpp
	src/Violation.cpp
	src/Tutor.cpp
)

#executable 2 (simulator app)
add_executable(simulator
	src/simulator_main.cpp #main del simulatore
	src/Highway.cpp
	src/Simulator.cpp
)

#compilator 
target_compile_options(tutor PRIVATE
    -Wall -O2
)

#compilator simulator
target_compile_options(simulator PRIVATE
    -Wall -O2
)


