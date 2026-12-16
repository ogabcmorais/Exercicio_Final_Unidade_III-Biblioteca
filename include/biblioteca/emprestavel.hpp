#ifndef BIBLIOTECA_EMPRESTAVEL_HPP
#define BIBLIOTECA_EMPRESTAVEL_HPP

class Emprestavel {
public:
    virtual ~Emprestavel() = default;

    virtual bool emprestar() = 0;
    virtual void devolver() = 0;
    virtual bool estaEmprestado() const = 0;
};

#endif
