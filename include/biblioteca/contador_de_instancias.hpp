#ifndef BIBLIOTECA_CONTADOR_DE_INSTANCIAS_HPP
#define BIBLIOTECA_CONTADOR_DE_INSTANCIAS_HPP

template <typename T>
class contador_de_instancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    contador_de_instancias() noexcept {
        ++vivos;
        ++criados;
    }

    contador_de_instancias(const contador_de_instancias&) noexcept {
        ++vivos;
        ++criados;
    }

    contador_de_instancias& operator=(const contador_de_instancias&) noexcept = default;

    ~contador_de_instancias() { --vivos; }
};

#endif
