cmake_minimum_required(VERSION 3.16)
project(discrete-event-net-sim LANGUAGES CXX)

add_executable(discrete-event-net-sim main.cpp)
target_compile_features(discrete-event-net-sim PRIVATE cxx_std_17)