# Biblioteca - Programacao Orientada a Objetos (UFPB, 2026.2)
## Aluno: Gabriel Costa Morais || Matrícula: 20250114526

Trabalho pratico da Unidade II, continuado no exercicio pratico da Unidade III (tag `v2.0`) e no exercicio pratico final da Unidade III, o segundo front-end em Qt (tag `v3.0`). Tema herdado da Unidade I: uma **biblioteca** que
guarda um acervo de itens catalogados. Na Unidade I o acervo era um conjunto de
livros com autor, e o sistema contava quantos livros existiam. Aqui o dominio
cresceu para o que uma biblioteca universitaria realmente guarda: livros, revistas
e teses, todos catalogados da mesma forma (titulo, ano, uma ficha), mas cada um com
seus proprios detalhes e sua propria regra de uso.

A diferenca de regra de uso e o que molda a hierarquia: so o livro sai da biblioteca
por emprestimo; revistas e teses sao de consulta local. Por isso "poder ser emprestado"
e um contrato (`Emprestavel`) que apenas o livro cumpre, e nao um rotulo que todo item
carrega. O acervo e dono dos itens que guarda e so aceita novos itens pelo fim, via `+=`.

## Como compilar e rodar

O projeto tem tres partes: o **nucleo** (`include/biblioteca/` e `src/`, a biblioteca
`biblioteca`), o front-end de **terminal** (`terminal/`, executavel `biblioteca_terminal`)
e o front-end **Qt** (`gui/`, executavel `biblioteca_gui`). Os dois executaveis ligam
contra o mesmo nucleo, que nao conhece nem o Qt nem o terminal.

Requisitos: compilador C++17 (g++ ou clang++), CMake 3.16+ e make. Para a GUI, Qt 6.2+
(modulo Widgets): no Ubuntu/WSL, `sudo apt install qt6-base-dev`; no macOS,
`brew install qt` e `-DCMAKE_PREFIX_PATH=$(brew --prefix qt)`; no Windows, MSYS2 UCRT64
com `mingw-w64-ucrt-x86_64-qt6-base`.

```
make          # configura com a GUI ligada e compila os dois executaveis (pasta build/)
make roda     # compila e executa o front-end de terminal
make janela   # compila e abre a janela Qt
make sem_gui  # GUI desligada (-DBIBLIOTECA_GUI=OFF): nucleo e terminal, sem procurar o Qt (pasta build-sem-gui/)
make verifica # compila do zero sob o portao de avisos (-Werror), roda o terminal e confere que a ultima linha e vivos=0
make limpa    # apaga build/ e build-sem-gui/
```

A opcao do CMake e `BIBLIOTECA_GUI` (padrao `ON`). Com `OFF`, o `find_package(Qt6)` nao
e chamado e o projeto constroi numa maquina sem Qt.

O portao de avisos da Unidade I (`-Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
-Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion -Wformat=2 -Werror`)
vale para os tres alvos: nucleo, terminal e GUI. O Qt entra pelo alvo importado
`Qt6::Widgets`, que declara os cabecalhos do Qt como de sistema: o portao vale para o
nosso codigo, nao para o do Qt. Nenhuma classe do nucleo usa `std::cout`: quem imprime e
o terminal e os `operator<<`.

## As classes

| Classe | Papel | Forma de heranca |
|---|---|---|
| `ItemAcervo` | Base abstrata: o que a biblioteca cataloga (`tipo`, `detalhe`, `condicao` puras; `ficha` nao virtual) | nenhuma (raiz) |
| `Emprestavel` | Interface pura: contrato de quem pode sair por emprestimo (sem dados) | nenhuma (raiz) |
| `Livro` | Concreta final: item do acervo que tambem cumpre o contrato de emprestimo; guarda os contadores `vivos`/`criados` | multipla publica: `ItemAcervo` + `Emprestavel` |
| `Revista` | Concreta final: item de consulta local | publica: `ItemAcervo` |
| `Tese` | Concreta final: item de consulta local, com autor e orientador | publica: `ItemAcervo` |
| `AcervoDe<T>` | Template (Unidade III): colecao polimorfica de itens do tipo `T`; e dona deles (`unique_ptr<T>`). `Acervo = AcervoDe<ItemAcervo>` (catalogo geral) e `Circulacao = AcervoDe<Livro>` (estante de emprestimo) | **privada**: `std::vector<std::unique_ptr<T>>` |

### Unidade III

| Peca | Papel | Requisito |
|---|---|---|
| `AcervoDe<T>` (`acervo.hpp`, so cabecalho) | o antigo `Acervo` generalizado; dois `static_assert` sobre `T`; `situacao()` com `if constexpr`; `posicao_de` devolve `std::optional`; `exigir` lanca | T1, T2, T3, E2 |
| `contador_de_instancias<T>` | contador `vivos`/`criados` por CRTP, aplicado a `Livro`, `Revista` e `Tese` (substitui o contador manual do `Livro`) | T4 |
| `ErroBiblioteca` -> `RegistroInvalido`, `ItemInacessivel` | raiz em `std::runtime_error`; folha de conteudo (guarda o `MotivoRecusa`) e folha de acesso (guarda posicao e total) | E1 |
| `MotivoRecusa`, `descrever`, `interpretar_registro`, `exigir_registro` | catalogacao de um registro de texto: `variant<item, motivo>` e o par de promessas | E3, E4 |

### Unidade III - o segundo front-end

