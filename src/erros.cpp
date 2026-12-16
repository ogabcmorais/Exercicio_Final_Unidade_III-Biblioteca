#include "biblioteca/erros.hpp"

#include <string>

namespace {
std::string mensagem_de_registro(MotivoRecusa motivo, std::string_view registro) {
    std::string msg = "registro recusado (";
    msg += descrever(motivo);
    msg += "): \"";
    msg += registro;
    msg += '"';
    return msg;
}

std::string mensagem_de_acesso(std::size_t posicao, std::size_t total) {
    return "nao ha item na posicao " + std::to_string(posicao) +
           " da estante (o acervo tem " + std::to_string(total) + " itens)";
}
}  // namespace

RegistroInvalido::RegistroInvalido(MotivoRecusa motivo, std::string_view registro)
    : ErroBiblioteca(mensagem_de_registro(motivo, registro)), motivo_(motivo) {}

MotivoRecusa RegistroInvalido::motivo() const noexcept { return motivo_; }

ItemInacessivel::ItemInacessivel(std::size_t posicao, std::size_t total)
    : ErroBiblioteca(mensagem_de_acesso(posicao, total)),
      posicao_(posicao),
      total_(total) {}

std::size_t ItemInacessivel::posicao() const noexcept { return posicao_; }

std::size_t ItemInacessivel::total() const noexcept { return total_; }
