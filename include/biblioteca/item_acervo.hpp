#ifndef BIBLIOTECA_ITEM_ACERVO_HPP
#define BIBLIOTECA_ITEM_ACERVO_HPP

#include <iosfwd>
#include <string>

class ItemAcervo {
public:
    virtual ~ItemAcervo() = default;

    ItemAcervo(const ItemAcervo&) = delete;
    ItemAcervo& operator=(const ItemAcervo&) = delete;

    const std::string& getTitulo() const;
    int getAno() const;

    std::string ficha() const;

    virtual std::string tipo() const = 0;
    virtual std::string detalhe() const = 0;
    virtual std::string condicao() const = 0;

protected:
    ItemAcervo(std::string titulo, int ano);

private:
    std::string titulo_;
    int ano_;
};

std::ostream& operator<<(std::ostream& os, const ItemAcervo& item);

#endif
