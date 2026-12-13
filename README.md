# UrbanFix — Sprints 3 a 9

**Sprint 9:** padrão estrutural **Composite** (*sistemas formados por sistemas*) aplicado ao modelo de domínio e serviços (permitindo compor ocorrências, ordens de serviço ou unidades operacionais em estruturas hierárquicas tratadas uniformemente pela mesma interface), integrado à fachada da biblioteca `UrbanFixCore` e validado por testes unitários e funcionais específicos (`test/unit/` e `test/funcional/`). Veja a seção "Sprint 9" abaixo.

**Sprint 8:** idioma **Handle-Body (Bridge)** aplicado a todas as classes concretas, com o template
fornecido pelo professor (`src/dominio/handle_body.h`, sem alterar a lógica; só foi retirado o `<T>` redundante dos construtores e do destrutor, que o g++ 14 aponta como inválido no C++20) e um teste unitário
do seu uso (`test/unit/unit_HandleBody.h/.cpp`). Veja a seção "Sprint 8" abaixo.

**Sprint 7:** **arquitetura em camadas** (`src/api`, `src/dominio`, `src/servicos`, `src/persistencia` e a
apresentação em `src/main.cpp`), **componentização** (o núcleo é compilado uma vez na biblioteca
`bin/libUrbanFix.a` e na DLL `UrbanFixCore`, a partir do mesmo código) e **fábricas** (fábrica abstrata
`IFabricaUrbanFix`, dona de todos os serviços que cria).

**Sprint 6:** API definida por **interfaces separadas das classes concretas** (`src/api/i_*.h` + fábrica em
`src/servicos/fabrica.h`) e **testes unitários por classe e por método** (`test/unit/unit_<Classe>.h/.cpp`).

Arquitetura em camadas com **DLL (`UrbanFixCore.dll`)**, **interface gráfica em Qt Widgets (`UrbanFixGUI.exe`)**, **testes automatizados com `QTest` (`UrbanFixGuiTests.exe`)** e **documentação de Design Patterns**, além das classes concretas na **forma canônica**, **testes funcionais** e **documentação em Doxygen** do núcleo do UrbanFix (Sistema Integrado de Logística para Reparos Públicos).

Autores: João Vitor Coelho Oliveira, Samara Paloma Lopes Augusto Ribeiro,
Luiza Oliveira Magalhães de Souza, Lourrane Lindsay Alves Evaristo.

## Estrutura do repositório

```text
UrbanFix/
├── Urbanfix.pro                 projeto unificado qmake (TEMPLATE = subdirs: core, gui, tests)
├── bin/                         componente libUrbanFix.a e executáveis (urbanfix, funcional_tests, unit_tests)
├── core/                        módulo de núcleo (gera UrbanFixCore.dll e libUrbanFixCore.a)
│   ├── include/                 interface pública desacoplada (i_nucleo_urbanfix.h, urbanfix_global.h)
│   ├── src/                     só a fachada da DLL (nucleo_urbanfix_impl.cpp)
│   └── core.pro                 qmake da DLL: inclui ../src/urbanfix.pri (camadas, sem cópia)
├── gui/                         módulo de interface gráfica em Qt Widgets (UrbanFixGUI.exe)
│   ├── mainwindow.ui            telas em abas criadas no Qt Designer
│   ├── mainwindow.h/.cpp        conexão de sinais/slots e atualização de tabelas/SLA/alertas
│   ├── main.cpp                 ponto de entrada da aplicação desktop
│   └── gui.pro                  configuração qmake da GUI
├── tests/                       módulo de testes automatizados com QTest (UrbanFixGuiTests.exe)
│   ├── tst_urbanfix.h/.cpp      casos de teste da DLL e interação de GUI
│   └── tests.pro                configuração qmake com testlib
├── doc/                         documentação HTML/Doxygen e design_patterns.md
├── src/                         núcleo do produto, organizado em CAMADAS (Sprint 7)
│   ├── main.cpp                 apresentação: aplicação de console (só vê api e dominio)
│   ├── api/                     interfaces dos serviços, Regra, Consulta e a fábrica abstrata IFabricaUrbanFix
│   ├── dominio/                 objetos de valor (Data, Usuario, Ocorrencia...), Colecao, utilitarios e o template handle_body.h (Sprint 8)
│   ├── servicos/                classes concretas dos serviços, regra de capacidade e fábricas concretas
│   ├── persistencia/            IRepositorio e o singleton Repositorio
│   └── urbanfix.pri             lista única dos arquivos do componente (usada pelo core.pro)
├── test/
│   ├── funcional/               main.cpp, funcional_tests.h, funcional_tests.cpp
│   └── unit/                    main.cpp, unit_tests.h/.cpp (funções globais),
│                                unit_<Classe>.h/.cpp (uma dupla por classe), cenario_teste.h/.cpp
├── Doxyfile                     configuração do Doxygen e Graphviz
└── Makefile                     compila o componente bin/libUrbanFix.a e liga o produto e os testes a ele
```

