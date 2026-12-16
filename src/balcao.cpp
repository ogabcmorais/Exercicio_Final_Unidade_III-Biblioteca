#include "biblioteca/balcao.hpp"

#include <memory>
#include <utility>
#include <variant>

#include "biblioteca/catalogacao.hpp"

BalcaoDeCatalogacao::BalcaoDeCatalogacao(std::string nome) : acervo_(std::move(nome)) {}

bool BalcaoDeCatalogacao::catalogar(std::string_view registro, PainelDoAcervo& painel) {
    auto resposta = interpretar_registro(registro);
    if (const auto* motivo = std::get_if<MotivoRecusa>(&resposta)) {
        painel.relatar_recusa(registro, *motivo);
        return false;
    }
    auto& item = std::get<std::unique_ptr<ItemAcervo>>(resposta);
    const ItemAcervo& aceito = *item;   // observa; a posse vai para o acervo abaixo
    acervo_ += std::move(item);
    painel.relatar_aceite(aceito);
    painel.mostrar_acervo(acervo_);
    return true;
}

void BalcaoDeCatalogacao::catalogar_ou_lancar(std::string_view registro,
                                              PainelDoAcervo& painel) {
    std::unique_ptr<ItemAcervo> item = exigir_registro(registro);  // pode lancar
    const ItemAcervo& aceito = *item;
    acervo_ += std::move(item);
    painel.relatar_aceite(aceito);
    painel.mostrar_acervo(acervo_);
}

const ItemAcervo& BalcaoDeCatalogacao::exigir(std::size_t posicao) const {
    return acervo_.exigir(posicao);
}

const Acervo& BalcaoDeCatalogacao::acervo() const { return acervo_; }

const std::vector<std::string_view>& registros_iniciais() {
    static const std::vector<std::string_view> registros = {
        "livro;Dom Casmurro;1899;Machado de Assis",
        "revista;Ciencia em Pauta;2025;12",
        "tese;Grafos e Redes Urbanas;2023;Joao Lima;Profa. Marta Reis",
    };
    return registros;
}

const std::vector<std::string_view>& registros_de_exemplo() {
    static const std::vector<std::string_view> registros = {
        "livro;Iracema;1865;Jose de Alencar",
        "revista;Ciencia em Pauta;2025;0",
        "mapa;Paraiba 1900;1900",
        "tese;Algebra Linear Aplicada;2027;Ana Souza;Prof. Carlos Lima",
        "livro;;1934;Graciliano Ramos",
        "livro;A Bagaceira;mil novecentos;Jose Americo de Almeida",
        "tese;Topologia;2020;Pedro Alves",
    };
    return registros;
}
