# Análise de Design Patterns — UrbanFix (Sprints 5 a 9)

Este documento descreve os padrões de projeto aplicados na arquitetura em camadas do **UrbanFix** (`core/` como DLL, `gui/` em Qt Widgets e `tests/` em QTest), detalhando a motivação arquitetural e as classes concretas do repositório.

---

## 1. Singleton
* **Onde está aplicado:** `Repositorio` (`core/src/repositorio.h`, `core/src/repositorio.cpp`).
* **Como funciona:** O construtor, o construtor de cópia e o operador de atribuição são privados; o acesso é feito exclusivamente via `Repositorio::instance()`.
* **Motivação:** Garantir uma única fonte de verdade em memória para usuários, ocorrências, execuções de OS, pendências de SLA e alertas, compartilhada de forma consistente entre todos os serviços e regras de negócio. A composição por valor nos vetores garante limpeza em cascata via `clear()`.

## 2. Facade (Fachada)
* **Onde está aplicado:** `INucleoUrbanFix` (`core/include/i_nucleo_urbanfix.h`) e `NucleoUrbanFixImpl` (`core/src/nucleo_urbanfix_impl.cpp`).
* **Como funciona:** Encapsula a orquestração dos subsistemas internos (`ServicoUsuarios`, `ServicoOcorrencias`, `ServicoOrdensServico`, `Sessao`, `Repositorio` e `RegraCapacidadeEquipe`) atrás de uma interface pública coesa exposta pela `UrbanFixCore.dll`.
* **Motivação:** Desacoplar completamente a camada de interface (`gui/`) e os testes (`tests/`) dos cabeçalhos internos de `core/src/`. A GUI nunca acessa entidades de domínio ou o repositório diretamente; toda comunicação passa pela fachada com um único identificador de sessão unificado.

## 3. Factory Method (Fábrica na Fronteira da DLL)
* **Onde está aplicado:** Funções `criarNucleoUrbanFix()` e `destruirNucleoUrbanFix(INucleoUrbanFix*)` declaradas com `extern "C" URBANFIX_EXPORT` em `core/include/i_nucleo_urbanfix.h` e implementadas em `core/src/nucleo_urbanfix_impl.cpp`.
* **Como funciona:** O executável (`UrbanFixGUI.exe` ou `UrbanFixGuiTests.exe`) solicita à DLL uma instância apontada pela interface abstrata `INucleoUrbanFix*` e devolve o ponteiro à própria DLL para destruição.
* **Motivação:** Ocultar a classe concreta `NucleoUrbanFixImpl` da camada cliente (Princípio da Inversão de Dependência) e evitar conflitos de alocação/desalocação de memória entre módulos compilados separadamente no Windows.

## 4. Strategy / Specification (Regras de Negócio Plugáveis)
* **Onde está aplicado:** Interface genérica `Regra<T>` (`core/src/regra.h`) e implementação concreta `RegraCapacidadeEquipe` (`core/src/regra_capacidade_equipe.h`, `core/src/regra_capacidade_equipe.cpp`), injetada em `ServicoOcorrencias::add(...)` na inicialização da fachada.
* **Como funciona:** Cada serviço mantém um conjunto de ponteiros para `Regra<T>` e avalia `allows(...)` antes de confirmar o cadastro. A regra `RegraCapacidadeEquipe` aplica o limite de 5 ocorrências ativas por equipe e 1 serviço de porte `"Pesado"` por dia.
* **Motivação:** Permitir que cada prefeitura adicione ou altere políticas de validação sem modificar o código interno dos serviços (Princípio Aberto-Fechado — OCP).

## 5. Iterator (Iterador)
* **Onde está aplicado:** `Colecao<T>` e `Iterador<T>` (`core/src/colecao.h`), retornados pelas consultas polimórficas da interface `Consulta<T, F>` (`core/src/consulta.h`).
* **Como funciona:** `Colecao<T>` encapsula um `std::vector<T>` com cópia profunda e expõe `iterator()`, devolvendo um `Iterador<T>` com `hasNext()` e `next()`.
* **Motivação:** Permitir percorrer resultados de buscas (ocorrências, histórico de OS e alertas) sem expor a estrutura interna de armazenamento nem permitir mutação direta dos registros do repositório.

