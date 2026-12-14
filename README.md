# UrbanFix — Sprints 3 a 10

**Sprint 10 (segunda medição):** **exe + 3 DLLs** fracamente acopladas, uma por camada
(`UrbanFixDados` acesso a dados, `UrbanFixCore` lógica de negócio, `UrbanFixGUI` apresentação),
ligadas por **injeção de dependência**; **inversão de controle em tempo de compilação** (framework em
template que controla o fluxo e é customizado por ganchos CRTP e por uma classe de política);
**banco relacional SQLite** com **Data Mapper**; testes de aceitação **BDD** no nível funcional
(`make bdd`) e **QTest** no nível da GUI. Veja a seção "Sprint 10" abaixo.

**Sprint 9:** padrão **Composite**: um `Sistema` pode ser formado por outros sistemas, em quantos níveis
forem necessários (`src/api/i_sistema.h`, `src/servicos/sistema_composto.*` e `sistema_equipe.*`), com
teste unitário em `test/unit/unit_Composite.h/.cpp`. Veja a seção "Sprint 9" abaixo.

**Sprint 8:** idioma **Handle-Body (Bridge)** aplicado a todas as classes concretas, com o template
fornecido pelo professor (`src/dominio/handle_body.h`, sem alterar a lógica; só foi retirado o `<T>` redundante dos construtores e do destrutor, que o g++ 14 aponta como inválido no C++20) e um teste unitário
do seu uso (`test/unit/unit_HandleBody.h/.cpp`). Veja a seção "Sprint 8" abaixo.

**Sprint 7:** **arquitetura em camadas** (`src/api`, `src/dominio`, `src/servicos`, `src/persistencia` e a
apresentação em `src/main.cpp`), **componentização** (o núcleo é compilado uma vez na biblioteca
`bin/libUrbanFix.a` e na DLL `UrbanFixCore`, a partir do mesmo código) e **fábricas** (fábrica abstrata
`IFabricaUrbanFix`, dona de todos os serviços que cria).

**Sprint 6:** API definida por **interfaces separadas das classes concretas** (`src/api/i_*.h` + fábrica em
`src/servicos/fabrica.h`) e **testes unitários por classe e por método** (`test/unit/unit_<Classe>.h/.cpp`).

Arquitetura em 3 camadas com **executável `UrbanFix.exe` + DLLs `UrbanFixDados`, `UrbanFixCore` e `UrbanFixGUI`**, **interface gráfica em Qt Widgets (Qt Designer)**, **banco SQLite**, **testes automatizados com `QTest` (`UrbanFixGuiTests.exe`) e BDD** e **documentação de Design Patterns**, além das classes concretas na **forma canônica**, **testes funcionais** e **documentação em Doxygen** do núcleo do UrbanFix (Sistema Integrado de Logística para Reparos Públicos).

Autores: João Vitor Coelho Oliveira, Samara Paloma Lopes Augusto Ribeiro,
Luiza Oliveira Magalhães de Souza, Lourrane Lindsay Alves Evaristo.

## Estrutura do repositório

