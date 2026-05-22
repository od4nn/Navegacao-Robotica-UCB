cmake_minimum_required(VERSION 3.28)
project(Navegacao-Robotica C)

set(CMAKE_C_STANDARD 11)

add_executable(Navegacao-Robotica
        caminho.h
        main.c
        25101474.c
)

target_link_libraries(Navegacao-Robotica m) #para a funcao distancia geometricas