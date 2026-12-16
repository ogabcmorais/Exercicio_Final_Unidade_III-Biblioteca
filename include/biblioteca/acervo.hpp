#ifndef BIBLIOTECA_ACERVO_HPP
#define BIBLIOTECA_ACERVO_HPP

#include <cstddef>
#include <memory>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "biblioteca/emprestavel.hpp"
#include "biblioteca/erros.hpp"
#include "biblioteca/item_acervo.hpp"
#include "biblioteca/livro.hpp"

template <typename T>
class AcervoDe : private std::vector<std::unique_ptr<T>> {
    static_assert(std::has_virtual_destructor_v<T>,
                  "AcervoDe<T>: o acervo e dono dos itens (unique_ptr<T>) e os destroi "
                  "pelo tipo T; sem destrutor virtual em T, descartar um item derivado "
                  "destruiria so a parte T (o autor vaza e o contador nao desce)");
    static_assert(std::is_base_of_v<ItemAcervo, T>,
                  "AcervoDe<T>: so se guarda no acervo o que a biblioteca cataloga; "
                  "T precisa derivar de ItemAcervo (titulo, ano e ficha), pois e por "
                  "eles que o acervo busca e imprime os itens");

    using Base = std::vector<std::unique_ptr<T>>;

public:
    explicit AcervoDe(std::string nome) : nome_(std::move(nome)) {}

    using Base::size;
    using Base::empty;
    using Base::cbegin;
    using Base::cend;

    typename Base::const_iterator begin() const { return cbegin(); }
    typename Base::const_iterator end() const { return cend(); }

    const std::string& getNome() const { return nome_; }

    AcervoDe& operator+=(std::unique_ptr<T> item) {
        if (item) {
            this->push_back(std::move(item));
        }
        return *this;
    }

    std::optional<std::size_t> posicao_de(std::string_view titulo) const {
        for (std::size_t i = 0; i < size(); ++i) {
            if ((*this)[i]->getTitulo() == titulo) {
                return i;
            }
        }
        return std::nullopt;
    }

    const T& exigir(std::size_t posicao) const {
        if (posicao >= size()) {
            throw ItemInacessivel(posicao, size());
        }
        return *(*this)[posicao];
    }

    std::string situacao() const {
        if constexpr (std::is_base_of_v<Emprestavel, T>) {
            std::size_t emprestados = 0;
            for (const auto& item : *this) {
                if (item->estaEmprestado()) {
                    ++emprestados;
                }
            }
            return std::to_string(size()) + " itens, " + std::to_string(emprestados) +
                   " emprestados, " + std::to_string(size() - emprestados) +
                   " na estante";
        } else {
            return std::to_string(size()) +
                   " itens catalogados (este acervo nao controla emprestimos)";
        }
    }

private:
    std::string nome_;
};

using Acervo = AcervoDe<ItemAcervo>;      
using Circulacao = AcervoDe<Livro>;       

template <typename T>
std::ostream& operator<<(std::ostream& os, const AcervoDe<T>& acervo) {
    os << "Acervo " << acervo.getNome() << " (" << acervo.size() << " itens)";
    for (const auto& item : acervo) {
        os << "\n - " << *item;
    }
    return os;
}

#endif
