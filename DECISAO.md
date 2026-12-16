# DECISAO.md

## 1. Por que a base e abstrata?

`ItemAcervo` representa "o que a biblioteca cataloga", e não existe item genérico:
ninguém pega da estante "um item". Por isso `tipo()`, `detalhe()` e `condicao()` não
fazem sentido na base - o detalhe de um livro e o autor, o de uma revista e a edição, o
de uma tese e o orientador, e se pode levar para casa depende de qual deles é. Se a base
tivesse corpo padrão (por exemplo, "sem detalhes" e "disponivel"), uma classe nova que
esquecesse de sobrescrever passaria a imprimir fichas falsas sem nenhum aviso; sendo
pura, o compilador obriga cada derivada a responder. A ficha (`ficha()`) e a moldura
da base, e monta o texto chamando essas três puras.

## 2. Por que cada heranca e da forma que e?

- **Publica** (`Livro`, `Revista`, `Tese` -> `ItemAcervo`): cada um *e* um item do acervo
  e pode ser guardado e tratado como tal, sem que o acervo saiba qual é qual.
- **Multipla** (`Livro` -> `ItemAcervo` + `Emprestavel`): o livro é um item do acervo *e*
  cumpre o contrato de empréstimo. Só o livro cumpre: revista e tese são de consulta
  local, entao não herdam `Emprestavel`. Como a interface não tem dado nenhum, não há
  estado duplicado nem ambiguidade.
- **Privada** (`Acervo` -> `std::vector<std::unique_ptr<ItemAcervo>>`): o acervo é *feito*
  *com um vetor*, mas não é um vetor. Repus só `size`, `empty` e os iteradores de
  leitura (`cbegin`/`cend`, e `begin`/`end` const para o `for`). Ficou de fora
  `push_back`, `emplace_back`, `insert`, `erase`, `clear`, `at`, `[]` e os iteradores
  nao-const: ninguém de fora deve inserir no meio do acervo, tirar um item ou trocar o
  ponteiro de um livro (o que o destruiria) sem passar pelas regras do acervo. A única
  porta de entrada é o `+=`, que acrescenta no fim.

## 3. Quem e dono de que?

O `Acervo` e dono de todos os itens que guarda: ele contem `unique_ptr<ItemAcervo>`, e
quando o acervo é destruído, ele destrói cada item. Isso só é seguro porque a base tem
destrutor virtual - sem ele, o `unique_ptr<ItemAcervo>` destruiria só a parte da base.
O item entra no acervo por `operator+=(std::unique_ptr<ItemAcervo>)`, com `std::move`: o
tipo do parâmetro, por valor, diz que a posse está sendo transferida. Quem só percorre
o acervo recebe `const ItemAcervo*`, que apenas observa. O `Livro` e dono do nome do
autor (uma `std::string` por valor, dentro dele). Em relação a Unidade I: lá os
livros viviam fora da biblioteca e ela guardava ponteiros que não eram donos; agora o
acervo e o dono, porque o acervo físico pertence a biblioteca. Livros avulsos (como os
da secao 3 do `main`) existem só no escopo em que foram declarados e morrem com ele.
Não há `new` nem `delete` no código: tudo é criado com `std::make_unique` ou na pilha.

## 4. Por que cada operador e membro ou livre?

- **`operator<<` (livre)**: o lado esquerdo é o `std::ostream`, que não é uma classe
  minha; nao tenho como acrescentar um membro a ele. Por isso é função livre.
- **`operator+=` (membro de `Acervo`)**: o lado esquerdo é o próprio acervo, que é quem
  é alterado, e so um membro enxerga o vetor privado para fazer o `push_back`. Devolve
  `Acervo&`, como o `+=` embutido, então pode ser encadeado entre parênteses.

---

# Unidade III

## 5. Por que a sua classe virou um template?

