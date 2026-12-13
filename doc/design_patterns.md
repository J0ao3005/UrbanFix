# Análise de Design Patterns — UrbanFix (Sprints 5 a 10)

Este documento descreve os padrões de projeto aplicados na arquitetura em 3 camadas do **UrbanFix** (executável `app/` + DLLs `dados/` acesso a dados, `core/` lógica de negócio e `gui/` apresentação em Qt Widgets; testes em `tests/` com QTest e em `test/` sem Qt), detalhando a motivação arquitetural e as classes concretas do repositório.

---

## 1. Singleton
* **Onde está aplicado:** `Repositorio` (`src/persistencia/repositorio.h`, `src/persistencia/repositorio.cpp`).
* **Como funciona:** O construtor, o construtor de cópia e o operador de atribuição são privados; o acesso é feito exclusivamente via `Repositorio::instance()`.
* **Motivação:** Garantir uma única área de trabalho para usuários, ocorrências, execuções de OS, pendências de SLA e alertas, compartilhada de forma consistente entre todos os serviços e regras de negócio. A composição por valor nos vetores garante limpeza em cascata via `clear()`. Desde a Sprint 10 o repositório também grava no banco injetado (veja as seções 12 e 13).
* **Segundo Singleton (Sprint 10):** `ConexaoBanco` (`dados/src/conexao_banco.*`) é a única conexão do aplicativo com o SQLite: todos os Data Mappers a obtêm por `ConexaoBanco::instancia()`. Ela conta os usos, fecha o banco com o último e recusa abrir um segundo arquivo enquanto o primeiro está em uso.

## 2. Facade (Fachada)
* **Onde está aplicado:** `INucleoUrbanFix` (`core/include/i_nucleo_urbanfix.h`) e `NucleoUrbanFixImpl` (`core/src/nucleo_urbanfix_impl.cpp`).
* **Como funciona:** Encapsula a orquestração dos subsistemas internos (`ServicoUsuarios`, `ServicoOcorrencias`, `ServicoOrdensServico`, `Sessao`, `Repositorio` e `RegraCapacidadeEquipe`) atrás de uma interface pública coesa exposta pela `UrbanFixCore.dll`.
* **Motivação:** Desacoplar completamente a camada de interface (`gui/`) e os testes (`tests/`) dos cabeçalhos internos de `core/src/`. A GUI nunca acessa entidades de domínio ou o repositório diretamente; toda comunicação passa pela fachada com um único identificador de sessão unificado.

## 3. Factory Method (Fábrica na Fronteira da DLL)
* **Onde está aplicado:** na fronteira de cada DLL: `criarAcessoDadosSqlite()`/`destruirAcessoDados()` (`dados/include/fabrica_acesso_dados.h`), `criarNucleoUrbanFix()`/`criarNucleoUrbanFixCom()`/`destruirNucleoUrbanFix()` (`core/include/i_nucleo_urbanfix.h`) e `criarJanelaPrincipal()` (`gui/janela_principal.h`).
* **Como funciona:** O executável (`UrbanFix.exe` ou `UrbanFixGuiTests.exe`) pede a cada DLL um objeto visto só pela interface (`IAcessoDados*`, `INucleoUrbanFix*`, `QMainWindow*`) e o devolve à própria DLL para destruição.
* **Motivação:** Ocultar a classe concreta `NucleoUrbanFixImpl` da camada cliente (Princípio da Inversão de Dependência) e evitar conflitos de alocação/desalocação de memória entre módulos compilados separadamente no Windows.

## 4. Strategy / Specification (Regras de Negócio Plugáveis)
* **Onde está aplicado:** Interface genérica `Regra<T>` (`src/api/regra.h`) e implementação concreta `RegraCapacidadeEquipe` (`src/servicos/regra_capacidade_equipe.h`, `src/servicos/regra_capacidade_equipe.cpp`), injetada em `ServicoOcorrencias::add(...)` na inicialização da fachada.
* **Como funciona:** Cada serviço mantém um conjunto de ponteiros para `Regra<T>` e avalia `allows(...)` antes de confirmar o cadastro. A regra `RegraCapacidadeEquipe` aplica o limite de 5 ocorrências ativas por equipe e 1 serviço de porte `"Pesado"` por dia.
* **Motivação:** Permitir que cada prefeitura adicione ou altere políticas de validação sem modificar o código interno dos serviços (Princípio Aberto-Fechado — OCP).