## Sprint 9 — Padrão estrutural Composite (Sistemas formados por Sistemas)

### Como foi aplicado

O padrão **Composite** permite organizar equipes de campo e unidades operacionais em uma hierarquia em árvore tratada uniformemente pela interface `Sistema` (`src/api/i_sistema.h`), inspirada na interface `System` do professor (`getName()` / `getValue()`):

- **`Sistema` (Componente, `src/api/i_sistema.h`):** contrato base comum a qualquer nó da árvore. Expõe `getName()`, `getValue()` (total de ocorrências ativas com situação `"Confirmada"` no próprio nó e recursivamente nos subsistemas) e `contem(const Sistema& outro)` (verifica pertinência na subárvore).
- **`SistemaEquipe` (Folha / *Leaf*, `sistema_equipe.h/.cpp`):** implementa `Sistema` representando uma unidade simples vinculada a um `idEquipe`; seu `getValue()` consulta diretamente `repositorio().countActiveByTeam(pImpl_->idEquipe_)`, enquanto `contem(outro)` verifica apenas identidade (`&outro == this`).
- **`ISistemaComposto` / `SistemaComposto` (Composto / *Composite*, `sistema_composto.h/.cpp`):** estende `Sistema` acrescentando operações de montagem e consulta da hierarquia (`add(Sistema&)`, `remove(Sistema&)` e `size()`), delegando `getValue()` (soma recursiva dos filhos) e `contem()` aos subsistemas armazenados em `filhos_`.

| Papel (GoF) | Interface / Classe | Responsabilidade |
|---|---|---|
| **Component** | `Sistema` (`src/api/i_sistema.h`) | Contrato uniforme (`getName`, `getValue`, `contem`) e vínculo interno com o pai (`pai()`, `definirPai()`) |
| **Leaf** | `SistemaEquipe` (`sistema_equipe.h/.cpp`) | Subsistema simples vinculado a um `idEquipe` concreto; `getValue()` consulta `countActiveByTeam` |
| **Composite** | `ISistemaComposto` / `SistemaComposto` (`sistema_composto.h/.cpp`) | Nó agregador (`add`, `remove`, `size`) que soma `getValue()` de toda a subárvore |
| **Factory** | `IFabricaUrbanFix` / `FabricaUrbanFix` (`fabrica_urbanfix.h/.cpp`) | Cria e detém a posse de folhas (`criarSistemaEquipe`) e compostos (`criarSistemaComposto`) |

### Integração com Handle-Body e Fábrica Abstrata

- **Identidade de árvore e cópia proibida:** ao contrário dos objetos de valor da Sprint 8, cada nó da hierarquia possui identidade única na árvore (`Sistema(const Sistema&)` e `operator=` são privados). Os handles concretos (`SistemaEquipe` e `SistemaComposto`) herdam da respectiva interface (`Sistema` / `ISistemaComposto`) e de `Handle<...Body>`, encapsulando `nome_`, `pai_`, `idEquipe_` (`SistemaEquipeBody`) e `filhos_` (`SistemaCompostoBody`).
- **Posse centralizada na fábrica:** `IFabricaUrbanFix` recebeu os métodos `criarSistemaEquipe(nome, idEquipe)` e `criarSistemaComposto(nome)`. Em `FabricaUrbanFixBody`, `struct Objeto` passou a armazenar também `Sistema* sistema`, destruindo os sistemas na ordem inversa da criação e contabilizando-os em `quantidadeObjetos()`.

### Decisões e garantias estruturais

