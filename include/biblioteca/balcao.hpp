#ifndef BIBLIOTECA_BALCAO_HPP
#define BIBLIOTECA_BALCAO_HPP

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "biblioteca/acervo.hpp"
#include "biblioteca/item_acervo.hpp"
#include "biblioteca/painel.hpp"

class BalcaoDeCatalogacao {
public:
    explicit BalcaoDeCatalogacao(std::string nome);

    bool catalogar(std::string_view registro, PainelDoAcervo& painel);

    void catalogar_ou_lancar(std::string_view registro, PainelDoAcervo& painel);

    const ItemAcervo& exigir(std::size_t posicao) const;

    const Acervo& acervo() const;

private:
    Acervo acervo_;
};

const std::vector<std::string_view>& registros_iniciais();
const std::vector<std::string_view>& registros_de_exemplo();

#endif
