#ifndef I_NUCLEO_URBANFIX_H
#define I_NUCLEO_URBANFIX_H

/**
 * \file i_nucleo_urbanfix.h
 * \brief Fronteira pública do componente de LÓGICA DE NEGÓCIO (DLL UrbanFixCore).
 *
 * A apresentação (DLL UrbanFixGUI) e os testes conversam com o negócio só por esta
 * fachada (INucleoUrbanFix) e pelos DTOs abaixo, que usam apenas tipos da biblioteca
 * padrão. O acesso a dados chega por INJEÇÃO na criação do núcleo
 * (criarNucleoUrbanFixCom), e as regras configuráveis chegam em ConfiguracaoRegras.
 */

#include "urbanfix_global.h"
#include <string>
#include <vector>

class IAcessoDados;  // contrato do componente de dados (src/persistencia/i_acesso_dados.h)

/** \brief Dados informados no cadastro de um usuário. */
struct DtoDadosUsuario {
    std::string nome;            ///< nome completo
    std::string dataNascimento;  ///< dd/mm/aaaa ou aaaa-mm-dd
    std::string vinculo;         ///< vínculo (Prefeitura, Comunidade...)
    std::string papel;           ///< "Cidadao", "Equipe de Campo" ou "Gestor Publico"
    int idEquipe = 0;            ///< 0 para Cidadao; > 0 para Equipe de Campo e Gestor Publico
};

/** \brief Usuário cadastrado, como a apresentação o vê. */
struct DtoUsuario {
    int id = 0;                  ///< identificador
    std::string nome;            ///< nome completo
    std::string dataNascimento;  ///< dd/mm/aaaa ("" se não informada)
    std::string vinculo;         ///< vínculo
    std::string papel;           ///< papel
    int idEquipe = 0;            ///< equipe (0 = nenhuma)
};

/** \brief Dados informados no registro de uma ocorrência. */
struct DtoDadosOcorrencia {
    std::string titulo;     ///< título
    std::string data;       ///< dd/mm/aaaa ou aaaa-mm-dd
    std::string horario;    ///< HH:MM
    std::string endereco;   ///< endereço
    std::string foto;       ///< arquivo da foto
    std::string categoria;  ///< categoria do serviço
    std::string porte;      ///< "Leve" ou "Pesado"
    int idEquipe = 0;       ///< equipe responsável
};

/** \brief Ocorrência registrada, como a apresentação a vê. */
struct DtoOcorrencia {
    int protocolo = 0;      ///< número do protocolo
    std::string titulo;     ///< título
    std::string data;       ///< dd/mm/aaaa
    std::string horario;    ///< HH:MM
    std::string endereco;   ///< endereço
    std::string foto;       ///< arquivo da foto
    std::string categoria;  ///< categoria
    std::string porte;      ///< Leve ou Pesado
    int idEquipe = 0;       ///< equipe responsável
    int idCidadao = 0;      ///< quem registrou
    std::string situacao;   ///< situação atual
};

/** \brief Execução de ordem de serviço (entrada e saída). */
struct DtoExecucaoOS {
    int protocoloOcorrencia = 0;  ///< ocorrência executada
    std::string situacao;         ///< Concluida, Concluida com Atraso ou Impedida
    std::string foto;             ///< foto de comprovação
    std::string dataReparo;       ///< dd/mm/aaaa (vazio = agora)
    std::string horarioReparo;    ///< HH:MM (vazio = agora)
    int idEquipe = 0;             ///< equipe que executou (só na saída)
};

/** \brief Alerta de pendência de SLA. */
struct DtoAlerta {
    int id = 0;                   ///< posição do alerta na lista
    int idPendencia = 0;          ///< pendência que gerou o alerta
    int idUsuario = 0;            ///< destinatário
    int protocoloOcorrencia = 0;  ///< ocorrência pendente (0 se desconhecida)
    std::string descricao;        ///< texto pronto para exibir
};

