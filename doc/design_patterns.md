# Análise de Design Patterns — UrbanFix (Sprints 5 e 6)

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

---

## Resumo da Arquitetura em Camadas

| Camada | Módulo | Responsabilidade | Padrões Principais |
| :--- | :--- | :--- | :--- |
| **Apresentação (GUI)** | `gui/` (`UrbanFixGUI.exe`) | Telas Qt Designer, captura de entradas e exibição de tabelas/SLA | Observer (Signals/Slots) |
| **Fronteira / Contrato** | `core/include/` | Interface abstrata e DTOs públicos | Facade, Factory Method, DTO |
| **API do domínio** | `src/i_*.h` (e cópia em `core/src/`) | Interfaces dos serviços e do armazenamento | Interface/Implementação, Fábrica |
| **Domínio e Serviços** | `core/src/` (`UrbanFixCore.dll`) | Regras de negócio, sessões, SLA e armazenamento | Singleton, Strategy/Specification, Iterator, Value Object |
| **Qualidade / Automação** | `tests/` (`UrbanFixGuiTests.exe`) | Testes automatizados de DLL e GUI via `QTest` | Consome a mesma fronteira `INucleoUrbanFix` |