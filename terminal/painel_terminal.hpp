#ifndef BIBLIOTECA_PAINEL_TERMINAL_HPP
#define BIBLIOTECA_PAINEL_TERMINAL_HPP

#include <iosfwd>
#include <string_view>

#include "biblioteca/painel.hpp"

// O painel do terminal: implementa a interface de dominio imprimindo num ostream.
class PainelTerminal final : public PainelDoAcervo {
public:
    explicit PainelTerminal(std::ostream& saida);

    void mostrar_acervo(const Acervo& acervo) override;
    void relatar_aceite(const ItemAcervo& item) override;
    void relatar_recusa(std::string_view registro, MotivoRecusa motivo) override;

private:
    std::ostream& saida_;
};

#endif