Porque o acervo ia ser escrito duas vezes. A biblioteca tem o catalogo geral, que guarda
livros, revistas e teses, e passou a ter a estante de circulacao, que so guarda livros,
porque so o livro sai por emprestimo. Sem o template eu teria copiado o `Acervo` inteiro
para uma `Circulacao` trocando `ItemAcervo` por `Livro`: o `+=`, o `operator<<`, a busca
por titulo e o acesso por posicao, todos iguais, mudando so o tipo. E qualquer outra estante
especializada (so de teses, por exemplo) seria a terceira copia. Agora e um
`AcervoDe<T>` so, com `using Acervo = AcervoDe<ItemAcervo>` e
`using Circulacao = AcervoDe<Livro>`. O que muda de um para o outro (saber quantos
estao emprestados) ficou num `if constexpr`, e nao numa segunda classe. E na
circulacao o tipo garante que uma revista nao entra: `balcao += make_unique<Revista>(...)`
nao compila.

## 6. Qual a razao de dominio de cada restricao?

- **`std::has_virtual_destructor_v<T>`**: o acervo e dono dos itens e os destroi
  pelo tipo `T`, quando ele proprio morre. Se `T` nao tivesse destrutor virtual, descartar
  uma tese guardada como `T` destruiria so a parte `T`: o nome do autor e do orientador
  vazariam e o contador `Tese::vivos` nunca desceria, ou seja, a biblioteca "perderia"
  o item sem dar baixa. Hoje toda derivada de `ItemAcervo` ja satisfaz isso, mas a
  restricao e sobre a posse, e continua valendo se a base mudar.
- **`std::is_base_of_v<ItemAcervo, T>`**: so entra no acervo o que a biblioteca
  cataloga. A busca (`posicao_de`) compara o titulo, e o `operator<<` imprime a ficha;
  as duas vem de `ItemAcervo`. Um `AcervoDe<Emprestavel>` seria uma "estante" de coisas
  que podem ser emprestadas mas nao tem titulo nem ano, isto e, nao se pode procurar
  nem listar nada nela. E a quebra 1 abaixo: `Emprestavel` passa na primeira restricao
  (tem destrutor virtual) e e barrada pela segunda.

## 7. Por que cada operacao de erro tem a forma que tem?

- **`std::optional` em `posicao_de(titulo)`**: quem pergunta se um titulo esta no acervo
  pode seguir sem a resposta: se nao esta, o bibliotecario diz "nao temos" e pronto. A
  ausencia e uma resposta normal da busca, nao uma falha, e o motivo e um so (nao esta
  la). Quem chama so precisa testar se veio algo.
- **`std::variant<unique_ptr<ItemAcervo>, MotivoRecusa>` em `interpretar_registro`**:
  quem importa registros de catalogacao precisa do motivo para escolher o caminho: um
  `ano_no_futuro` ou um `titulo_vazio` volta para quem digitou corrigir; um
  `tipo_desconhecido` (um mapa, por exemplo) vai para outro setor, que nao e o acervo.
  O `enum class` faz o compilador cobrar quando um motivo novo aparece (quebra 3).
- **Excecao em `exigir_registro` e em `exigir(posicao)`**: estas funcoes prometem devolver
  um item. Se o registro nao serve, ou a posicao da estante nao existe, nao ha item nenhum
  para devolver e nao ha caminho a escolher no ponto da chamada: quem chamou contava com
  o item. Entao a pilha desenrola ate quem sabe tratar. As duas folhas separam o porque:
  `RegistroInvalido` e de conteudo (o registro existe e nao serve; guarda o `motivo()`),
  `ItemInacessivel` e de acesso (nao deu para chegar no item; guarda `posicao()` e
  `total()`). Nenhuma das duas tem `std::string` como membro: a mensagem vai para o
  `std::runtime_error`, e copiar a excecao nao lanca (isso esta no `contrato.hpp`).

A mesma entrada ruim, `"revista;Ciencia em Pauta;2025;0"`, da `edicao invalida` em
`interpretar_registro` e lanca `RegistroInvalido` em `exigir_registro`, e isso nao e
incoerencia: a primeira promete responder se o registro serve, e responde que nao; a
segunda promete devolver uma revista, e nao tem o que devolver. A forma do erro segue a
promessa da assinatura. `exigir_registro` nao valida de novo: chama
`interpretar_registro` e so converte a recusa em excecao.

## 8. Por que a base do CRTP nao e virtual, e por que o construtor e protegido?