## 5. Iterator (Iterador)
* **Onde está aplicado:** `Colecao<T>` e `Iterador<T>` (`src/dominio/colecao.h`), retornados pelas consultas polimórficas da interface `Consulta<T, F>` (`src/api/consulta.h`).
* **Como funciona:** `Colecao<T>` encapsula um `std::vector<T>` com cópia profunda e expõe `iterator()`, devolvendo um `Iterador<T>` com `hasNext()` e `next()`.
* **Motivação:** Permitir percorrer resultados de buscas (ocorrências, histórico de OS e alertas) sem expor a estrutura interna de armazenamento nem permitir mutação direta dos registros do repositório.

## 6. Observer (Signals & Slots do Qt)
* **Onde está aplicado:** `MainWindow` (`gui/mainwindow.h`, `gui/mainwindow.cpp`) conectada aos widgets gerados pelo Qt Designer (`gui/mainwindow.ui`).
* **Como funciona:** Botões e seletores da interface emitem sinais (`&QPushButton::clicked`) ligados via `connect(...)` aos slots da janela (`onTrocarSessao`, `onRegistrarUsuario`, `onRegistrarOcorrencia`, `onRegistrarExecucaoOS`, `onGerarAlertasSLA`, etc.).
* **Motivação:** Separar os eventos de entrada do usuário da lógica de chamada à DLL e da atualização reativa das tabelas (`QTableWidget`), lista de alertas (`QListWidget`) e barra de status.

## 7. Data Transfer Object (DTO) e Value Object
* **Onde está aplicado:**
  * **DTOs na fronteira da DLL:** `DtoDadosUsuario`, `DtoUsuario`, `DtoDadosOcorrencia`, `DtoOcorrencia`, `DtoExecucaoOS` e `DtoAlerta` (`core/include/i_nucleo_urbanfix.h`).
  * **Value Objects no domínio:** `DadosUsuario`, `DadosOcorrencia`, `Data`, `FiltroOcorrencia`, `FiltroHistorico` (`src/dominio/`).
* **Motivação:** Trafegar dados simples (tipos primitivos e `std::string`/`std::vector`) entre a DLL e a GUI sem vazar regras internas ou referências mutáveis do núcleo.

## 8. Separação Interface / Implementação e Fábrica (Sprint 6)
* **Onde está aplicado:** interfaces `IServico`, `IServicoUsuarios`, `IServicoOcorrencias`,
  `IServicoOrdensServico` e `IRepositorio` (`src/api/i_*.h` e `src/persistencia/i_repositorio.h`), implementadas por `Servico`, `ServicoUsuarios`,
  `ServicoOcorrencias`, `ServicoOrdensServico` e `Repositorio`. A fábrica `src/servicos/fabrica.h`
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
| **Executável** | `app/` (`UrbanFix.exe`) | Raiz de composição: cria os componentes e injeta um no outro | Inversão de Controle (FrameworkUrbanFix), Injeção de Dependência |
| **Apresentação (GUI)** | `gui/` (`UrbanFixGUI.dll`) | Telas Qt Designer, captura de entradas e exibição de tabelas/SLA/sistemas | Observer (Signals/Slots), Factory Method |
| **Fronteira / Contrato** | `core/include/` | Interface abstrata e DTOs públicos | Facade, Factory Method, DTO |
| **API do componente** | `src/api/` | Interfaces dos serviços e fábrica abstrata `IFabricaUrbanFix` | Interface/Implementação, Abstract Factory |
| **Serviços / Persistência / Domínio** | `src/servicos/`, `src/persistencia/`, `src/dominio/` | Regras de negócio, armazenamento e objetos de valor (componente `libUrbanFix.a` / `UrbanFixCore.dll`) | Layers, Singleton, Strategy, Iterator, Value Object |
| **Acesso a dados** | `dados/` (`UrbanFixDados.dll`) | Banco SQLite, esquema e um mapeador por tabela | Data Mapper, Singleton, Factory Method |
| **Qualidade / Automação** | `tests/` (`UrbanFixGuiTests.exe`), `test/` | QTest de componentes e de aceitação (GUI); unitários, funcionais e BDD sem Qt | Monta a aplicação como o executável (injeção) |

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

