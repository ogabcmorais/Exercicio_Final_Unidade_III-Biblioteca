#include "biblioteca/livro.hpp"
#include <utility>

Livro::Livro(std::string titulo, int ano, std::string autor)
    : ItemAcervo(std::move(titulo), ano),
      autor_(std::move(autor)),
      emprestado_(false) {}

std::string Livro::tipo() const { return "Livro"; }

std::string Livro::detalhe() const { return "autor: " + autor_; }

std::string Livro::condicao() const {
    return emprestado_ ? "emprestado" : "disponivel (emprestimo de 14 dias)";
}

bool Livro::emprestar() {
    if (emprestado_) {
        return false;
    }
    emprestado_ = true;
    return true;
}

void Livro::devolver() { emprestado_ = false; }

bool Livro::estaEmprestado() const { return emprestado_; }

const std::string& Livro::getAutor() const { return autor_; }