- **Garantia estrita de árvore (sem ciclos ou múltiplos pais):** `SistemaCompostoBody::add(const Sistema& dono, Sistema& filho)` retorna `false` se o filho já possuir um composto pai (`filho.pai() != 0`, evitando contagem duplicada) ou se a inserção formar um ciclo (`filho.contem(dono)`).
- **Remoção automática no destrutor:** tanto `~SistemaEquipe()` quanto `~SistemaComposto()` chamam `pImpl_->pai_->remove(*this)` caso pertençam a um composto, e `~SistemaCompostoBody()` limpa o ponteiro `definirPai(0)` de todos os filhos remanescentes, evitando ponteiros pendentes na hierarquia.
- **Consultas polimórficas:** clientes percorrem toda a estrutura chamando apenas `getName()` e `getValue()`, sem distinguir se o objeto é uma equipe isolada (`SistemaEquipe`) ou uma regional composta por múltiplos níveis (`SistemaComposto`).

### Testes automatizados

- **Testes unitários (`test/unit/`):** validam criação via `IFabricaUrbanFix`, cálculo recursivo de `getValue()` em múltiplos níveis, busca em profundidade com `contem()`, bloqueio de ciclos e de pai duplicado em `add()`, remoção com `remove()` e desvinculação automática ao destruir um filho ou composto.
- **Testes funcionais (`test/funcional/`):** exercitam cenários completos de cadastro de ocorrências em equipes distintas e consolidação hierárquica por setores/regionais através da interface `Sistema`.

## Sprint 8 — Idioma Handle-Body (Bridge)

### Como foi aplicado

Cada classe concreta virou um par **handle + corpo** (`X` e `XBody`, no mesmo `.h/.cpp`):

* `XBody : public Body` guarda os dados e contém a implementação (o código que antes estava em `X`).
* `X : public Handle<XBody>` mantém a mesma API pública de antes e só delega ao corpo (`pImpl_`).
  Copiar ou atribuir um handle divide o corpo e conta uma referência; o corpo é destruído com a última.
* Os clientes (`main.cpp`, testes, GUI e DLL) continuam usando `X` com os mesmos nomes e métodos.

| Grupo | Classes (handle → corpo) |
|---|---|
| Valores | `Data`, `DadosUsuario`, `Usuario`, `DadosOcorrencia`, `Ocorrencia`, `Alerta`, `FiltroOcorrencia`, `FiltroHistorico`, `FiltroAlerta` → `...Body` |
| Referência / mutáveis | `Sessao`, `ExecucaoOS`, `PendenciaSLA`, `Colecao<T>`, `Iterador<T>` → `...Body` |
| Serviços | `Servico` → `ServicoBody`; `ServicoUsuarios`, `ServicoOcorrencias`, `ServicoOrdensServico` → corpos que herdam de `ServicoBody` |
| Demais | `RegraCapacidadeEquipe`, `Repositorio` (singleton), `FabricaUrbanFix` → `...Body` |

### Faz sentido aplicar às interfaces?

**Não.** `IServico*`, `IRepositorio`, `IFabricaUrbanFix`, `Regra<T>` e `Consulta<T, F>` não têm dados nem
implementação: não há nada para separar em corpo. Elas são o lado da *abstração*: o **handle concreto herda
da interface e do `Handle<Corpo>`**, como no exemplo do professor (`SystemHandle : System`):

```cpp
class ServicoUsuarios : public IServicoUsuarios, public Servico /* Servico : Handle<ServicoBody> */
class Repositorio     : public IRepositorio,     public Handle<RepositorioBody>
class FabricaUrbanFix : public IFabricaUrbanFix, public Handle<FabricaUrbanFixBody>
```

Assim o cliente continua vendo só a interface; o handle a implementa por delegação ao corpo.

### Decisões

* **A lógica do template não foi alterada** (só saiu o `<T>` redundante de `Handle<T>()`, `~Handle<T>()` e do construtor de cópia). Ele só cria o corpo padrão (`new T`); por isso os construtores com
  argumentos usam `trocarCorpo(pImpl_, new XBody(...))`, de `handle_body_apoio.h`, que troca o corpo
  padrão pelo corpo com os valores.
