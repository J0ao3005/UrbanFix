# UrbanFix — Sprints 3 e 4

Classes concretas na **forma canônica**, **testes funcionais** e **documentação de código em Doxygen (com gráficos)** da API do UrbanFix
(Sistema Integrado de Logística para Reparos Públicos), implementadas a partir do
Projeto da API (Sprint 2) e do **Diagrama UML de Classes Revisado**.

Autores: João Vitor Coelho Oliveira, Samara Paloma Lopes Augusto Ribeiro,
Luiza Oliveira Magalhães de Souza, Lourrane Lindsay Alves Evaristo.

## Estrutura do repositório

```text
UrbanFix/
├── bin/                         executáveis gerados (urbanfix, funcional_tests, unit_tests)
├── doc/                         documentação HTML e gráficos gerados pelo Doxygen (Sprint 4)
├── src/                         produto
│   ├── main.cpp                 aplicação de console (menu por papel)
│   ├── constantes.h             papéis, situações, porte, SLA de 48 h
│   ├── data.h/.cpp              Data, horário HH:MM e instantes (time_t)
│   ├── dados_usuario.*  usuario.*  sessao.*
│   ├── dados_ocorrencia.*  ocorrencia.*
│   ├── execucao_os.*  pendencia_sla.*  alerta.*
│   ├── filtro_ocorrencia.*  filtro_historico.*  filtro_alerta.*
│   ├── colecao.h                Colecao<T> e Iterador<T> (templates)
│   ├── regra.h  consulta.h      interfaces Regra<T> e Consulta<T, F>
│   ├── regra_capacidade_equipe.*  regra da prefeitura cliente (5 ativas, 1 Pesado/dia)
│   ├── repositorio.*            singleton com os dados em memória
│   └── servico*.h/.cpp          Servico, ServicoUsuarios, ServicoOcorrencias, ServicoOrdensServico
├── test/
│   ├── funcional/               main.cpp, funcional_tests.h, funcional_tests.cpp
│   └── unit/                    main.cpp, unit_tests.h, unit_tests.cpp
├── Doxyfile                     configuração do Doxygen e Graphviz (Sprint 4)
└── Makefile
```

## Como compilar e rodar (Linux)

```bash
make                   # compila os três executáveis em bin/
./bin/funcional_tests  # testes funcionais (entrega da Sprint 3)
./bin/unit_tests       # testes unitários
make test              # roda os dois
./bin/urbanfix         # aplicação (opção 4 carrega usuários de demonstração)
make clean             # apaga os executáveis
```

Compila sem avisos em C++98, C++11 e C++17 (g++ e clang++, `-Wall -Wextra -pedantic`)
e passa limpo com AddressSanitizer/UBSan.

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
| Colecao&lt;T&gt; | Profunda | Dona dos itens; o resultado não altera o cadastro |
| Sessao, Iterador&lt;T&gt; | Rasa | Apenas apontam para o Usuario / a Colecao |
| Servico e serviços, Repositorio | Proibida (privada) | Guardam sessões, regras e dados únicos |
| Regra&lt;T&gt;, Consulta&lt;T, F&gt;, RegraCapacidadeEquipe | Proibida | Contratos polimórficos, só por referência |

## Testes funcionais (mapa para os CTs do Projeto da API)

| Função | Cobre |
|---|---|
| `cadastroFuncionalTest()` | Cadastrar usuário (CT-01/02), Cadastrar ocorrência (CT-01/02: RegraCapacidadeEquipe, exclusividade, foto/horário), Consultar ocorrência (CT-01/02) |
| `atendimentoFuncionalTest()` | Registrar execução de OS (CT-01/02, lote tudo-ou-nada, exclusividade da equipe), Consultar histórico e SLA (CT-01: 75,0; CT-02: outro cidadão) |
| `complexFuncionalTest()` | Alertar sobre pendência de SLA (CT-01/02), duas regras plugadas, várias equipes e gestores, pendência externa, encerramento de sessões |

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