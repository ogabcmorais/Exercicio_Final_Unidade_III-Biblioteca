#ifndef BIBLIOTECA_ERROS_HPP
#define BIBLIOTECA_ERROS_HPP

#include <cstddef>
#include <stdexcept>
#include <string_view>

#include "biblioteca/catalogacao.hpp"

class ErroBiblioteca : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class RegistroInvalido final : public ErroBiblioteca {
public:
    RegistroInvalido(MotivoRecusa motivo, std::string_view registro);

    MotivoRecusa motivo() const noexcept;

private:
    MotivoRecusa motivo_;
};

class ItemInacessivel final : public ErroBiblioteca {
public:
    ItemInacessivel(std::size_t posicao, std::size_t total);

    std::size_t posicao() const noexcept;
    std::size_t total() const noexcept;

private:
    std::size_t posicao_;
    std::size_t total_;
};

#endif
