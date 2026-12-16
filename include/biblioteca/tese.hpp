#ifndef BIBLIOTECA_TESE_HPP
#define BIBLIOTECA_TESE_HPP

#include <string>
#include "biblioteca/contador_de_instancias.hpp"
#include "biblioteca/item_acervo.hpp"

class Tese final : public ItemAcervo,
                   public contador_de_instancias<Tese> {
public:
    Tese(std::string titulo, int ano, std::string autor, std::string orientador);

    std::string tipo() const override;
    std::string detalhe() const override;
    std::string condicao() const override;

    const std::string& getAutor() const;
    const std::string& getOrientador() const;

private:
    std::string autor_;
    std::string orientador_;
};

#endif
