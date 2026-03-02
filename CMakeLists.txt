cmake_minimum_required(VERSION 3.30)
project(TPIA2 C)

set(CMAKE_C_STANDARD 11)

add_executable(TPIA2 main.c funcao.h funcao.c algoritmo.c algoritmo.h utils.c utils.h
        pesquisaLocal.c
        pesquisaLocal.h)
