#include "biblioteca/item_acervo.hpp"
#include <ostream>
#include <utility>

ItemAcervo::ItemAcervo(std::string titulo, int ano)
    : titulo_(std::move(titulo)), ano_(ano) {}

const std::string& ItemAcervo::getTitulo() const { return titulo_; }

int ItemAcervo::getAno() const { return ano_; }

std::string ItemAcervo::ficha() const {
    return "[" + tipo() + "] " + titulo_ + " (" + std::to_string(ano_) + ") | " +
           detalhe() + " | " + condicao();
}

std::ostream& operator<<(std::ostream& os, const ItemAcervo& item) {
    return os << item.ficha();
}