`contador_de_instancias<T>` nao e um "tipo de item" da biblioteca: ninguem guarda um
`contador_de_instancias<Livro>*`, ninguem chama nada nele por ponteiro, e ninguem destroi
um livro atraves dele. Quem destroi o livro e o `unique_ptr<ItemAcervo>` do acervo, pelo
destrutor virtual de `ItemAcervo`. Como nao ha polimorfismo, um destrutor virtual so
acrescentaria um ponteiro de vtable a mais em cada item, sem servir para nada. O construtor
e o destrutor sao protegidos porque um contador sozinho nao faz sentido: so existe como
parte de um `Livro`, de uma `Revista` ou de uma `Tese`. Isso impede criar um contador
avulso (que contaria um objeto que nao e item) e impede destruir um item pelo ponteiro
do contador (que, sem destrutor virtual, seria destruicao parcial). O destrutor protegido
e o que torna seguro ele nao ser virtual. O argumento do template e o proprio tipo
(`contador_de_instancias<Livro>`, `<Revista>`, `<Tese>`), e o `contrato.hpp` afirma isso
para cada concreta: se alguem escrever `contador_de_instancias<ItemAcervo>`, o projeto
nao compila, em vez de os contadores passarem a mentir juntos.

## O que o compilador disse

As tres quebras foram feitas de proposito, compiladas com `make` (g++ 13.3, portao com
`-Werror`) e desfeitas. Nenhuma esta no codigo da v2.0.

### Quebra 1 - instanciar o template com um `T` proibido

Acrescentei em `secaoTemplates()`, no `main.cpp`:
`AcervoDe<Emprestavel> proibido("Fila de Devolucao");`

Disparou o **segundo** `static_assert` de `AcervoDe<T>` (`is_base_of_v<ItemAcervo, T>`).
O primeiro passou, porque `Emprestavel` tem destrutor virtual.

```
In file included from src/main.cpp:8:
include/biblioteca/acervo.hpp: In instantiation of 'class AcervoDe<Emprestavel>':
src/main.cpp:85:35:   required from here
include/biblioteca/acervo.hpp:33:24: error: static assertion failed: AcervoDe<T>: so se guarda no acervo o que a biblioteca cataloga; T precisa derivar de ItemAcervo (titulo, ano e ficha), pois e por eles que o acervo busca e imprime os itens
   33 |     static_assert(std::is_base_of_v<ItemAcervo, T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~
include/biblioteca/acervo.hpp:33:24: note: 'std::is_base_of_v<ItemAcervo, Emprestavel>' evaluates to false
gmake[2]: *** [CMakeFiles/biblioteca_demo.dir/build.make:76: CMakeFiles/biblioteca_demo.dir/src/main.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:111: CMakeFiles/biblioteca_demo.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
```

### Quebra 2 - trocar `if constexpr` por `if` em `AcervoDe<T>::situacao()`

Troquei `if constexpr (std::is_base_of_v<Emprestavel, T>)` por
`if (std::is_base_of_v<Emprestavel, T>)`.

O ramo do `Emprestavel` deixou de valer para `T = ItemAcervo` (o `Acervo` geral): com `if`
comum os dois ramos sao compilados para todo `T`, e `ItemAcervo` nao tem `estaEmprestado()`.
Para `T = Livro` (a `Circulacao`) os dois ramos continuam valendo, por isso o erro so
aparece na instanciacao com `ItemAcervo`.

```
In file included from src/main.cpp:8:
include/biblioteca/acervo.hpp: In instantiation of 'std::string AcervoDe<T>::situacao() const [with T = ItemAcervo; std::string = std::__cxx11::basic_string<char>]':
src/main.cpp:92:71:   required from here
include/biblioteca/acervo.hpp:88:27: error: 'class ItemAcervo' has no member named 'estaEmprestado'
   88 |                 if (item->estaEmprestado()) {
      |                     ~~~~~~^~~~~~~~~~~~~~
gmake[2]: *** [CMakeFiles/biblioteca_demo.dir/build.make:76: CMakeFiles/biblioteca_demo.dir/src/main.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:111: CMakeFiles/biblioteca_demo.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
```

### Quebra 3 - acrescentar um motivo ao `enum class MotivoRecusa` sem trata-lo

Acrescentei `autor_vazio` ao `MotivoRecusa` (em `catalogacao.hpp`) sem um `case` em
`descrever()`. O aviso e o `-Wswitch` (do `-Wall`), que o `-Werror` transforma em erro:

```
src/catalogacao.cpp: In function 'std::string_view descrever(MotivoRecusa)':
src/catalogacao.cpp:48:12: error: enumeration value 'autor_vazio' not handled in switch [-Werror=switch]
   48 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
gmake[2]: *** [CMakeFiles/biblioteca.dir/build.make:146: CMakeFiles/biblioteca.dir/src/catalogacao.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:85: CMakeFiles/biblioteca.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
```

# Unidade III — o segundo front-end

A partir da v3.0 o projeto tem tres partes, em pastas separadas:

| Parte | Onde | Conhece |
|---|---|---|
| o nucleo (`biblioteca`, biblioteca estatica) | `include/biblioteca/` e `src/` | so a STL |
| o terminal (`biblioteca_terminal`) | `terminal/` | o nucleo e o `std::cout` |
| a GUI (`biblioteca_gui`) | `gui/` | o nucleo e o Qt 6 Widgets |

`grep -rn "Q" include src` nao encontra nada: nenhum `#include <Q...>`, nenhum tipo do
Qt e nenhum `QString` no nucleo. O texto do nucleo e `std::string`/`std::string_view`;
a conversao para `QString` acontece em duas funcoes do `gui/janela_biblioteca.cpp`
(`para_qt` e `do_qt`), e em nenhum outro lugar.

## 9. O que mudou de lugar no seu codigo para que a GUI fosse possivel?

Saiu do `main` do terminal a decisao de catalogar. Na v2.0, a secao 5 do `main.cpp`
tinha o laco que chamava `interpretar_registro`, testava o `variant` e, se veio item,
fazia `importado += std::move(item)`: isso e regra da biblioteca (o que entra no acervo
e quando), e nao do terminal, que so deveria dizer o resultado. Essa decisao virou
`BalcaoDeCatalogacao::catalogar` (e `catalogar_ou_lancar`, o caminho da excecao), no
nucleo; a lista de registros de exemplo, que era um array local do `main`, virou
`registros_de_exemplo()`, tambem no nucleo. O que o `main` fazia com o resultado
(imprimir "aceito"/"recusado") nao foi para o nucleo: virou a interface de dominio
`PainelDoAcervo`, que o balcao chama e que cada front-end implementa (`PainelTerminal`
imprime; `JanelaBiblioteca` preenche a lista e o status). O `main.cpp` tambem mudou de
pasta, de `src/` para `terminal/`, para que `include/` e `src/` sejam so o nucleo. Uma
coisa nao precisou mudar: `descrever(MotivoRecusa)` ja estava no nucleo desde a v2.0, e
por isso a janela nao precisou de um segundo `switch` (C2).

## 10. Como se liga e desliga a GUI, e o que acontece com o find_package quando ela esta desligada?

A opcao e `BIBLIOTECA_GUI` (padrao `ON`), declarada com `option()` no `CMakeLists.txt`.

```
# GUI ligada: dois executaveis, build/biblioteca_terminal e build/biblioteca_gui
cmake -S . -B build -DBIBLIOTECA_GUI=ON
cmake --build build            # ou simplesmente: make

# GUI desligada: so o nucleo e o terminal, o Qt nao e procurado
cmake -S . -B build-sem-gui -DBIBLIOTECA_GUI=OFF
cmake --build build-sem-gui    # ou simplesmente: make sem_gui
```

O `find_package(Qt6 ...)`, o `set(CMAKE_AUTOMOC ON)` e o `add_executable(biblioteca_gui
...)` estao todos dentro de `if(BIBLIOTECA_GUI)`. Desligada, o CMake nem entra no bloco:
o `find_package` nao e chamado, e o Qt nao e procurado. Conferi de duas formas: rodando a
configuracao com `--trace-expand` (nenhuma linha de `find_package` aparece) e escondendo
o diretorio de configuracao do Qt (`.../cmake/Qt6`) da maquina: `make sem_gui` construiu o
nucleo e o terminal normalmente, e `make` (GUI ligada) falhou no `find_package`, como
deveria. Usei duas pastas de build diferentes porque o valor da opcao fica gravado no
`CMakeCache.txt` de cada pasta.

## 11. O Qt cria widgets com new e voce nao escreve delete. Isso contradiz o que voce aprendeu sobre posse?