* **Copy-on-write nas classes que mudam** (`ExecucaoOS::attach`, `PendenciaSLA::setStatus`,
  `Colecao::add/set`, `Iterador::next`): `separarCorpo(pImpl_)` dá ao handle um corpo próprio quando o
  corpo é dividido. Assim a cópia continua com semântica de valor (alterar uma não altera a outra) e os
  testes anteriores seguem valendo. As demais classes não têm operação de alteração, então dividir o
  corpo é invisível.
* **Serviços, `Repositorio` e fábrica:** cópia continua proibida. Os serviços derivados trocam o corpo de
  `Servico` por um corpo derivado (`ServicoUsuariosBody` etc.) e usam um `static_cast` interno.
* **`Body::attach()` e `ExecucaoOS::attach(idEquipe, quando)`:** o método do domínio esconderia o do
  template; `ExecucaoOSBody` tem `using Body::attach;` para o `Handle` continuar contando referências.

### Teste unitário do uso do template

`test/unit/unit_HandleBody.cpp` (16 testes, chamados por `run_unit_tests_HandleBody()`), no roteiro do
`main.cpp` do professor (contadores de corpos criados/destruídos, `s3 = s4`, auto-atribuição, blocos `{}`):

* **Template:** construtor, cópia, atribuição, destrutor, `trocarCorpo` e `separarCorpo`, com um corpo que conta
  criações e destruições.
* **Classes do UrbanFix:** corpo dividido na cópia/atribuição (por uma "sonda", subclasse que lê `pImpl_`),
  copy-on-write de `ExecucaoOS`, `PendenciaSLA`, `Colecao` e `Iterador`, itens da `Colecao` destruídos uma
  única vez, handles dentro do `Repositorio`, e serviços/regra/fábrica como handles dos seus corpos.
* **Exemplo do professor:** `unit_HandleBody_system` refaz o `System`/`SystemHandle` do `.rar` com o template
  (`SystemHandle : public System, public Handle<SystemBody>`), com os contadores `numHandleCreated`,
  `numHandleDeleted`, `numBodyCreated` e `numBodyDeleted` e o roteiro do `main.cpp` (`*s1 = *s2`, `s3 = s4`,
  `s3 = s3` e o bloco `{}`). É a resposta direta à pergunta "como aplicar o template à interface System".

## Sprint 7 — Arquitetura em camadas: componentização + fábricas

### Camadas

| Camada | Pasta | Conteúdo | Pode incluir |
|---|---|---|---|
| Apresentação | `src/main.cpp` (console), `gui/` (Qt) | menus, telas | API + domínio |
| API | `src/api` | `IServico*`, `Regra<T>`, `Consulta<T, F>`, `IFabricaUrbanFix` | domínio |
| Serviços | `src/servicos` | `Servico*`, `RegraCapacidadeEquipe`, `FabricaUrbanFix`, `fabrica.h` | API + domínio + persistência |
| Persistência | `src/persistencia` | `IRepositorio`, `Repositorio` | domínio |
| Domínio | `src/dominio` | `Data`, `Usuario`, `Ocorrencia`, filtros, `Colecao<T>`, `utilitarios` | domínio |

As dependências só descem. O `Makefile` compila **cada camada só com os caminhos de include permitidos**:
se a apresentação tentar incluir `servico_usuarios.h` ou `repositorio.h`, a compilação falha. Para isso, o
console deixou de consultar o repositório: o detalhe de um alerta agora vem da API, pelo novo método
`IServicoOrdensServico::pendingSla(idPendencia, pendencia, idSessao)`.

### Componente

* As camadas de domínio, persistência e serviços formam o **componente** do núcleo. O `Makefile` o compila
  **uma única vez** na biblioteca **`bin/libUrbanFix.a`**; `bin/urbanfix`, `bin/funcional_tests` e
  `bin/unit_tests` apenas fazem a ligação com ela (`-Lbin -lUrbanFix`).
* O módulo Qt `core/` gera a DLL **`UrbanFixCore`** a partir **do mesmo código**: `core/core.pro` inclui
  `src/urbanfix.pri`, que lista os arquivos das camadas. A cópia de `src/` que existia em `core/src/` foi
  removida; lá ficou só a fachada `nucleo_urbanfix_impl.cpp`.

### Fábricas