```text
UrbanFix/
├── Urbanfix.pro                 projeto qmake (subdirs: dados, core, gui, app, tests)
├── componentes.pri              ligação com as 3 DLLs (usado por app/ e tests/)
├── dados/                       DLL UrbanFixDados - ACESSO A DADOS (Sprint 10)
│   ├── include/                 fronteira: fabrica_acesso_dados.h (criarAcessoDadosSqlite)
│   ├── src/                     ConexaoBanco (singleton), Data Mappers (mapeadores_sql), AcessoDadosSqlite
│   └── dados.pro                Qt SQL (QSQLITE); não conhece o negócio
├── core/                        DLL UrbanFixCore - LÓGICA DE NEGÓCIO
│   ├── include/                 fronteira: i_nucleo_urbanfix.h (fachada e DTOs) e framework_urbanfix.h (IoC)
│   ├── src/                     só a fachada da DLL (nucleo_urbanfix_impl.cpp)
│   └── core.pro                 inclui ../src/urbanfix.pri (camadas, sem cópia)
├── gui/                         DLL UrbanFixGUI - APRESENTAÇÃO
│   ├── mainwindow.ui            telas em abas criadas no Qt Designer (inclui a aba Sistemas)
│   ├── mainwindow.h/.cpp        janela; recebe o núcleo INJETADO no construtor
│   ├── janela_principal.h       fronteira: criarJanelaPrincipal(nucleo)
│   └── gui.pro                  não é ligada à DLL de negócio (só usa a interface)
├── app/                         EXECUTÁVEL UrbanFix (raiz de composição)
│   ├── aplicacao_urbanfix.h     ganchos do framework: cria os dados, apresenta a janela
│   ├── politica_ouro_preto.h    regras escolhidas em tempo de compilação
│   └── main.cpp                 entrega o controle ao framework
├── tests/                       QTest (UrbanFixGuiTests)
│   ├── tst_componentes.*        DLLs de dados e de negócio e o framework
│   ├── tst_aceitacao.*          cenários BDD de aceitação executados na GUI
│   └── bdd_qtest.h              passos Dado/Quando/Entao
├── doc/                         documentação HTML/Doxygen e design_patterns.md
├── src/                         código do negócio, organizado em CAMADAS (Sprint 7)
│   ├── main.cpp                 apresentação de console (só vê api e dominio)
│   ├── api/                     interfaces dos serviços, Regra, Consulta, Sistema e a fábrica abstrata
│   ├── dominio/                 objetos de valor (Data, Usuario, Ocorrencia...), Colecao, handle_body.h
│   ├── servicos/                serviços, regra de capacidade, Composite e fábricas concretas
│   ├── persistencia/            IRepositorio/Repositorio, i_acesso_dados.h (contrato com a DLL de dados)
│   │                            e conversor_registros (entidade <-> registro)
│   └── urbanfix.pri             lista única dos arquivos do negócio (usada pelo core.pro)
├── test/
│   ├── apoio/                   acesso_dados_memoria.h (dublê do banco para os testes sem Qt)
│   ├── bdd/                     cenários BDD funcionais: features/*.feature (Gherkin) + passos em C++
│   ├── funcional/               main.cpp, funcional_tests.h, funcional_tests.cpp
│   └── unit/                    unit_tests.h/.cpp (funções globais), unit_<Classe>.h/.cpp, cenario_teste.h/.cpp
├── Doxyfile                     configuração do Doxygen e Graphviz
└── Makefile                     negócio sem Qt: bin/libUrbanFix.a, produto de console e testes (unit, funcional, bdd)
```

## Sprint 10 — Arquitetura em 3 camadas, IoC, injeção e banco de dados

### Critérios da segunda medição

| Critério | Onde está |
|---|---|
| 1. Documentação de código completa | Doxygen em todos os módulos (`Doxyfile`: `src test core dados gui app tests`); cada classe, método e arquivo novo tem `\file`/`\brief` e Entradas/Saída |
| 2. Interfaces gráficas funcionais | `gui/mainwindow.ui` (Qt Designer): sessão, ocorrências, OS/SLA/alertas, usuários e a nova aba **Sistemas (Composite)** |
| 3. Interfaces de código separadas | `src/api/i_*.h`, `src/persistencia/i_repositorio.h`, `src/persistencia/i_acesso_dados.h`, `core/include/i_nucleo_urbanfix.h`, `gui/janela_principal.h` |
| 4. Inversão de controle em tempo de compilação | `core/include/framework_urbanfix.h`: `FrameworkUrbanFix<Aplicacao, Politica>` controla o fluxo; a aplicação customiza por ganchos (CRTP) e pela política (`app/politica_ouro_preto.h`), validada por `static_assert` |
| 5. Injeção de objetos, 3 camadas em exe + 3 DLLs | `UrbanFix` (exe) → `UrbanFixDados` injetado em `UrbanFixCore` (`criarNucleoUrbanFixCom`) → núcleo injetado em `UrbanFixGUI` (`criarJanelaPrincipal`) |
| 6. Patterns | Singleton (`ConexaoBanco`, `Repositorio`), Abstract Factory (`IFabricaUrbanFix`) e Factory Method (fronteiras das DLLs), Composite (`Sistema`), **Data Mapper** (`IMapeador<R>`, `MapeadorSql<R>`) |
| 7. Banco relacional | SQLite pelo Qt SQL (`QSQLITE`), 5 tabelas com chaves primárias e estrangeiras (`dados/src/conexao_banco.cpp`) |
| 8a. BDD no nível funcional | `test/bdd/features/*.feature` (Gherkin em português) + `make bdd` (11 cenários, 37 passos) |
| 8b. QTest no nível de aceitação (GUI) | `tests/tst_aceitacao.cpp`: 7 cenários Dado/Quando/Então dirigindo a janela, com banco SQLite temporário |

### As 3 camadas e a injeção

```text
              UrbanFix.exe  (app/: raiz de composição, FrameworkUrbanFix)
              |  cria            |  injeta dados + regras       |  injeta o núcleo
              v                  v                              v
   UrbanFixDados.dll  <----  UrbanFixCore.dll  <-----------  UrbanFixGUI.dll
   (IAcessoDados)            (INucleoUrbanFix)                (janela Qt)
   SQLite, Data Mappers      serviços, regras, Composite      Qt Designer
```