Nao contradiz: sao duas disciplinas de posse, cada uma do seu lado da fronteira. Do
lado do Qt, a `JanelaBiblioteca` (criada na pilha do `main` da GUI, sem pai) e a raiz da
arvore de objetos: cada widget e criado com `new` passando `this` como pai, e o
`QVBoxLayout` tambem recebe a janela como pai; o layout reparenta os widgets e e dono
das duas `QHBoxLayout` aninhadas. Quando a janela morre, o destrutor do `QObject` apaga os
filhos: o `delete` existe, so que escrito uma vez dentro do Qt. Os ponteiros crus que a
janela guarda (`lista_`, `status_`...) apenas observam. Do lado do nucleo, vale o
`unique_ptr`: a janela tem o `BalcaoDeCatalogacao` como membro por valor, o balcao tem o
`Acervo`, e o acervo e dono de cada item por `unique_ptr<ItemAcervo>`. A fronteira e
`mostrar_acervo(const Acervo&)`: ela le cada item por referencia `const`, cria um
`QListWidgetItem` com a copia do texto da `ficha()`, e esse `QListWidgetItem` passa a ser
da `QListWidget`. Nenhuma posse atravessa: o Qt nunca ve um `ItemAcervo*` para apagar, e o
nucleo nunca ve um widget.

## 12. O Qt proibe duas bases QObject em vez de resolve-las com heranca virtual. Por que?

Porque um `QObject` e uma identidade, e nao so um conjunto de dados: ele tem um nome, um
pai, uma lista de filhos e um conjunto de conexoes de sinais e slots. Um `RotuloDuplo`
(quebra 3) com duas bases `QObject` teria duas dessas identidades num objeto so: dois pais
possiveis, duas listas de filhos, dois `destroyed` a que se conectar. Ao apagar o pai de uma
das metades, o objeto inteiro morre ou so metade dele? Um `connect` a "este rotulo" liga em
qual das duas? A pergunta "quem e este widget" deixa de ter resposta, e isso e um problema
de dominio, nao de sintaxe. A heranca virtual resolveria a ambiguidade do compilador
fundindo os dois `QObject` num so, mas nao o problema de dominio: `QWidget` e `QLabel` sao,
cada um, um widget inteiro, que se supoe o unico dono daquele `QObject`; e todo `QObject` do
framework passaria a pagar o custo de uma base virtual para viabilizar um objeto que nao
deveria existir. Por isso o Qt aceita uma unica base `QObject`, a primeira, e deixa as
demais bases para interfaces sem identidade, como o `PainelDoAcervo` da `JanelaBiblioteca`,
que nao tem nenhum dado (o `contrato.hpp` afirma que ele e so o ponteiro da vtable).

## O que o compilador disse — o segundo front-end

As tres quebras foram feitas de proposito na minha maquina (Windows, MSYS2 UCRT64,
g++ 16.2.0, Qt 6.12.1, CMake com Ninja, portao com `-Werror`), cada uma construida com
`make` a partir de uma pasta `build/` limpa (`make limpa`) e desfeita em seguida. Nenhuma
esta no codigo da v3.0. Abaixo, a saida do terminal a partir da etapa que falhou; retirei
apenas a linha de comando completa do compilador/ligador, que vem logo depois de `FAILED:`.

### Quebra 1 - desligar o AUTOMOC

Comentei a linha `set(CMAKE_AUTOMOC ON)` dentro do `if(BIBLIOTECA_GUI)`.

Todos os `.cpp` compilaram; o erro e da **ligacao** (`ld.exe`, na etapa `Linking CXX
executable biblioteca_gui.exe`), e nao da compilacao. O `Q_OBJECT` declara `metaObject()`,
`qt_metacast()` e `qt_metacall()` como virtuais; quem os define e o `moc_janela_biblioteca.cpp`,
que sem o AUTOMOC nunca e gerado (repare que a etapa `Automatic MOC` nem aparece). Sem a
definicao dessas virtuais, o compilador nao emite a vtable de `JanelaBiblioteca`, e o
ligador nao a encontra.