## 6. Observer (Signals & Slots do Qt)
* **Onde está aplicado:** `MainWindow` (`gui/mainwindow.h`, `gui/mainwindow.cpp`) conectada aos widgets gerados pelo Qt Designer (`gui/mainwindow.ui`).
* **Como funciona:** Botões e seletores da interface emitem sinais (`&QPushButton::clicked`) ligados via `connect(...)` aos slots da janela (`onTrocarSessao`, `onRegistrarUsuario`, `onRegistrarOcorrencia`, `onRegistrarExecucaoOS`, `onGerarAlertasSLA`, etc.).
* **Motivação:** Separar os eventos de entrada do usuário da lógica de chamada à DLL e da atualização reativa das tabelas (`QTableWidget`), lista de alertas (`QListWidget`) e barra de status.

## 7. Data Transfer Object (DTO) e Value Object
* **Onde está aplicado:**
  * **DTOs na fronteira da DLL:** `DtoDadosUsuario`, `DtoUsuario`, `DtoDadosOcorrencia`, `DtoOcorrencia`, `DtoExecucaoOS` e `DtoAlerta` (`core/include/i_nucleo_urbanfix.h`).
  * **Value Objects no domínio:** `DadosUsuario`, `DadosOcorrencia`, `Data`, `FiltroOcorrencia`, `FiltroHistorico` (`core/src/`).
* **Motivação:** Trafegar dados simples (tipos primitivos e `std::string`/`std::vector`) entre a DLL e a GUI sem vazar regras internas ou referências mutáveis do núcleo.

## 8. Separação Interface / Implementação e Fábrica (Sprint 6)
* **Onde está aplicado:** interfaces `IServico`, `IServicoUsuarios`, `IServicoOcorrencias`,
  `IServicoOrdensServico` e `IRepositorio` (`src/i_*.h`), implementadas por `Servico`, `ServicoUsuarios`,
  `ServicoOcorrencias`, `ServicoOrdensServico` e `Repositorio`. A fábrica `src/fabrica.h`
  (`criarServicoUsuarios()`, `criarServicoOcorrencias()`, `criarServicoOrdensServico()`,
  `criarRegraCapacidadeEquipe()`) e a função global `repositorio()` são os únicos pontos que conhecem as
  classes concretas.
* **Motivação:** princípio da inversão de dependência (*programar para a interface*). `src/main.cpp`, os
  testes funcionais e a fachada da DLL (`NucleoUrbanFixImpl`) só incluem interfaces; os serviços acessam o
  armazenamento por `IRepositorio`. Trocar uma implementação (por exemplo, um repositório em banco de dados)
  não altera nenhum cliente.
* **Detalhe técnico:** as interfaces de serviço estendem `IServico` por **herança virtual**, e as classes
  concretas herdam a guarda de sessões de `Servico`, que também estende `IServico` virtualmente. Assim há um
  único subobjeto `IServico` e `Servico::add/remove` são os únicos sobrescritores.

## 9. Arquitetura em Camadas e Abstract Factory (Sprint 7)
* **Camadas (Layers):** `src/` foi dividida em `api` (interfaces e fábrica abstrata), `dominio` (objetos de
  valor), `servicos` (regras de negócio), `persistencia` (Repositorio) e a apresentação (`src/main.cpp` e
  `gui/`). As dependências só descem, e o `Makefile` compila cada camada apenas com os caminhos de include
  permitidos, de modo que uma dependência proibida vira erro de compilação.
* **Componentização:** as camadas internas formam um componente binário: `bin/libUrbanFix.a` no build de
  console e `UrbanFixCore.dll` no build Qt, ambos gerados do mesmo código (`src/urbanfix.pri`).
* **Abstract Factory:** `IFabricaUrbanFix` (API) declara a criação de todos os serviços e regras;
  `FabricaUrbanFix` (serviços) é a fábrica concreta. A fábrica é **dona** dos objetos (composição): devolve
  referências e os destrói no seu destrutor, na ordem inversa da criação. `criarFabricaUrbanFix()` é o
  ponto de entrada do componente para a camada de apresentação.
* **Motivação:** a apresentação passa a depender só da API; trocar a implementação de um serviço ou do
  armazenamento exige mudar apenas a fábrica concreta, e o cliente não gerencia memória de serviços.

---

## Resumo da Arquitetura em Camadas

