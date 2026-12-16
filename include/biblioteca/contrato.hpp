#ifndef BIBLIOTECA_CONTRATO_HPP
#define BIBLIOTECA_CONTRATO_HPP

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <variant>
#include <vector>

#include "biblioteca/acervo.hpp"
#include "biblioteca/balcao.hpp"
#include "biblioteca/catalogacao.hpp"
#include "biblioteca/contador_de_instancias.hpp"
#include "biblioteca/erros.hpp"
#include "biblioteca/emprestavel.hpp"
#include "biblioteca/item_acervo.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/painel.hpp"
#include "biblioteca/revista.hpp"
#include "biblioteca/tese.hpp"


static_assert(std::is_abstract_v<ItemAcervo>,
              "R5: ItemAcervo deve ser abstrata (ao menos uma funcao pura)");


static_assert(std::has_virtual_destructor_v<ItemAcervo>,
              "R5: ItemAcervo deve ter destrutor virtual");


static_assert(!std::is_copy_constructible_v<ItemAcervo>,
              "R5: ItemAcervo nao pode ter construtor de copia");
static_assert(!std::is_copy_assignable_v<ItemAcervo>,
              "R5: ItemAcervo nao pode ter operator= de copia");
static_assert(!std::is_copy_constructible_v<Livro>,
              "R5: Livro nao pode ser copiado (o = delete da base se propaga)");


static_assert(std::is_abstract_v<Emprestavel>,
              "R6: Emprestavel deve ser interface pura (abstrata)");
static_assert(std::has_virtual_destructor_v<Emprestavel>,
              "R6: Emprestavel deve ter destrutor virtual");
static_assert(sizeof(Emprestavel) == sizeof(void*),
              "R6: Emprestavel so pode ter o ponteiro da vtable (nenhum membro de dado)");


static_assert(!std::is_abstract_v<Livro> && std::is_final_v<Livro>,
              "R7: Livro deve ser concreta e final");
static_assert(!std::is_abstract_v<Revista> && std::is_final_v<Revista>,
              "R7: Revista deve ser concreta e final");
static_assert(!std::is_abstract_v<Tese> && std::is_final_v<Tese>,
              "R7: Tese deve ser concreta e final");


static_assert(std::is_convertible_v<Livro*, ItemAcervo*>,
              "R7: Livro deve herdar publicamente de ItemAcervo");
static_assert(std::is_convertible_v<Revista*, ItemAcervo*>,
              "R7: Revista deve herdar publicamente de ItemAcervo");
static_assert(std::is_convertible_v<Tese*, ItemAcervo*>,
              "R7: Tese deve herdar publicamente de ItemAcervo");



static_assert(std::is_base_of_v<ItemAcervo, Livro>,
              "R8: Livro deve derivar da base abstrata ItemAcervo");
static_assert(std::is_base_of_v<Emprestavel, Livro>,
              "R8: Livro deve derivar da interface Emprestavel");
static_assert(std::is_convertible_v<Livro*, Emprestavel*>,
              "R8: a heranca de Emprestavel deve ser publica");

              
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<ItemAcervo>>, Acervo>,
              "R9: Acervo deve derivar do vector<unique_ptr<ItemAcervo>>");
static_assert(!std::is_convertible_v<Acervo*, std::vector<std::unique_ptr<ItemAcervo>>*>,
              "R9: a heranca deve ser privada: Acervo nao pode virar vector");

// ---------------------------------------------------------------- Unidade III

static_assert(!std::is_same_v<AcervoDe<ItemAcervo>, AcervoDe<Livro>>,
              "T1: cada T gera um tipo distinto de acervo");
static_assert(!std::is_convertible_v<Circulacao*, Acervo*> &&
                  !std::is_convertible_v<Acervo*, Circulacao*>,
              "T1: Circulacao e Acervo nao convertem um no outro");

static_assert(std::is_base_of_v<contador_de_instancias<Livro>, Livro>,
              "T4: Livro deve derivar de contador_de_instancias<Livro>");
static_assert(std::is_base_of_v<contador_de_instancias<Revista>, Revista>,
              "T4: Revista deve derivar de contador_de_instancias<Revista>");
static_assert(std::is_base_of_v<contador_de_instancias<Tese>, Tese>,
              "T4: Tese deve derivar de contador_de_instancias<Tese>");
static_assert(!std::is_base_of_v<contador_de_instancias<ItemAcervo>, Livro>,
              "T4: o contador nao pode ser o da base, senao todos contam juntos");

static_assert(!std::has_virtual_destructor_v<contador_de_instancias<Livro>>,
              "T4: o destrutor do contador nao e virtual (nao ha vtable a pagar)");
static_assert(!std::is_destructible_v<contador_de_instancias<Livro>> &&
                  !std::is_default_constructible_v<contador_de_instancias<Livro>>,
              "T4: construtor e destrutor do contador sao protegidos");

static_assert(std::is_base_of_v<std::runtime_error, ErroBiblioteca>,
              "E1: a raiz deriva de std::runtime_error");
static_assert(std::is_base_of_v<ErroBiblioteca, RegistroInvalido> &&
                  std::is_base_of_v<ErroBiblioteca, ItemInacessivel>,
              "E1: as duas folhas derivam da raiz do projeto");
static_assert(std::is_nothrow_copy_constructible_v<RegistroInvalido> &&
                  std::is_nothrow_copy_constructible_v<ItemInacessivel>,
              "E1: copiar a excecao durante o desenrolar nao pode lancar");

static_assert(std::is_enum_v<MotivoRecusa> &&
                  !std::is_convertible_v<MotivoRecusa, int>,
              "E3: MotivoRecusa e um enum class (sem conversao implicita)");
static_assert(std::is_same_v<decltype(descrever(MotivoRecusa{})), std::string_view>,
              "E3: descrever devolve string_view, sem alocar");

// ------------------------------------------------- Unidade III: segundo front-end

static_assert(std::is_abstract_v<PainelDoAcervo> &&
                  std::has_virtual_destructor_v<PainelDoAcervo>,
              "C4: PainelDoAcervo e interface de dominio (abstrata, destrutor virtual)");
static_assert(sizeof(PainelDoAcervo) == sizeof(void*),
              "C4: PainelDoAcervo nao carrega dado: so o ponteiro da vtable");

#endif
