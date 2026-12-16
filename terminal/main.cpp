#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <string_view>
#include <utility>
#include <variant>
#include "biblioteca/acervo.hpp"
#include "biblioteca/balcao.hpp"
#include "biblioteca/catalogacao.hpp"
#include "biblioteca/contrato.hpp"
#include "biblioteca/erros.hpp"
#include "biblioteca/emprestavel.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"
#include "biblioteca/tese.hpp"
#include "painel_terminal.hpp"

namespace {
void secaoAcervoPolimorfico() {
    std::cout << "=== 1. o acervo polimorfico ===\n";

    Acervo central("Biblioteca Central");
    central += std::make_unique<Livro>("Dom Casmurro", 1899, "Machado de Assis");
    central += std::make_unique<Revista>("Ciencia em Pauta", 2025, 12);
    central += std::make_unique<Tese>("Metodos Numericos para Equacoes Diferenciais",
                                      2024, "Ana Souza", "Prof. Carlos Lima");

    for (const auto& item : central) {
        const ItemAcervo* base = item.get();
        std::cout << "- " << base->tipo() << " | " << base->detalhe() << " | "
                  << base->condicao() << '\n';
    }
}

void secaoOperadores() {
    std::cout << "\n=== 2. os operadores ===\n";

    Acervo reserva("Reserva Tecnica");
    std::cout << "itens antes do +=: " << reserva.size() << '\n';

    auto vidas = std::make_unique<Livro>("Vidas Secas", 1938, "Graciliano Ramos");
    Emprestavel& emprestimo = *vidas;       // livro cumpre o contrato (Emprestavel)
    emprestimo.emprestar();
    std::cout << "operator<< em um item: " << *vidas << '\n';

    (reserva += std::move(vidas)) +=
        std::make_unique<Livro>("O Cortico", 1890, "Aluisio Azevedo");
    std::cout << "itens depois do +=: " << reserva.size() << "\n\n";

    std::cout << "operator<< no acervo:\n" << reserva << '\n';
}

void secaoContadores() {
    std::cout << "\n=== 3. os contadores ===\n";
    {
        Livro a("Dom Casmurro", 1899, "Machado de Assis");
        Livro b("Memorias Postumas", 1881, "Machado de Assis");
        Livro c("Capitaes da Areia", 1937, "Jorge Amado");
        std::cout << "dentro do escopo: livros vivos=" << Livro::vivos
                  << " criados=" << Livro::criados << '\n';
    }
    std::cout << "depois do escopo: livros vivos=" << Livro::vivos
              << " criados=" << Livro::criados << '\n';
}

void imprimirContadores(std::string_view quando) {
    std::cout << quando << ": Livro vivos=" << Livro::vivos
              << " criados=" << Livro::criados
              << " | Revista vivos=" << Revista::vivos
              << " criados=" << Revista::criados
              << " | Tese vivos=" << Tese::vivos << " criados=" << Tese::criados << '\n';
}

void secaoTemplates() {
    std::cout << "\n=== 4. os templates ===\n";

    Acervo geral("Catalogo Geral");             // AcervoDe<ItemAcervo>
    geral += std::make_unique<Revista>("Ciencia em Pauta", 2025, 13);
    geral += std::make_unique<Tese>("Grafos e Redes Urbanas", 2023, "Joao Lima",
                                    "Profa. Marta Reis");
    geral += std::make_unique<Tese>("Codigos Corretores de Erros", 2021, "Lia Torres",
                                    "Prof. Paulo Nunes");
    geral += std::make_unique<Livro>("Iracema", 1865, "Jose de Alencar");

    Circulacao balcao("Estante de Circulacao");  // AcervoDe<Livro>
    auto emprestado = std::make_unique<Livro>("O Ateneu", 1888, "Raul Pompeia");
    emprestado->emprestar();
    balcao += std::move(emprestado);
    balcao += std::make_unique<Livro>("Senhora", 1875, "Jose de Alencar");

    std::cout << geral << '\n';
    std::cout << "situacao (AcervoDe<ItemAcervo>): " << geral.situacao() << '\n';
    std::cout << balcao << '\n';
    std::cout << "situacao (AcervoDe<Livro>):      " << balcao.situacao() << '\n';

    std::cout << "\ncontadores do CRTP, um por tipo:\n";
    imprimirContadores("dentro do escopo");
}

void secaoErros() {
    std::cout << "\n=== 5. os erros ===\n";

    BalcaoDeCatalogacao balcao("Importacao de Registros");
    PainelTerminal painel(std::cout);

    std::cout << "-- E3: interpretar_registro (variant), pelo balcao do nucleo --\n";
    for (const std::string_view registro : registros_de_exemplo()) {
        balcao.catalogar(registro, painel);
    }
    const Acervo& importado = balcao.acervo();

    std::cout << "\n-- E2: posicao_de (optional) --\n";
    for (const std::string_view titulo : {std::string_view{"Iracema"},
                                          std::string_view{"Os Sertoes"}}) {
        const std::optional<std::size_t> posicao = importado.posicao_de(titulo);
        if (posicao) {
            std::cout << "\"" << titulo << "\": na posicao " << *posicao << '\n';
        } else {
            std::cout << "\"" << titulo << "\": nullopt (nao esta no acervo)\n";
        }
    }

    std::cout << "\n-- E1: exigir(posicao) (excecao de acesso) --\n";
    std::cout << "exigir(0): " << balcao.exigir(0) << '\n';
    try {
        std::cout << balcao.exigir(5) << '\n';
    } catch (const ItemInacessivel& e) {
        std::cout << "ItemInacessivel: " << e.what() << " [posicao=" << e.posicao()
                  << ", total=" << e.total() << "]\n";
    }

    std::cout << "\n-- E4: o par de promessas, mesma entrada --\n";
    const std::string_view ruim = "revista;Ciencia em Pauta;2025;0";
    std::cout << "entrada: \"" << ruim << "\"\n";

    auto resposta = interpretar_registro(ruim);
    if (auto* motivo = std::get_if<MotivoRecusa>(&resposta)) {
        std::cout << "interpretar_registro -> responde: " << descrever(*motivo) << '\n';
    } else {
        std::cout << "interpretar_registro -> responde: aceito\n";
    }

    try {
        auto item = exigir_registro(ruim);
        std::cout << "exigir_registro      -> devolveu: " << *item << '\n';
    } catch (const RegistroInvalido& e) {
        std::cout << "exigir_registro      -> lancou RegistroInvalido: " << e.what()
                  << " [motivo: " << descrever(e.motivo()) << "]\n";
    } catch (const ErroBiblioteca& e) {
        std::cout << "exigir_registro      -> lancou ErroBiblioteca: " << e.what() << '\n';
    }
}

}  // namespace

int main() {
    secaoAcervoPolimorfico();
    secaoOperadores();
    secaoContadores();
    secaoTemplates();
    imprimirContadores("depois do escopo");
    secaoErros();

    // soma dos contadores de cada tipo do CRTP.
    std::cout << "vivos=" << Livro::vivos + Revista::vivos + Tese::vivos << '\n';
    return 0;
}
