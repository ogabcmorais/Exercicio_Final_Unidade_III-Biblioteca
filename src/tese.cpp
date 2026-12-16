#include "biblioteca/tese.hpp"
#include <utility>

Tese::Tese(std::string titulo, int ano, std::string autor, std::string orientador)
    : ItemAcervo(std::move(titulo), ano),
      autor_(std::move(autor)),
      orientador_(std::move(orientador)) {}

std::string Tese::tipo() const { return "Tese"; }

std::string Tese::detalhe() const {
    return "autor: " + autor_ + "; orientador: " + orientador_;
}

std::string Tese::condicao() const { return "somente consulta local"; }

const std::string& Tese::getAutor() const { return autor_; }

const std::string& Tese::getOrientador() const { return orientador_; }