| Fábrica | Onde | Papel |
|---|---|---|
| `IFabricaUrbanFix` / `FabricaUrbanFix` | `src/api` / `src/servicos` | **Fábrica abstrata** do componente. Cria serviços e regras, devolve **referências** e é a **dona** deles: `delete` na fábrica destrói tudo o que ela criou. |
| `criarFabricaUrbanFix()` | `src/api/i_fabrica_urbanfix.h` | Ponto de entrada do componente (a única função que a apresentação chama). |
| `criarServicoUsuarios()`, `criarServicoOcorrencias()`, `criarServicoOrdensServico()`, `criarRegraCapacidadeEquipe()` | `src/servicos/fabrica.h` | Funções de fabricação **internas** da camada de serviços, usadas pela `FabricaUrbanFix`. |
| `repositorio()` | `src/persistencia/i_repositorio.h` | Acesso ao singleton da camada de persistência. |
| `criarNucleoUrbanFix()` | `core/include/i_nucleo_urbanfix.h` | Fábrica da fachada exportada pela DLL; por dentro usa `IFabricaUrbanFix`. |

Uso pela camada de apresentação (`src/main.cpp`):

```cpp
IFabricaUrbanFix* fabrica = criarFabricaUrbanFix();
IServicoUsuarios& usuarios = fabrica->criarServicoUsuarios();
IServicoOcorrencias& ocorrencias = fabrica->criarServicoOcorrencias();
ocorrencias.add(fabrica->criarRegraCapacidadeEquipe(5, 1));
// ... usa os serviços pelas interfaces ...
delete fabrica;   // destrói os serviços e a regra
```

## Sprint 6 — API definida por interfaces

Cada parte da API com comportamento tem uma **interface** (classe abstrata, só métodos virtuais puros, cópia
proibida) separada da **classe concreta** que a implementa. Os clientes — `src/main.cpp`, os testes funcionais
e a fachada da DLL (`NucleoUrbanFixImpl`) — incluem **somente as interfaces** e obtêm os objetos pela fábrica.

| Interface (contrato) | Classe concreta | Como o cliente obtém |
|---|---|---|
| `IServico` (`i_servico.h`) | `Servico` (`servico.h`) | base das implementações abaixo |
| `IServicoUsuarios` (`i_servico_usuarios.h`) | `ServicoUsuarios` | `IFabricaUrbanFix::criarServicoUsuarios()` |
| `IServicoOcorrencias` (`i_servico_ocorrencias.h`) | `ServicoOcorrencias` | `IFabricaUrbanFix::criarServicoOcorrencias()` |
| `IServicoOrdensServico` (`i_servico_ordens_servico.h`) | `ServicoOrdensServico` | `IFabricaUrbanFix::criarServicoOrdensServico()` |
| `IRepositorio` (`i_repositorio.h`) | `Repositorio` (singleton) | `repositorio()` |
| `Regra<T>` (`regra.h`) | `RegraCapacidadeEquipe` | `IFabricaUrbanFix::criarRegraCapacidadeEquipe()` |
| `IFabricaUrbanFix` (`i_fabrica_urbanfix.h`, Sprint 7) | `FabricaUrbanFix` | `criarFabricaUrbanFix()` |
| `Consulta<T, F>` (`consulta.h`) | os três serviços (`query`) | pela interface do serviço |

* As interfaces de serviço estendem `IServico` por **herança virtual**; cada classe concreta herda a guarda de
  sessões de `Servico`. Assim `add(Sessao)`/`remove` têm uma única implementação.
* `IRepositorio` **encapsula os dados**: os vetores do `Repositorio` passaram a ser privados; leitura por
  `users()`, `occurrences()`, `executions()`, `pendingSlas()`, `alerts()` (referências constantes) e escrita só por
  `addUser`, `addOccurrence`, `updateOccurrenceStatus`, `addExecution`, `addPendingSla`, `updatePendingSlaStatus`
  e `addAlert` (que não duplica alertas). Os serviços e a regra de capacidade dependem só de `IRepositorio`.
* **Objetos de valor continuam concretos** (`Data`, `DadosUsuario`, `Usuario`, `Sessao`, `DadosOcorrencia`,
  `Ocorrencia`, `ExecucaoOS`, `PendenciaSLA`, `Alerta`, filtros, `Colecao<T>`, `Iterador<T>`), conforme a tabela
  3.3 do Projeto da API: são copiados por valor e devolvidos dentro de `Colecao<T>`, o que uma classe abstrata
  não permite.
