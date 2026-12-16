#ifndef BIBLIOTECA_LIVRO_HPP
#define BIBLIOTECA_LIVRO_HPP

#include <string>
#include "biblioteca/contador_de_instancias.hpp"
#include "biblioteca/emprestavel.hpp"
#include "biblioteca/item_acervo.hpp"


class Livro final : public ItemAcervo,
                     public Emprestavel,
                     public contador_de_instancias<Livro> {
public:
    Livro(std::string titulo, int ano, std::string autor);

    std::string tipo() const override;
    std::string detalhe() const override;
    std::string condicao() const override;

    bool emprestar() override;
    void devolver() override;
    bool estaEmprestado() const override;

    const std::string& getAutor() const;

private:
    std::string autor_;
    bool emprestado_;
};

#endif