```
[14/14] Linking CXX executable biblioteca_gui.exe
FAILED: [code=1] biblioteca_gui.exe 
C:/msys64/ucrt64/bin/../lib/gcc/x86_64-w64-mingw32/16.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: CMakeFiles/biblioteca_gui.dir/gui/main.cpp.obj:main.cpp:(.rdata$.refptr._ZTV16JanelaBiblioteca[.refptr._ZTV16JanelaBiblioteca]+0x0): undefined reference to `vtable for JanelaBiblioteca'
collect2.exe: error: ld returned 1 exit status
ninja: build stopped: subcommand failed.
make: *** [Makefile:11: all] Error 1
```

### Quebra 2 - inverter a ordem das bases do C4

Troquei, em `gui/janela_biblioteca.hpp`,
`class JanelaBiblioteca final : public QWidget, public PainelDoAcervo` por
`class JanelaBiblioteca final : public PainelDoAcervo, public QWidget`.

Quatro erros, todos dentro do codigo gerado (`moc_janela_biblioteca.cpp`), e nao no meu: o
moc trata a **primeira** base como a superclasse do Qt e procura nela `staticMetaObject`,
`qt_metacast` e `qt_metacall`, que `PainelDoAcervo` nao tem. A primeira mensagem e
`error: 'staticMetaObject' is not a member of 'PainelDoAcervo'`; a segunda e consequencia
dela (o argumento do template `link<...>` ficou invalido).

```
[12/16] Automatic MOC for target biblioteca_gui
[13/16] Building CXX object CMakeFiles/biblioteca_gui.dir/biblioteca_gui_autogen/mocs_compilation.cpp.obj
FAILED: [code=1] CMakeFiles/biblioteca_gui.dir/biblioteca_gui_autogen/mocs_compilation.cpp.obj 
In file included from C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/mocs_compilation.cpp:2:
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp:64:50: error: 'staticMetaObject' is not a member of 'PainelDoAcervo'
   64 |     QMetaObject::SuperData::link<PainelDoAcervo::staticMetaObject>(),
      |                                                  ^~~~~~~~~~~~~~~~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp:64:67: error: no matching function for call to 'QMetaObject::SuperData::link<<expression error> >()'
   64 |     QMetaObject::SuperData::link<PainelDoAcervo::staticMetaObject>(),
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
  • there is 1 candidate
In file included from C:/msys64/ucrt64/include/qt6/QtGui/qwindowdefs.h:9,
                 from C:/msys64/ucrt64/include/qt6/QtWidgets/qwidget.h:9,
                 from C:/msys64/ucrt64/include/qt6/QtWidgets/QWidget:1,
                 from C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/gui/janela_biblioteca.hpp:4,
                 from C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp:9:
    • candidate 1: 'template<const QMetaObject& MO> static constexpr QMetaObject::SuperData QMetaObject::SuperData::link()'
      C:/msys64/ucrt64/include/qt6/QtCore/qobjectdefs.h:603:69:
        603 |         template <const QMetaObject &MO> static constexpr SuperData link()
            |                                                                     ^~~~
      • template argument deduction/substitution failed:
        • error: template argument 1 is invalid
          C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp:64:67:
             64 |     QMetaObject::SuperData::link<PainelDoAcervo::staticMetaObject>(),
                |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp: In member function 'virtual void* JanelaBiblioteca::qt_metacast(const char*)':
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp:99:28: error: 'qt_metacast' is not a member of 'PainelDoAcervo'
   99 |     return PainelDoAcervo::qt_metacast(_clname);
      |                            ^~~~~~~~~~~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp: In member function 'virtual int JanelaBiblioteca::qt_metacall(QMetaObject::Call, int, void**)':
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_janela_biblioteca.cpp:104:27: error: 'qt_metacall' is not a member of 'PainelDoAcervo'
  104 |     _id = PainelDoAcervo::qt_metacall(_c, _id, _a);
      |                           ^~~~~~~~~~~
