#include "painel_terminal.hpp"

#include <ostream>

PainelTerminal::PainelTerminal(std::ostream& saida) : saida_(saida) {}

void PainelTerminal::mostrar_acervo(const Acervo& acervo) {
    saida_ << acervo << '\n';
}

void PainelTerminal::relatar_aceite(const ItemAcervo& item) {
    saida_ << "aceito:   " << item << '\n';
}

void PainelTerminal::relatar_recusa(std::string_view registro, MotivoRecusa motivo) {
    saida_ << "recusado: \"" << registro << "\" -> " << descrever(motivo) << '\n';
}