* **Fraco acoplamento:** cada DLL só conhece **interfaces** das outras. A DLL de negócio não é ligada à de
  dados (só usa `IAcessoDados`), e a DLL de apresentação não é ligada à de negócio (só usa
  `INucleoUrbanFix`, por chamadas virtuais). Só o executável conhece as três.
* **Injeção:** o acesso a dados entra no núcleo por `criarNucleoUrbanFixCom(dados, regras)` e, dentro dele, no
  repositório por `IRepositorio::setStorage(dados)`; o núcleo entra na janela pelo construtor
  `MainWindow(INucleoUrbanFix*)`.
* **Persistência:** o `Repositorio` continua sendo a área de trabalho das regras; ao receber o banco ele
  carrega tudo e, a cada gravação, grava também no banco (os ids continuam depois do maior id salvo).

### Inversão de controle em tempo de compilação

```cpp
// app/aplicacao_urbanfix.h
class AplicacaoUrbanFix : public FrameworkUrbanFix<AplicacaoUrbanFix, PoliticaOuroPreto> {
public:
    IAcessoDados* criarAcessoDados();          // gancho: o banco desta aplicação
    void liberarAcessoDados(IAcessoDados*);   // gancho
    int apresentar(INucleoUrbanFix& nucleo);  // gancho obrigatório: a janela
};
```

O `executar()` do framework decide a ordem (criar dados → criar o núcleo com os dados e as regras injetados →
preparar dados → apresentar → liberar). Tudo é resolvido pelo compilador: sem o gancho obrigatório
`apresentar` o programa não compila, e uma política inválida (por exemplo `PRAZO_SLA_HORAS = 0`) é recusada
por `static_assert`. Trocar a política (5 ativas / 1 pesado / 48 h) muda as regras do núcleo sem mexer nele.

### Banco de dados

| Tabela | Chave | Data Mapper |
|---|---|---|
| `usuarios` | `id` | `MapeadorUsuarios` |
| `ocorrencias` | `id` (FK `id_cidadao`) | `MapeadorOcorrencias` |
| `execucoes` | `id_ocorrencia` (FK) | `MapeadorExecucoes` |
| `pendencias_sla` | `id` | `MapeadorPendencias` |
| `alertas` | `id_destinatario` + `id_pendencia` | `MapeadorAlertas` |

O arquivo padrão é `urbanfix.db`, na pasta do executável (ou o informado: `UrbanFix meu.db`).

## Sprint 9 — Composite (sistemas formados por sistemas)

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

- **Testes unitários (`test/unit/unit_Composite.h/.cpp`):** validam criação via `IFabricaUrbanFix`, cálculo recursivo de `getValue()` em múltiplos níveis, busca em profundidade com `contem()`, bloqueio de ciclos e de pai duplicado em `add()`, remoção com `remove()` e desvinculação automática ao destruir um filho ou composto.
- **Cenários BDD (`test/bdd/features/sistemas.feature`, `make bdd`):** montam uma hierarquia de sistemas e conferem o total de ocorrências ativas em cada nível.
- **GUI:** a aba **Sistemas (Composite)** da janela mostra a árvore e o total de cada nível (Sprint 10).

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
| Fachada da DLL | `NucleoUrbanFixImpl` → `NucleoUrbanFixImplBody` (`core/src/nucleo_urbanfix_impl.cpp`), testada em `tests/tst_componentes.cpp` |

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

## Testes unitários (Sprints 6 a 10)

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
| Funções globais | `unit_tests` (inclui a conversão entidade <-> registro) | 22 |
| Objetos de valor | `Data` (22), `DadosUsuario` (9), `Usuario` (9), `Sessao` (6), `DadosOcorrencia` (14), `Ocorrencia` (10), `ExecucaoOS` (12), `PendenciaSLA` (9), `Alerta` (6), `FiltroOcorrencia` (8), `FiltroHistorico` (8), `FiltroAlerta` (4), `Colecao` (10), `Iterador` (6) | 133 |
| Interfaces | `Regra` (3), `Consulta` (3), `IRepositorio` (27), `IServico` (4), `IServicoUsuarios` (4), `IServicoOcorrencias` (5), `IServicoOrdensServico` (13), `IFabricaUrbanFix` (7) | 66 |
| Classes concretas | `RegraCapacidadeEquipe` (5), `Repositorio` (28), `Servico` (6), `ServicoUsuarios` (4), `ServicoOcorrencias` (5), `ServicoOrdensServico` (13), `FabricaUrbanFix` (7) | 68 |
| Handle-Body (Sprint 8) | `HandleBody` (16) | 16 |
| Composite (Sprint 9) | `Composite` (8) | 8 |
| **Total** | 29 classes + funções globais + HandleBody + Composite | **313** |