[14/16] Building CXX object CMakeFiles/biblioteca_gui.dir/gui/main.cpp.obj
[15/16] Building CXX object CMakeFiles/biblioteca_gui.dir/gui/janela_biblioteca.cpp.obj
ninja: build stopped: subcommand failed.
make: *** [Makefile:11: all] Error 1
```

### Quebra 3 - uma classe derivando de duas classes do Qt

Criei `gui/rotulo_duplo.hpp` com `class RotuloDuplo : public QWidget, public QLabel { Q_OBJECT };`
e o acrescentei aos fontes de `biblioteca_gui`.

Sao mensagens de duas origens. A do **moc** (linha `AutoMoc:`, na etapa `Automatic MOC`) e
um aviso sobre o modelo de objetos do Qt: `Class RotuloDuplo inherits from two QObject
subclasses QWidget and QLabel. This is not supported!` - o moc nao para e gera o codigo
assim mesmo. As do **compilador** vem depois, ao compilar esse codigo gerado, e sao sobre a
linguagem: `'QObject' is an ambiguous base of 'RotuloDuplo'` - ha dois subobjetos `QObject`
(um vindo de `QWidget`, outro de `QLabel` -> `QFrame` -> `QWidget`) e `QObject::d_ptr` nao
diz qual dos dois. E o diamante da prova. Antes delas, o g++ avisa que a base direta
`QWidget` ficou inacessivel por ambiguidade (`-Winaccessible-base`), aviso que o `-Werror`
transforma em erro.

```
[12/16] Automatic MOC for target biblioteca_gui
AutoMoc: C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/gui/rotulo_duplo.hpp:10:1: warning: Class RotuloDuplo inherits from two QObject subclasses QWidget and QLabel. This is not supported!
[13/16] Building CXX object CMakeFiles/biblioteca_gui.dir/biblioteca_gui_autogen/mocs_compilation.cpp.obj
FAILED: [code=1] CMakeFiles/biblioteca_gui.dir/biblioteca_gui_autogen/mocs_compilation.cpp.obj 
In file included from C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:9,
                 from C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/mocs_compilation.cpp:3:
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/gui/rotulo_duplo.hpp:8:7: error: direct base 'QWidget' inaccessible in 'RotuloDuplo' due to ambiguity [-Werror=inaccessible-base]
    8 | class RotuloDuplo : public QWidget, public QLabel {
      |       ^~~~~~~~~~~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp: In static member function 'static void RotuloDuplo::qt_static_metacall(QObject*, QMetaObject::Call, int, void**)':
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:66:45: error: 'QObject' is an ambiguous base of 'RotuloDuplo'
   66 |     auto *_t = static_cast<RotuloDuplo *>(_o);
      |                                             ^
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp: In member function 'virtual const QMetaObject* RotuloDuplo::metaObject() const':
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:75:21: error: 'QObject' is an ambiguous base of 'RotuloDuplo'
   75 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
      |                     ^~~~~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:75:50: error: 'QObject' is an ambiguous base of 'RotuloDuplo'
   75 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
      |                                                  ^~~~~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp: In member function 'virtual void* RotuloDuplo::qt_metacast(const char*)':
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:85:32: error: 'QWidget' is an ambiguous base of 'RotuloDuplo'
   85 |     return QWidget::qt_metacast(_clname);
      |            ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp: In member function 'virtual int RotuloDuplo::qt_metacall(QMetaObject::Call, int, void**)':
C:/Users/bielg/OneDrive/Desktop/POO_Biblioteca_v3.0/POO_Biblioteca_v3.0/POO_Biblioteca/build/biblioteca_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:90:31: error: 'QWidget' is an ambiguous base of 'RotuloDuplo'
   90 |     _id = QWidget::qt_metacall(_c, _id, _a);
      |           ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~~~~~
cc1plus.exe: all warnings being treated as errors
[14/16] Building CXX object CMakeFiles/biblioteca_gui.dir/gui/main.cpp.obj
[15/16] Building CXX object CMakeFiles/biblioteca_gui.dir/gui/janela_biblioteca.cpp.obj
ninja: build stopped: subcommand failed.
make: *** [Makefile:11: all] Error 1
```

## Uso de assistente de IA

- **Qual**: Claude (Anthropic), em conversa de chat.

- **Para que**: Ajuda de como estruturar o repositório a partir do tema da Unidade I (
  `CMakeLists.txt`, `Makefile`, cabecalhos e implementacoes das classes, `main.cpp`,
  `contrato.hpp`), rascunho do `README.md` e organização do texto deste arquivo. Também pedi para ele compilar e rodar
  o projeto no ambiente dele (g++ 13, `make verifica` passando, mais ASan/UBSan).

- **O que errou ou ficou fraco**:
  - A primeira versao do contrato tinha a afirmacao `!is_copy_constructible_v<ItemAcervo>`
    sozinha. Ela é fraca: para uma classe abstrata ela é sempre verdadeira, mesmo sem
    `= delete`. Isto foi percebido ao testar o contrato de propósito quebrado (retirando
    os `= delete` da base: essa afirmação continuou passando). Foram acrescentadas
    `!is_copy_assignable_v<ItemAcervo>` e `!is_copy_constructible_v<Livro>`, que falham
    quando o `= delete` some.

- **Unidade III**: usei o Claude (Anthropic) para implementar o exercicio a partir do
  projeto da Unidade II: o template `AcervoDe<T>`, o contador CRTP, a hierarquia de
  excecoes, a catalogacao com `variant`, as secoes 4 e 5 do `main`, as afirmacoes novas do
  `contrato.hpp` e o rascunho das respostas 5 a 8. As tres quebras foram feitas e
  compiladas de verdade, e as mensagens acima sao a saida do terminal. Conferi os tres
  erros que o enunciado aponta: nao ha `concepts` (C++17 puro), o template nao tem `.cpp`,
  e nao ha `std::visit` (o `variant` e tratado com `std::get_if`, que cobre os dois casos).
- **O que errou ou ficou fraco na Unidade III**:
  - A primeira versao do `main` criava uma `Revista` e uma `Tese` cada, e os contadores
    das duas imprimiam os mesmos numeros (`vivos=1 criados=2`). Nao era o erro do
    `contador_de_instancias<base>` (os tipos eram distintos), mas na saida nao dava para
    distinguir. Acrescentei uma segunda tese para os numeros ficarem diferentes, e afirmacoes
    no `contrato.hpp` que provam que cada concreta usa o proprio tipo como argumento.
  - O template so e compilado onde e instanciado (no `main.cpp`), e o portao de avisos
    estava so na biblioteca. Sem estender o portao ao executavel, o `AcervoDe<T>` ficaria
    fora do `-Werror`. O `CMakeLists.txt` agora aplica o portao aos dois alvos.

- **O que nao foi feito**: os dois bonus (heranca virtual e `shared_ptr`/`weak_ptr`) ficaram
  de fora.

- **Unidade III, o segundo front-end**: usei o Claude (Anthropic) para separar o projeto
  em nucleo, terminal e GUI (`BalcaoDeCatalogacao`, `PainelDoAcervo`, `PainelTerminal`,
  `JanelaBiblioteca`), reescrever o `CMakeLists.txt` com a opcao `BIBLIOTECA_GUI` e o
  `Makefile` com `make sem_gui`, testar as tres quebras no ambiente dele e rascunhar as respostas 9 a 12. As mensagens que estao no DECISAO foram refeitas por mim, na minha maquina (MSYS2, g++ 16.2.0, Qt 6.12.1). Ele instalou o `qt6-base-dev` no ambiente dele (Ubuntu 24.04, Qt 6.4.2), construiu as duas
  configuracoes, rodou o `grep` por `Q` no nucleo e abriu a janela num servidor X virtual
  para testar entradas invalidas.
- **O que errou ou ficou fraco no segundo front-end**:
  - Conferi os tres erros que o enunciado aponta: os `connect` usam ponteiro-para-membro
    (nenhum `SIGNAL()`/`SLOT()`); o `set(CMAKE_AUTOMOC ON)` esta no `CMakeLists.txt`,
    dentro do bloco condicional; e nao ha `QString` no nucleo.
  - A primeira versao do `painel.hpp` tinha um comentario citando "a janela Qt". Nao era
    codigo, mas o `grep` por `Q` acusava o nucleo; o comentario foi reescrito sem mencionar
    o front-end. Pelo mesmo motivo os registros de exemplo, que vieram do `main` para o
    nucleo, trocaram "Quincas Borba" por "Iracema".
  - Ele tentou afirmar no `contrato.hpp` que o `BalcaoDeCatalogacao` nao e copiavel, e o
    `static_assert` falhou: `is_copy_constructible` olha so a declaracao do construtor de
    copia do `vector`, que existe mesmo quando copiar um `unique_ptr` nao compilaria. A
    afirmacao foi retirada; ficaram as do `PainelDoAcervo`.

