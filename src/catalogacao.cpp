#include "biblioteca/catalogacao.hpp"

#include <charconv>
#include <cstddef>
#include <optional>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include "biblioteca/erros.hpp"
#include "biblioteca/item_acervo.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"
#include "biblioteca/tese.hpp"

namespace {
constexpr int ano_corrente = 2026;

std::vector<std::string_view> separar_campos(std::string_view registro) {
    std::vector<std::string_view> campos;
    std::size_t inicio = 0;
    while (true) {
        const std::size_t fim = registro.find(';', inicio);
        if (fim == std::string_view::npos) {
            campos.push_back(registro.substr(inicio));
            return campos;
        }
        campos.push_back(registro.substr(inicio, fim - inicio));
        inicio = fim + 1;
    }
}

std::optional<int> ler_inteiro(std::string_view campo) {
    int valor = 0;
    const char* const primeiro = campo.data();
    const char* const ultimo = campo.data() + campo.size();
    const auto [fim, erro] = std::from_chars(primeiro, ultimo, valor);
    if (erro != std::errc{} || fim != ultimo) {
        return std::nullopt;
    }
    return valor;
}
}  // namespace

std::string_view descrever(MotivoRecusa motivo) {
    switch (motivo) {
        case MotivoRecusa::tipo_desconhecido:
            return "tipo desconhecido: so livro, revista ou tese";
        case MotivoRecusa::campos_faltando:
            return "numero de campos errado para o tipo";
        case MotivoRecusa::titulo_vazio:
            return "titulo vazio";
        case MotivoRecusa::ano_invalido:
            return "ano invalido";
        case MotivoRecusa::ano_no_futuro:
            return "ano no futuro";
        case MotivoRecusa::edicao_invalida:
            return "edicao invalida";
    }
    return "motivo nao descrito";
}

std::variant<std::unique_ptr<ItemAcervo>, MotivoRecusa>
interpretar_registro(std::string_view registro) {
    const std::vector<std::string_view> campos = separar_campos(registro);
    const std::string_view tipo = campos.front();

    std::size_t esperados = 0;
    if (tipo == "livro" || tipo == "revista") {
        esperados = 4;
    } else if (tipo == "tese") {
        esperados = 5;
    } else {
        return MotivoRecusa::tipo_desconhecido;
    }
    if (campos.size() != esperados) {
        return MotivoRecusa::campos_faltando;
    }

    const std::string_view titulo = campos[1];
    if (titulo.empty()) {
        return MotivoRecusa::titulo_vazio;
    }

    const std::optional<int> ano = ler_inteiro(campos[2]);
    if (!ano || *ano <= 0) {
        return MotivoRecusa::ano_invalido;
    }
    if (*ano > ano_corrente) {
        return MotivoRecusa::ano_no_futuro;
    }

    if (tipo == "livro") {
        return std::make_unique<Livro>(std::string(titulo), *ano, std::string(campos[3]));
    }
    if (tipo == "revista") {
        const std::optional<int> edicao = ler_inteiro(campos[3]);
        if (!edicao || *edicao <= 0) {
            return MotivoRecusa::edicao_invalida;
        }
        return std::make_unique<Revista>(std::string(titulo), *ano, *edicao);
    }
    return std::make_unique<Tese>(std::string(titulo), *ano, std::string(campos[3]),
                                  std::string(campos[4]));
}

std::unique_ptr<ItemAcervo> exigir_registro(std::string_view registro) {
    auto resposta = interpretar_registro(registro);
    if (auto* motivo = std::get_if<MotivoRecusa>(&resposta)) {
        throw RegistroInvalido(*motivo, registro);
    }
    return std::get<std::unique_ptr<ItemAcervo>>(std::move(resposta));
}
