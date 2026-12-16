cmake_minimum_required(VERSION 3.16)
project(biblioteca VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# A4 - a GUI pode ser desligada: cmake -DBIBLIOTECA_GUI=OFF
option(BIBLIOTECA_GUI "Constroi o front-end Qt (biblioteca_gui)" ON)

set(PORTAO_DE_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

# ------------------------------------------------------------------ o nucleo
# So as classes de dominio. Nao conhece o Qt nem o terminal.
add_library(biblioteca
    src/item_acervo.cpp
    src/livro.cpp
    src/revista.cpp
    src/tese.cpp
    src/erros.cpp
    src/catalogacao.cpp
    src/balcao.cpp)
target_include_directories(biblioteca PUBLIC include)
target_compile_options(biblioteca PRIVATE ${PORTAO_DE_AVISOS})

# --------------------------------------------------------------- o terminal
# O template AcervoDe<T> e o contador CRTP vivem so em cabecalhos e sao
# instanciados nos front-ends: o portao vale tambem para eles.
add_executable(biblioteca_terminal
    terminal/main.cpp
    terminal/painel_terminal.cpp)
target_link_libraries(biblioteca_terminal PRIVATE biblioteca)
target_compile_options(biblioteca_terminal PRIVATE ${PORTAO_DE_AVISOS})

# -------------------------------------------------------------------- a GUI
# Tudo o que e do Qt fica dentro deste bloco: com a opcao desligada, o
# find_package nem e chamado e o projeto constroi numa maquina sem Qt.
if(BIBLIOTECA_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(biblioteca_gui
        gui/main.cpp
        gui/janela_biblioteca.hpp
        gui/janela_biblioteca.cpp)

    # Qt6::Widgets e um alvo importado: seus cabecalhos entram como de sistema,
    # e o portao (-Werror) vale so para o nosso codigo.
    target_link_libraries(biblioteca_gui PRIVATE biblioteca Qt6::Widgets)
    target_compile_options(biblioteca_gui PRIVATE ${PORTAO_DE_AVISOS})
    if(WIN32)
        set_target_properties(biblioteca_gui PROPERTIES WIN32_EXECUTABLE ON)
    endif()
endif()