| Peca | Onde | Papel | Requisito |
|---|---|---|---|
| `BalcaoDeCatalogacao` | nucleo (`balcao.hpp`) | recebe registros de texto e decide o que entra no acervo (antes isso estava no `main` do terminal); `registros_iniciais()` e `registros_de_exemplo()` | A, C1, C2 |
| `PainelDoAcervo` | nucleo (`painel.hpp`) | interface de dominio, sem dados: o que relata o estado do acervo (`mostrar_acervo`, `relatar_aceite`, `relatar_recusa`) | C4 |
| `PainelTerminal` | `terminal/` | implementa `PainelDoAcervo` imprimindo num `std::ostream` | A2, C2 |
| `JanelaBiblioteca` | `gui/` | `QWidget` + `PainelDoAcervo` (nessa ordem), `Q_OBJECT`; layouts aninhados, `QLineEdit`, `QPushButton`, `QListWidget`, `QLabel`, `QMessageBox` | B1-B5, C1-C4 |

Na janela: **Catalogar** (ou Enter no campo) usa o caminho do `variant` - a recusa vira
texto no `QLabel` de status, pelo mesmo `descrever()` que o terminal imprime.
**Catalogar ou lancar** usa `exigir_registro` - o `RegistroInvalido` vira um `QMessageBox`
com o `what()` e o motivo. **Exigir posicao** usa `exigir(posicao)` - o `ItemInacessivel`
vira um `QMessageBox` com o `what()`, a posicao e o total. A lista e refeita a partir do
`AcervoDe<ItemAcervo>` a cada mudanca.

## Saida de `make roda` (front-end de terminal)

(Trecho produzido pelo programa, depois da compilacao.)

```
=== 1. o acervo polimorfico ===
- Livro | autor: Machado de Assis | disponivel (emprestimo de 14 dias)
- Revista | edicao n. 12 | somente consulta local
- Tese | autor: Ana Souza; orientador: Prof. Carlos Lima | somente consulta local

=== 2. os operadores ===
itens antes do +=: 0
operator<< em um item: [Livro] Vidas Secas (1938) | autor: Graciliano Ramos | emprestado
itens depois do +=: 2

operator<< no acervo:
Acervo Reserva Tecnica (2 itens)
 - [Livro] Vidas Secas (1938) | autor: Graciliano Ramos | emprestado
 - [Livro] O Cortico (1890) | autor: Aluisio Azevedo | disponivel (emprestimo de 14 dias)

=== 3. os contadores ===
dentro do escopo: livros vivos=3 criados=6
depois do escopo: livros vivos=0 criados=6

=== 4. os templates ===
Acervo Catalogo Geral (4 itens)
 - [Revista] Ciencia em Pauta (2025) | edicao n. 13 | somente consulta local
 - [Tese] Grafos e Redes Urbanas (2023) | autor: Joao Lima; orientador: Profa. Marta Reis | somente consulta local
 - [Tese] Codigos Corretores de Erros (2021) | autor: Lia Torres; orientador: Prof. Paulo Nunes | somente consulta local
 - [Livro] Iracema (1865) | autor: Jose de Alencar | disponivel (emprestimo de 14 dias)
situacao (AcervoDe<ItemAcervo>): 4 itens catalogados (este acervo nao controla emprestimos)
Acervo Estante de Circulacao (2 itens)
 - [Livro] O Ateneu (1888) | autor: Raul Pompeia | emprestado
 - [Livro] Senhora (1875) | autor: Jose de Alencar | disponivel (emprestimo de 14 dias)
situacao (AcervoDe<Livro>):      2 itens, 1 emprestados, 1 na estante

contadores do CRTP, um por tipo:
dentro do escopo: Livro vivos=3 criados=9 | Revista vivos=1 criados=2 | Tese vivos=2 criados=3
depois do escopo: Livro vivos=0 criados=9 | Revista vivos=0 criados=2 | Tese vivos=0 criados=3

=== 5. os erros ===
-- E3: interpretar_registro (variant), pelo balcao do nucleo --
aceito:   [Livro] Iracema (1865) | autor: Jose de Alencar | disponivel (emprestimo de 14 dias)
Acervo Importacao de Registros (1 itens)
 - [Livro] Iracema (1865) | autor: Jose de Alencar | disponivel (emprestimo de 14 dias)
recusado: "revista;Ciencia em Pauta;2025;0" -> edicao invalida
recusado: "mapa;Paraiba 1900;1900" -> tipo desconhecido: so livro, revista ou tese
recusado: "tese;Algebra Linear Aplicada;2027;Ana Souza;Prof. Carlos Lima" -> ano no futuro
recusado: "livro;;1934;Graciliano Ramos" -> titulo vazio
recusado: "livro;A Bagaceira;mil novecentos;Jose Americo de Almeida" -> ano invalido
recusado: "tese;Topologia;2020;Pedro Alves" -> numero de campos errado para o tipo

-- E2: posicao_de (optional) --
"Iracema": na posicao 0
"Os Sertoes": nullopt (nao esta no acervo)

-- E1: exigir(posicao) (excecao de acesso) --
exigir(0): [Livro] Iracema (1865) | autor: Jose de Alencar | disponivel (emprestimo de 14 dias)
ItemInacessivel: nao ha item na posicao 5 da estante (o acervo tem 1 itens) [posicao=5, total=1]

-- E4: o par de promessas, mesma entrada --
entrada: "revista;Ciencia em Pauta;2025;0"
interpretar_registro -> responde: edicao invalida
exigir_registro      -> lancou RegistroInvalido: registro recusado (edicao invalida): "revista;Ciencia em Pauta;2025;0" [motivo: edicao invalida]
vivos=0
```
