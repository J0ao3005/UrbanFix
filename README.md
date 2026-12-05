# UrbanFix — Sprints 3, 4 e 5

Arquitetura em camadas com **DLL (`UrbanFixCore.dll`)**, **interface gráfica em Qt Widgets (`UrbanFixGUI.exe`)**, **testes automatizados com `QTest` (`UrbanFixGuiTests.exe`)** e **documentação de Design Patterns**, além das classes concretas na **forma canônica**, **testes funcionais** e **documentação em Doxygen** do núcleo do UrbanFix (Sistema Integrado de Logística para Reparos Públicos).

Autores: João Vitor Coelho Oliveira, Samara Paloma Lopes Augusto Ribeiro,
Luiza Oliveira Magalhães de Souza, Lourrane Lindsay Alves Evaristo.

## Estrutura do repositório

```text
UrbanFix/
├── Urbanfix.pro                 projeto unificado qmake (TEMPLATE = subdirs: core, gui, tests)
├── bin/                         executáveis gerados do núcleo (urbanfix, funcional_tests, unit_tests)
├── core/                        módulo de núcleo (gera UrbanFixCore.dll e libUrbanFixCore.a)
│   ├── include/                 interface pública desacoplada (i_nucleo_urbanfix.h, urbanfix_global.h)
│   ├── src/                     implementação da fachada (nucleo_urbanfix_impl.cpp) e domínio
│   └── core.pro                 configuração qmake da biblioteca dinâmica
├── gui/                         módulo de interface gráfica em Qt Widgets (UrbanFixGUI.exe)
│   ├── mainwindow.ui            telas em abas criadas no Qt Designer
│   ├── mainwindow.h/.cpp        conexão de sinais/slots e atualização de tabelas/SLA/alertas
│   ├── main.cpp                 ponto de entrada da aplicação desktop
│   └── gui.pro                  configuração qmake da GUI
├── tests/                       módulo de testes automatizados com QTest (UrbanFixGuiTests.exe)
│   ├── tst_urbanfix.h/.cpp      casos de teste da DLL e interação de GUI
│   └── tests.pro                configuração qmake com testlib
├── doc/                         documentação HTML/Doxygen e design_patterns.md
├── src/                         código-fonte original do núcleo (console / Sprints 3 e 4)
├── test/
│   ├── funcional/               main.cpp, funcional_tests.h, funcional_tests.cpp
│   └── unit/                    main.cpp, unit_tests.h, unit_tests.cpp
├── Doxyfile                     configuração do Doxygen e Graphviz (Sprint 4)
└── Makefile
```

## Como compilar e rodar

### Arquitetura Qt / DLL (Sprint 5 — Windows / MinGW)

```powershell
# Na raiz do repositório (D:\ENG1\UrbanFix)
qmake Urbanfix.pro
mingw32-make

# Copiar a DLL gerada para as pastas de execução da GUI e dos testes
Copy-Item "core\release\UrbanFixCore.dll" "gui\release\"
Copy-Item "core\release\UrbanFixCore.dll" "tests\release\"

# Rodar a suíte automatizada QTest
.\tests\release\UrbanFixGuiTests.exe

# Rodar a interface gráfica
.\gui\release\UrbanFixGUI.exe
```

### Núcleo e testes de console (Sprints 3 e 4 — Linux)

```bash
make                   # compila os três executáveis em bin/
./bin/funcional_tests  # testes funcionais (entrega da Sprint 3)
./bin/unit_tests       # testes unitários
make test              # roda os dois
./bin/urbanfix         # aplicação (opção 4 carrega usuários de demonstração)
make clean             # apaga os executáveis
```

O núcleo compila sem avisos em C++98, C++11 e C++17 (g++ e clang++, `-Wall -Wextra -pedantic`)
e passa limpo com AddressSanitizer/UBSan.

## Design Patterns (Sprint 5)

A análise detalhada está em `doc/design_patterns.md`. Os principais padrões aplicados são:

* **Singleton:** `Repositorio` (`core/src/repositorio.*`) como fonte única dos dados em memória.
* **Facade:** `INucleoUrbanFix` (`core/include/i_nucleo_urbanfix.h`) e `NucleoUrbanFixImpl` (`core/src/nucleo_urbanfix_impl.cpp`) orquestrando os serviços sem vazar tipos internos para a `gui/` ou `tests/`.
* **Factory Method:** `criarNucleoUrbanFix()` e `destruirNucleoUrbanFix(...)` exportados com `extern "C"` na fronteira da DLL.
* **Strategy / Specification:** `Regra<T>` e `RegraCapacidadeEquipe` (`core/src/regra_capacidade_equipe.*`), plugada em `ServicoOcorrencias`.
* **Iterator:** `Colecao<T>` e `Iterador<T>` (`core/src/colecao.h`) sobre os resultados de `Consulta<T, F>`.
* **Observer:** sinais e slots do Qt conectando controles do `mainwindow.ui` aos slots da `MainWindow`.
* **DTO e Value Object:** structs `Dto*` na fronteira da DLL e objetos de valor imutáveis/copiáveis no domínio (`DadosUsuario`, `DadosOcorrencia`, `Data`, filtros).

## Documentação de código (Doxygen — Sprint 4)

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
| `Sessao` com `usuario: const Usuario*` | Cópia rasa |
| `Repositorio` singleton com `vector<T>` por valor | Composição: `clear()` exclui tudo em cascata; cópia proibida |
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
  sistemas externos podem acrescentar em `Repositorio::pendenciasSLA`. Pendência de ocorrência
  atendida vira `Tratada`.
- **Sessões por referência**: a `Sessao` passada a `add()` precisa continuar existindo enquanto
  estiver aberta (não passe um objeto temporário).
- **Auxiliares além do UML** (só leitura, no Repositorio): `findExecution`, `teamExists`,
  `hasActiveService`, `hasOpenPending`.
- Data/hora do reparo são parâmetros opcionais de `ExecucaoOS` (vazios = agora), o que torna o tempo
  de resolução testável. Os `main` de teste devolvem `0` (sucesso).