## 12. Data Mapper (Sprint 10)
* **Onde está aplicado:** contrato `IMapeador<R>` e registros (`RegistroUsuario`, `RegistroOcorrencia`...)
  em `src/persistencia/i_acesso_dados.h`; base genérica `MapeadorSql<R>` e um mapeador por tabela
  (`MapeadorUsuarios`, `MapeadorOcorrencias`, `MapeadorExecucoes`, `MapeadorPendencias`,
  `MapeadorAlertas`) em `dados/src/mapeadores_sql.*`; conversão entidade <-> registro em
  `src/persistencia/conversor_registros.*`.
* **Como funciona:** as entidades do domínio não sabem que existe banco (por isso Data Mapper e não Active
  Record). O repositório converte cada entidade em um registro simples e o entrega ao mapeador da tabela, que
  escreve o SQL (INSERT, UPDATE, SELECT, DELETE) a partir da lista de colunas. A leitura faz o caminho
  inverso.
* **Motivação:** manter o domínio independente da tecnologia de armazenamento. Trocar o SQLite por outro banco
  exige só outra DLL de dados que implemente `IAcessoDados`; os testes sem Qt injetam
  `AcessoDadosMemoria` (`test/apoio/`) no lugar do banco.

## 13. Injeção de Dependência e as 3 camadas em componentes (Sprint 10)
* **Onde está aplicado:** `criarNucleoUrbanFixCom(IAcessoDados*, const ConfiguracaoRegras*)` injeta o
  acesso a dados e as regras no núcleo; `IRepositorio::setStorage(IAcessoDados*)` injeta o banco no
  repositório; `MainWindow(INucleoUrbanFix*)` (via `criarJanelaPrincipal`) injeta o núcleo na janela.
* **Como funciona:** cada componente recebe pronto o objeto de que depende, visto só pela interface. A DLL de
  negócio não é ligada à de dados e a de apresentação não é ligada à de negócio; só o executável conhece as
  três DLLs.
* **Motivação:** fraco acoplamento entre as camadas e testabilidade: os testes montam a aplicação com um
  banco temporário (QTest) ou com o dublê em memória (unitários e BDD) sem mudar o código de produção.

## 14. Inversão de Controle em tempo de compilação (Sprint 10)
* **Onde está aplicado:** `FrameworkUrbanFix<Aplicacao, Politica>` (`core/include/framework_urbanfix.h`),
  usado por `AplicacaoUrbanFix` (`app/aplicacao_urbanfix.h`) com a política `PoliticaOuroPreto`
  (`app/politica_ouro_preto.h`).
* **Como funciona:** o framework é dono do fluxo (`executar()`, um Template Method): cria o núcleo, injeta
  as dependências e chama os ganchos da aplicação na ordem que ele decide ("não nos chame, nós chamamos
  você"). Os ganchos são resolvidos por CRTP (sem funções virtuais) e as regras vêm de uma classe de
  política passada como parâmetro de template e validada por `static_assert`. Sem o gancho obrigatório
  `apresentar` ou com uma política inválida, o programa não compila.
* **Motivação:** permitir que cada aplicação (ou prefeitura) customize regras e montagem sem alterar o
  framework nem o núcleo, com os erros de configuração descobertos pelo compilador.
* **Teste:** `tests/tst_componentes.cpp` (`frameworkControlaOFluxoEInjetaAPolitica`) confere a ordem dos
  ganchos e as regras recebidas pelo núcleo.