/**
 * \brief Um nó da árvore de sistemas (padrão Composite, Sprint 9), já percorrida em
 * pré-ordem: a raiz primeiro, depois cada subsistema e os seus filhos.
 */
struct DtoNoSistema {
    std::string nome;           ///< nome do sistema
    int nivel = 0;              ///< profundidade (0 = raiz)
    int ocorrenciasAtivas = 0;  ///< getValue(): ativas do nó e de tudo abaixo dele
    bool composto = false;      ///< true se o nó é composto (tem subsistemas)
};

/**
 * \brief Regras de negócio escolhidas pela APLICAÇÃO e injetadas no núcleo.
 *
 * O executável não preenche esta estrutura à mão: ela é gerada em tempo de compilação
 * a partir de uma classe de política (veja FrameworkUrbanFix em framework_urbanfix.h).
 */
struct ConfiguracaoRegras {
    int maxAtivasPorEquipe = 5;  ///< ocorrências ativas por equipe
    int maxPesadosPorDia = 1;    ///< serviços pesados por equipe por dia
    int prazoSlaHoras = 48;      ///< prazo do SLA de resolução
};

/**
 * \brief FACHADA do componente de negócio (o que a apresentação pode pedir).
 *
 * Cada operação recebe o id da sessão aberta por abrirSessao(); as permissões de cada
 * papel são verificadas pelos serviços do núcleo. Os textos de data usam dd/mm/aaaa.
 */
class INucleoUrbanFix {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~INucleoUrbanFix() = default;

    // ---------------- diagnóstico ----------------

    /** Entradas: nenhuma. Saída: versão do núcleo e totais de usuários e ocorrências. */
    virtual std::string versaoNucleo() const = 0;
    /** Entradas: nenhuma. Saída: total de ocorrências registradas. */
    virtual int totalOcorrencias() const = 0;
    /** Entradas: nenhuma. Saída: onde os dados estão guardados ("Memoria" ou "SQLite: arquivo"). */
    virtual std::string descricaoArmazenamento() const = 0;
    /** Entradas: nenhuma. Saída: as regras em uso. */
    virtual ConfiguracaoRegras regras() const = 0;

    // ---------------- ambiente e sessão ----------------

    /** Cadastra os usuários de demonstração se ainda não houver nenhum. Entradas: nenhuma. Saída: nenhuma. */
    virtual void inicializarDadosIniciais() = 0;
    /** Fecha as sessões e apaga todos os dados (também no banco). Entradas: nenhuma. Saída: nenhuma. */
    virtual void resetarEstado() = 0;
    /** Entrada: id do usuário. Saída: id da sessão aberta (0 se o usuário não existe). */
    virtual int abrirSessao(int idUsuario) = 0;
    /** Entradas: nenhuma. Saída: sessão do usuário "Sistema SLA" (criado se não existir). */
    virtual int abrirSessaoSistema() = 0;

    // ---------------- usuários ----------------

    /**
     * Cadastra um usuário (só o Administrador pode).
     * Entradas: dados, criado (saída) e idSessao. Saída: true se cadastrou.
     */
    virtual bool registrarUsuario(const DtoDadosUsuario& dados,
                                  DtoUsuario& criado,
                                  int idSessao) = 0;
    /** Entradas: nenhuma. Saída: todos os usuários. */
    virtual std::vector<DtoUsuario> listarUsuarios() const = 0;

    // ---------------- ocorrências ----------------

    /**
     * Registra uma ocorrência (só o Cidadão pode; aplica as regras de capacidade).
     * Entradas: dados, criada (saída) e idSessao. Saída: true se registrou.
     */
    virtual bool registrarOcorrencia(const DtoDadosOcorrencia& dados,
                                     DtoOcorrencia& criada,
                                     int idSessao) = 0;
    /**
     * Consulta ocorrências no escopo do papel da sessão.
     * Entradas: período ("" = sem limite), situação ("" = todas), equipe (0 = todas) e idSessao.
     * Saída: ocorrências encontradas.
     */
    virtual std::vector<DtoOcorrencia> consultarOcorrencias(const std::string& dataInicio,
                                                            const std::string& dataFim,
                                                            const std::string& situacao,
                                                            int idEquipe,
                                                            int idSessao) = 0;

