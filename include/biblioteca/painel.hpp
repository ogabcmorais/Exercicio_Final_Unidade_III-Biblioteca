#ifndef BIBLIOTECA_PAINEL_HPP
#define BIBLIOTECA_PAINEL_HPP

#include <string_view>

#include "biblioteca/acervo.hpp"
#include "biblioteca/catalogacao.hpp"
#include "biblioteca/item_acervo.hpp"

class PainelDoAcervo {
public:
    virtual ~PainelDoAcervo() = default;

    // o acervo mudou: mostre-o, lendo da propria colecao
    virtual void mostrar_acervo(const Acervo& acervo) = 0;

    // um registro virou item do acervo
    virtual void relatar_aceite(const ItemAcervo& item) = 0;

    // um registro foi recusado, com o motivo tipado (o texto vem de descrever)
    virtual void relatar_recusa(std::string_view registro, MotivoRecusa motivo) = 0;
};

#endif
