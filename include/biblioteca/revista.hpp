#ifndef BIBLIOTECA_REVISTA_HPP
#define BIBLIOTECA_REVISTA_HPP

#include <string>
#include "biblioteca/contador_de_instancias.hpp"
#include "biblioteca/item_acervo.hpp"

class Revista final : public ItemAcervo,
                      public contador_de_instancias<Revista> {
public:
    Revista(std::string titulo, int ano, int edicao);

    std::string tipo() const override;
    std::string detalhe() const override;
    std::string condicao() const override;

    int getEdicao() const;

private:
    int edicao_;
};

#endif