    // ---------------- ordens de serviço ----------------

    /** Entradas: equipe e idSessao. Saída: fila de ocorrências confirmadas da equipe. */
    virtual std::vector<DtoOcorrencia> listarFilaPendenteEquipe(int idEquipe,
                                                                int idSessao) const = 0;
    /**
     * Registra a execução de uma OS (só a Equipe de Campo responsável).
     * Entradas: protocolo, execução e idSessao. Saída: true se registrou.
     */
    virtual bool registrarExecucaoOS(int protocoloOcorrencia,
                                     const DtoExecucaoOS& execucao,
                                     int idSessao) = 0;
    /** Entradas: protocolo, minutos (saída) e idSessao. Saída: true se a OS foi executada. */
    virtual bool tempoResolucaoMinutos(int protocoloOcorrencia,
                                       int& minutos,
                                       int idSessao) const = 0;
    /**
     * Histórico de execuções no escopo do papel.
     * Entradas: período, cidadão (0 = todos), equipe (0 = todas) e idSessao. Saída: execuções.
     */
    virtual std::vector<DtoExecucaoOS> consultarHistoricoOS(const std::string& dataInicio,
                                                            const std::string& dataFim,
                                                            int idCidadao,
                                                            int idEquipe,
                                                            int idSessao) = 0;
    /**
     * Percentual de execuções dentro do SLA.
     * Entradas: período, cidadão, equipe, percentual (saída) e idSessao.
     * Saída: true se havia execuções no escopo.
     */
    virtual bool percentualSLA(const std::string& dataInicio,
                               const std::string& dataFim,
                               int idCidadao,
                               int idEquipe,
                               double& percentual,
                               int idSessao) = 0;
    /** Entrada: sessão do Sistema SLA. Saída: true se a rotina de alertas rodou. */
    virtual bool gerarAlertasPendencia(int idSessaoSistema) = 0;
    /** Entrada: idSessao. Saída: alertas do usuário da sessão. */
    virtual std::vector<DtoAlerta> consultarAlertas(int idSessao) = 0;

    // ---------------- sistemas (Composite) ----------------

    /**
     * Monta a árvore de sistemas do município (Composite) e a devolve em pré-ordem.
     * Entradas: nenhuma. Saída: nós da árvore (raiz, regionais e uma folha por equipe).
     */
    virtual std::vector<DtoNoSistema> consultarSistemas() const = 0;
};

/**
 * Cria o núcleo só em memória, com as regras padrão (usado pelos testes antigos).
 * Entradas: nenhuma. Saída: núcleo (libere com destruirNucleoUrbanFix).
 */
extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFix();

/**
 * Cria o núcleo com as dependências INJETADAS (Sprint 10).
 * Entradas:
 *   dados  - acesso a dados (pode ser 0 = só memória); continua pertencendo a quem chamou
 *            e precisa viver mais que o núcleo
 *   regras - regras de negócio escolhidas pela aplicação (0 = regras padrão)
 * Saída: núcleo (libere com destruirNucleoUrbanFix); se 'dados' não estiver pronto, o
 *        núcleo funciona só em memória (veja descricaoArmazenamento()).
 */
extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFixCom(IAcessoDados* dados,
                                                                   const ConfiguracaoRegras* regras);

/** Libera um núcleo criado pelas funções acima. Entrada: núcleo (nulo é aceito). Saída: nenhuma. */
extern "C" URBANFIX_EXPORT void destruirNucleoUrbanFix(INucleoUrbanFix* instancia);

#endif // I_NUCLEO_URBANFIX_H
