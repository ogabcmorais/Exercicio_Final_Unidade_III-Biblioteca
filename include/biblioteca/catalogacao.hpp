#ifndef BIBLIOTECA_CATALOGACAO_HPP
#define BIBLIOTECA_CATALOGACAO_HPP

#include <memory>
#include <string_view>
#include <variant>

class ItemAcervo;

enum class MotivoRecusa {
    tipo_desconhecido,     // nao e livro, revista nem tese
    campos_faltando,       // numero de campos errado para o tipo
    titulo_vazio,          // todo item catalogado precisa de titulo
    ano_invalido,          // ano nao numerico, ou zero/negativo
    ano_no_futuro,         // ano depois do ano corrente
    edicao_invalida        // revista sem numero de edicao positivo
};

std::string_view descrever(MotivoRecusa motivo);

std::variant<std::unique_ptr<ItemAcervo>, MotivoRecusa>
interpretar_registro(std::string_view registro);

std::unique_ptr<ItemAcervo> exigir_registro(std::string_view registro);

#endif