| Camada | Módulo | Responsabilidade | Padrões Principais |
| :--- | :--- | :--- | :--- |
| **Apresentação (GUI)** | `gui/` (`UrbanFixGUI.exe`) | Telas Qt Designer, captura de entradas e exibição de tabelas/SLA | Observer (Signals/Slots) |
| **Fronteira / Contrato** | `core/include/` | Interface abstrata e DTOs públicos | Facade, Factory Method, DTO |
| **API do componente** | `src/api/` | Interfaces dos serviços e fábrica abstrata `IFabricaUrbanFix` | Interface/Implementação, Abstract Factory |
| **Serviços / Persistência / Domínio** | `src/servicos/`, `src/persistencia/`, `src/dominio/` | Regras de negócio, armazenamento e objetos de valor (componente `libUrbanFix.a` / `UrbanFixCore.dll`) | Layers, Singleton, Strategy, Iterator, Value Object |
| **Domínio e Serviços** | `core/src/` (`UrbanFixCore.dll`) | Regras de negócio, sessões, SLA e armazenamento | Singleton, Strategy/Specification, Iterator, Value Object |
| **Qualidade / Automação** | `tests/` (`UrbanFixGuiTests.exe`) | Testes automatizados de DLL e GUI via `QTest` | Consome a mesma fronteira `INucleoUrbanFix` |

## 10. Handle-Body / Bridge (Sprint 8)
* **Onde está aplicado:** em todas as classes concretas de `src/dominio`, `src/persistencia` e
  `src/servicos`. O template `Handle<T>` e a classe `Body` (contagem de referências) estão em
  `src/dominio/handle_body.h`, fornecido pelo professor; a lógica não foi alterada (só saiu o `<T>` redundante de construtores e destrutor, inválido no C++20). Cada classe `X` é o
  *handle* (`X : public Handle<XBody>`) e `XBody : public Body` é o *corpo*, no mesmo `.h/.cpp`.
* **Como funciona:** o handle mantém a API pública e delega ao corpo (`pImpl_`). Copiar ou atribuir um
  handle divide o corpo e soma uma referência; o corpo some junto com o último handle. Os construtores com
  argumentos usam `trocarCorpo` e as classes que se alteram (`ExecucaoOS`, `PendenciaSLA`, `Colecao`,
  `Iterador`) usam `separarCorpo` (copy-on-write), ambas em `handle_body_apoio.h`.
* **Interfaces:** não recebem corpo, pois não têm dados nem implementação. O handle concreto herda da
  interface e do `Handle<Corpo>` (por exemplo, `ServicoUsuarios : IServicoUsuarios, Servico`).
* **Motivação:** separar a abstração usada pelos clientes da implementação, que pode mudar sem afetar
  quem usa a classe, e tornar barata a cópia dos objetos de valor guardados em vetores e coleções.
* **Teste:** `test/unit/unit_HandleBody.cpp` (inclui o exemplo `System`/`SystemHandle` do professor).

## 11. Composite (Sprint 9)
* **Onde está aplicado:** `Sistema` (`src/api/i_sistema.h`) é o *componente*; `SistemaEquipe`
  (`src/servicos/sistema_equipe.*`) é a *folha*, o subsistema de uma equipe de campo; `SistemaComposto`
  (`src/servicos/sistema_composto.*`, interface `ISistemaComposto`) é o *composto*, que guarda outros
  `Sistema`, folhas ou compostos, em quantos níveis forem necessários.
* **Como funciona:** o cliente trata qualquer sistema pela interface `Sistema`. `getValue()` de uma folha
  conta as ocorrências ativas da sua equipe; o de um composto soma, recursivamente, o `getValue()` dos
  subsistemas. `add` recusa um sistema que já pertence a outro composto ou que formaria ciclo, então a
  estrutura é sempre uma árvore.
* **Junto com os padrões anteriores:** folha e composto também seguem o Handle-Body da Sprint 8
  (`SistemaEquipeBody`, `SistemaCompostoBody`) e são criados pela fábrica abstrata da Sprint 7
  (`criarSistemaEquipe`, `criarSistemaComposto`), que é dona deles.
* **Motivação:** montar sistemas de sistemas (por exemplo, cidade → regiões → equipes) e consultá-los
  todos do mesmo jeito, sem o cliente precisar saber se está falando com um sistema simples ou composto.
* **Teste:** `test/unit/unit_Composite.cpp` (folha, três níveis, composto vazio, ciclo, repetido,
  remoção, destruição em qualquer ordem e criação pela fábrica).

