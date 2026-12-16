#include "biblioteca/revista.hpp"
#include <utility>

Revista::Revista(std::string titulo, int ano, int edicao)
    : ItemAcervo(std::move(titulo), ano), edicao_(edicao) {}

std::string Revista::tipo() const { return "Revista"; }

std::string Revista::detalhe() const {
    return "edicao n. " + std::to_string(edicao_);
}

std::string Revista::condicao() const { return "somente consulta local"; }

int Revista::getEdicao() const { return edicao_; }