* As verificações repetidas nos serviços viraram **funções globais** em `utilitarios.h` (`dentroDoPeriodo`,
  `visaoTotal`, `papelCadastravel`, `papelComEquipe`, `porteValido`, `situacaoExecucaoValida`, `aparar`,
  `textoParaData`), usadas pelos serviços, pelo console e pela DLL.

## Testes unitários (Sprints 6 e 7)

Convenção do enunciado, seguida à risca:

* **Uma dupla de arquivos por classe** do produto: `test/unit/unit_<Classe>.h` e `unit_<Classe>.cpp`.
* **Uma função por método**: `void unit_<Classe>_<metodo>(void)` — inclusive construtor, construtor de cópia
  (`copyConstructor`), atribuição (`operatorAssign`), destrutor e operadores. Métodos sobrecarregados têm um
  sufixo (`recordLote`, `queryHistorico`, `queryAlertas`).
* **Uma função que roda todos os testes da classe**: `void run_unit_tests_<Classe>(void)`.
* **Funções de escopo global** em `unit_tests.h/.cpp`: `void unit_<funcao>(void)` e `run_unit_tests_globals()`.
* `test/unit/main.cpp` inclui todos os `.h` e chama cada `run_unit_tests_...()`.
* As interfaces também têm arquivo de teste: verificam o contrato (classe abstrata, destrutor virtual,
  herança) e chamam cada operação **só pela interface**; `Regra` e `Consulta` usam implementações de teste.