Os métodos privados (`ServicoOrdensServico::prepare`, `commit` e `history`) são cobertos pelos testes dos
métodos públicos que os chamam; os protegidos de `Servico` (`session`, `user`) são testados por uma subclasse
de teste. Cada `.cpp` de teste começa com `#undef NDEBUG`, para que os `assert` nunca sejam desligados.

## Como compilar e rodar

### Negócio, produto de console e testes sem Qt (Linux ou Windows/MinGW)

```bash
make                   # compila bin/libUrbanFix.a, o produto de console e os testes   (Windows: mingw32-make)
make unit              # testes unitários
make funcional         # testes funcionais
make bdd               # cenários BDD (Dado/Quando/Então) de test/bdd/features
make test              # roda os três
./bin/urbanfix         # aplicação de console (opção 4 carrega usuários de demonstração)
make clean             # apaga os executáveis
```

### Aplicação Qt: exe + 3 DLLs e QTest

O qmake gera o Makefile com outro nome (`Makefile.qt`), para não sobrescrever o `Makefile` acima.

Linux (Qt 6; com Qt 5 use `qmake`):

```bash
mkdir -p ~/build-urbanfix && cd ~/build-urbanfix
qmake6 -o Makefile.qt /caminho/do/UrbanFix/Urbanfix.pro
make -f Makefile.qt -j4
QT_QPA_PLATFORM=offscreen ./tests/UrbanFixGuiTests   # QTest (sem abrir janelas)
./app/UrbanFix                                        # aplicação
```

Windows (MinGW): as três DLLs são copiadas para a pasta do executável e dos testes automaticamente.

```powershell
qmake -o Makefile.qt Urbanfix.pro
mingw32-make -f Makefile.qt
.\tests\release\UrbanFixGuiTests.exe
.\app\release\UrbanFix.exe
```

O negócio e os testes sem Qt compilam sem avisos em C++98, C++11, C++17 e C++20 (g++ e clang++, `-Wall -Wextra -pedantic`)
e passam limpos com AddressSanitizer/UBSan.

## Design Patterns (Sprints 5 a 10)

A análise detalhada está em `doc/design_patterns.md`. Os principais padrões aplicados são:

* **Inversão de controle e injeção de dependência (Sprint 10):** `FrameworkUrbanFix<Aplicacao, Politica>` (Template Method por CRTP + política em tempo de compilação) e a injeção dados → negócio → apresentação.
* **Data Mapper (Sprint 10):** `IMapeador<R>` / `MapeadorSql<R>` e um mapeador por tabela (`dados/src/mapeadores_sql.*`); a conversão entidade <-> registro fica em `src/persistencia/conversor_registros.*`.
* **Singleton (Sprint 10):** `ConexaoBanco` (`dados/src/conexao_banco.*`), a única conexão com o SQLite.
* **Composite (Sprint 9):** `Sistema`, `SistemaEquipe` e `SistemaComposto`; exibido na aba Sistemas da GUI.
* **Handle-Body / Bridge (Sprint 8):** `Handle<T>` e `Body` (`src/dominio/handle_body.h`), aplicados em todas as classes concretas (`X` é o handle, `XBody` é o corpo).
* **Camadas (Layers) e Abstract Factory (Sprint 7):** `src/api`, `src/dominio`, `src/servicos`, `src/persistencia`; `IFabricaUrbanFix` / `FabricaUrbanFix`.
* **Interface / Implementação + Fábrica (Sprint 6):** `src/api/i_*.h`, `src/servicos/fabrica.h` e `repositorio()`.
* **Singleton:** `Repositorio` (`src/persistencia/repositorio.*`) como área de trabalho única das regras (grava no banco injetado).
* **Facade:** `INucleoUrbanFix` (`core/include/i_nucleo_urbanfix.h`) e `NucleoUrbanFixImpl` (`core/src/nucleo_urbanfix_impl.cpp`) orquestrando os serviços sem vazar tipos internos para a `gui/` ou `tests/`.
* **Factory Method:** `criarAcessoDadosSqlite`, `criarNucleoUrbanFix(Com)` e `criarJanelaPrincipal`, as funções de criação exportadas na fronteira de cada DLL.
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
| Cenários BDD (`make bdd`) | `test/bdd/features/*.feature`: registro de ocorrências, OS e SLA, sistemas (Composite) e persistência (Data Mapper) |
| `TstComponentes` (`QTest`) | DLL de dados (Data Mappers no SQLite real, conexão única), núcleo com banco injetado, Handle-Body da fachada e o framework de IoC |
| `TstAceitacao` (`QTest`) | Cenários Dado/Quando/Então na GUI (`QTest::keyClicks`, `QTest::mouseClick`): registrar ocorrência, persistência ao reabrir, regra de capacidade injetada, execução de OS e SLA, bloqueio por papel, árvore de sistemas e cadastro de usuário |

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
