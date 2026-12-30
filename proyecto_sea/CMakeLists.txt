cmake_minimum_required(VERSION 3.13)
project(biofet_adquisicion LANGUAGES CXX)

add_executable(biofet-adquirir adquirir.cpp instrumento.cpp)
# TODO: declara C++17 y activa los avisos -Wall, -Wextra y -Wpedantic para este ejecutable.
target_compile_features(biofet-adquirir PRIVATE cxx_std_17)
target_compile_options(biofet-adquirir PRIVATE -Wall -Wextra -Wpedantic)
install(TARGETS biofet-adquirir RUNTIME DESTINATION bin)