* Os casos de teste usam os **dados dos CT-01/CT-02** do Projeto da API (Carlos Mendes 15/07/1992, "Buraco na
  via" 13/10/2026 10:15, reparo às 14:15 = 240 min, SLA de 75,0%, alerta da pendência para a Gestora Marina...).

| Grupo | Arquivos `unit_*.cpp` | Testes |
|---|---|---|
| Funções globais | `unit_tests` | 14 |
| Objetos de valor | `Data` (22), `DadosUsuario` (9), `Usuario` (9), `Sessao` (6), `DadosOcorrencia` (14), `Ocorrencia` (10), `ExecucaoOS` (12), `PendenciaSLA` (9), `Alerta` (6), `FiltroOcorrencia` (8), `FiltroHistorico` (8), `FiltroAlerta` (4), `Colecao` (10), `Iterador` (6) | 133 |
| Interfaces | `Regra` (3), `Consulta` (3), `IRepositorio` (25), `IServico` (4), `IServicoUsuarios` (4), `IServicoOcorrencias` (5), `IServicoOrdensServico` (11), `IFabricaUrbanFix` (7) | 62 |
| Classes concretas | `RegraCapacidadeEquipe` (5), `Repositorio` (26), `Servico` (6), `ServicoUsuarios` (4), `ServicoOcorrencias` (5), `ServicoOrdensServico` (11), `FabricaUrbanFix` (7) | 64 |
| Handle-Body (Sprint 8) | `HandleBody` (16) | 16 |
| **Total** | 29 classes + funções globais + HandleBody | **289** |

Os métodos privados (`ServicoOrdensServico::prepare`, `commit` e `history`) são cobertos pelos testes dos
métodos públicos que os chamam; os protegidos de `Servico` (`session`, `user`) são testados por uma subclasse
de teste. Cada `.cpp` de teste começa com `#undef NDEBUG`, para que os `assert` nunca sejam desligados.

## Como compilar e rodar

### Núcleo, produto e testes de console (Linux ou Windows/MinGW)

```bash
make                   # compila o componente bin/libUrbanFix.a e os três executáveis   (Windows: mingw32-make)
make lib               # compila só o componente
make unit              # roda os testes unitários
make funcional         # roda os testes funcionais
make test              # roda os dois
./bin/urbanfix         # aplicação (opção 4 carrega usuários de demonstração)
make clean             # apaga os executáveis
```

### Arquitetura Qt / DLL (Windows / MinGW)

O qmake gera o Makefile com outro nome (`Makefile.qt`, ignorado pelo Git), para não sobrescrever o
`Makefile` do núcleo:

```powershell
# Na raiz do repositório
qmake -o Makefile.qt Urbanfix.pro
mingw32-make -f Makefile.qt

# Copiar a DLL gerada para as pastas de execução da GUI e dos testes
Copy-Item "core\release\UrbanFixCore.dll" "gui\release\"
Copy-Item "core\release\UrbanFixCore.dll" "tests\release\"

# Rodar a suíte automatizada QTest
.\tests\release\UrbanFixGuiTests.exe

# Rodar a interface gráfica
.\gui\release\UrbanFixGUI.exe
```

O núcleo e os testes compilam sem avisos em C++98, C++11 e C++17 (g++ e clang++, `-Wall -Wextra -pedantic`)
e passam limpos com AddressSanitizer/UBSan.

## Design Patterns (Sprints 5 a 8)

A análise detalhada está em `doc/design_patterns.md`. Os principais padrões aplicados são:

* **Handle-Body / Bridge (Sprint 8):** `Handle<T>` e `Body` (`src/dominio/handle_body.h`), aplicados em todas as classes concretas (`X` é o handle, `XBody` é o corpo).
* **Camadas (Layers) e Abstract Factory (Sprint 7):** `src/api`, `src/dominio`, `src/servicos`, `src/persistencia`; `IFabricaUrbanFix` / `FabricaUrbanFix`.
* **Interface / Implementação + Fábrica (Sprint 6):** `src/api/i_*.h`, `src/servicos/fabrica.h` e `repositorio()`.
* **Singleton:** `Repositorio` (`src/persistencia/repositorio.*`) como fonte única dos dados em memória.
* **Facade:** `INucleoUrbanFix` (`core/include/i_nucleo_urbanfix.h`) e `NucleoUrbanFixImpl` (`core/src/nucleo_urbanfix_impl.cpp`) orquestrando os serviços sem vazar tipos internos para a `gui/` ou `tests/`.
* **Factory Method:** `criarNucleoUrbanFix()` e `destruirNucleoUrbanFix(...)` exportados com `extern "C"` na fronteira da DLL.
* **Strategy / Specification:** `Regra<T>` e `RegraCapacidadeEquipe` (`src/servicos/regra_capacidade_equipe.*`), plugada em `ServicoOcorrencias`.
* **Iterator:** `Colecao<T>` e `Iterador<T>` (`src/dominio/colecao.h`) sobre os resultados de `Consulta<T, F>`.
* **Observer:** sinais e slots do Qt conectando controles do `mainwindow.ui` aos slots da `MainWindow`.
* **DTO e Value Object:** structs `Dto*` na fronteira da DLL e objetos de valor imutáveis/copiáveis no domínio (`DadosUsuario`, `DadosOcorrencia`, `Data`, filtros).

## Documentação de código (Doxygen)

A documentação HTML com os gráficos de dependência de arquivos (`#include` / dependentes),
hierarquia/herança de classes, colaboração e chamadas é gerada com **Doxygen** e **Graphviz (`dot`)**:

```bash
doxygen Doxyfile
```

A saída fica em `doc/html/index.html` (e a hierarquia gráfica completa das classes em `doc/html/inherits.html`).

## Comentários das funções

Toda função declarada nos cabeçalhos (`.h`) tem um comentário descrevendo o que faz,
suas **Entradas** (parâmetros; os de saída por referência estão marcados como "(saída)")
e sua **Saída** (retorno e efeitos). Nos `.cpp`, cada definição tem uma linha de
comentário e os passos das validações estão numerados.

## Correspondência com o UML revisado

| UML | Implementação |
|---|---|
| `Servico` com `sessoes: map<int, const Sessao*>` | Agregação: guarda só o ponteiro; `remove` não destrói a Sessao |
| `IServico`, `IServicoUsuarios`, `IServicoOcorrencias`, `IServicoOrdensServico`, `IRepositorio` | Interfaces da API (Sprint 6), implementadas pelas classes concretas de mesmo nome sem o `I` |
| `IFabricaUrbanFix` / `FabricaUrbanFix` | Fábrica abstrata do componente (Sprint 7): composição, destrói tudo o que criou |
| `Sessao` com `usuario: const Usuario*` | Cópia rasa |
| `Repositorio` singleton com `vector<T>` por valor | Composição (vetores privados): `clear()` exclui tudo em cascata; cópia proibida |
| `RegraCapacidadeEquipe : Regra<DadosOcorrencia>` | Regra do cliente que consulta `countActiveByTeam` e `countHeavyByTeamAndDate` |
| `DadosOcorrencia::limitTime(sla, lim&)` | Calcula o prazo (abertura + SLA); `limitTime(0, …)` dá a abertura |
| `ExecucaoOS::attach(idEq, quando)`, `recordedAt: time_t` | Chamado pelo serviço ao gravar |
| `PendenciaSLA::setStatus(e)` | Aberta → Tratada |
| `Colecao<T>` com `itens: vector<T>` | Cópia profunda; `Iterador<T>` com `col: const Colecao<T>*` (rasa) |

## Forma canônica

| Classe | Cópia | Motivo |
|---|---|---|
| Data, DadosUsuario, Usuario, DadosOcorrencia, Ocorrencia, ExecucaoOS, PendenciaSLA, Alerta, Filtros | Profunda | Valores com dados próprios |
| Colecao<T> | Profunda | Dona dos itens; o resultado não altera o cadastro |
| Sessao, Iterador<T> | Rasa | Apenas apontam para o Usuario / a Colecao |
| Servico e serviços, Repositorio | Proibida (privada) | Guardam sessões, regras e dados únicos |
| Regra<T>, Consulta<T, F>, RegraCapacidadeEquipe | Proibida | Contratos polimórficos, só por referência |
| IServico, IServicoUsuarios, IServicoOcorrencias, IServicoOrdensServico, IRepositorio | Proibida | Interfaces: só por referência ou ponteiro; construtor protegido |
| IFabricaUrbanFix, FabricaUrbanFix | Proibida | Dona dos objetos criados: copiar a fábrica duplicaria a posse |

## Testes funcionais e automatizados

| Suíte / Função | Cobre |
|---|---|
| `cadastroFuncionalTest()` | Cadastrar usuário (CT-01/02), Cadastrar ocorrência (CT-01/02: RegraCapacidadeEquipe, exclusividade, foto/horário), Consultar ocorrência (CT-01/02) |
| `atendimentoFuncionalTest()` | Registrar execução de OS (CT-01/02, lote tudo-ou-nada, exclusividade da equipe), Consultar histórico e SLA (CT-01: 75,0; CT-02: outro cidadão) |
| `complexFuncionalTest()` | Alertar sobre pendência de SLA (CT-01/02), duas regras plugadas, várias equipes e gestores, pendência externa, encerramento de sessões |
| `TstUrbanFix` (`QTest`) | Operações da `UrbanFixCore.dll` e interações de GUI (`QTest::keyClicks`, `QTest::mouseClick`, atualização de tabela e bloqueio por perfil/sessão) |

## Decisões de implementação

- **Capacidade é regra do cliente** (`RegraCapacidadeEquipe`, seção 3.2 e UML), plugada com
  `ocorrencias.add(regra)`. A **exclusividade** (o mesmo endereço + categoria não pode estar ativo
  em duas filas; só a equipe da ocorrência registra a OS) fica no núcleo.
- **"Concluida com Atraso" é decidido pelo serviço**, comparando o reparo com o prazo de 48 h
  (`Sla::HORAS`). O SLA % conta as execuções "Concluida" sobre o total do período.
- **Uma execução por ocorrência** (CT-02). Concluída → `Realizada`; Impedida → `Impedida`;
  ambas liberam a vaga da equipe.
- **Pendências de SLA**: a rotina `generatePendingAlerts` cria pendências para ocorrências vencidas;
  sistemas externos podem acrescentar com `repositorio().addPendingSla(...)`. Pendência de ocorrência
  atendida vira `Tratada`.
- **Sessões por referência**: a `Sessao` passada a `add()` precisa continuar existindo enquanto
  estiver aberta (não passe um objeto temporário).
- **Auxiliares além do UML** (no Repositorio): `findExecution`, `teamExists`, `hasActiveService`,
  `hasOpenPending` e as operações de gravação da interface `IRepositorio`.
- Data/hora do reparo são parâmetros opcionais de `ExecucaoOS` (vazios = agora), o que torna o tempo
  de resolução testável. Os `main` de teste devolvem `0` (sucesso).
