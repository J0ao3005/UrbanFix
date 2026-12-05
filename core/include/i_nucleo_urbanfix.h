#ifndef I_NUCLEO_URBANFIX_H
#define I_NUCLEO_URBANFIX_H

#include "urbanfix_global.h"
#include <string>
#include <vector>

struct DtoDadosUsuario {
    std::string nome;
    std::string dataNascimento;
    std::string vinculo;
    std::string papel;   // "Cidadao", "Equipe de Campo", "Gestor Publico"
    int idEquipe = 0;    // 0 para Cidadao; > 0 para Equipe de Campo e Gestor Publico
};

struct DtoUsuario {
    int id = 0;
    std::string nome;
    std::string dataNascimento;
    std::string vinculo;
    std::string papel;
    int idEquipe = 0;
};

struct DtoDadosOcorrencia {
    std::string titulo;
    std::string data;
    std::string horario;    // HH:MM
    std::string endereco;
    std::string foto;
    std::string categoria;
    std::string porte;      // "Leve" ou "Pesado"
    int idEquipe = 0;
};

struct DtoOcorrencia {
    int protocolo = 0;
    std::string titulo;
    std::string data;
    std::string horario;
    std::string endereco;
    std::string foto;
    std::string categoria;
    std::string porte;
    int idEquipe = 0;
    int idCidadao = 0;
    std::string situacao;
};

struct DtoExecucaoOS {
    int protocoloOcorrencia = 0;
    std::string situacao;
    std::string foto;
    std::string dataReparo;
    std::string horarioReparo;
    int idEquipe = 0;
};

struct DtoAlerta {
    int id = 0;
    int idPendencia = 0;
    int idUsuario = 0;
    int protocoloOcorrencia = 0;
    std::string descricao;
};

class INucleoUrbanFix {
public:
    virtual ~INucleoUrbanFix() = default;

    // Diagnostico / resumo
    virtual std::string versaoNucleo() const = 0;
    virtual int totalOcorrencias() const = 0;

    // Sessao e ambiente (GUI e QTest)
    virtual void inicializarDadosIniciais() = 0;
    virtual void resetarEstado() = 0;
    virtual int abrirSessao(int idUsuario) = 0;
    virtual int abrirSessaoSistema() = 0;

    // ServicoUsuarios
    virtual bool registrarUsuario(const DtoDadosUsuario& dados,
                                  DtoUsuario& criado,
                                  int idSessao) = 0;
    virtual std::vector<DtoUsuario> listarUsuarios() const = 0;

    // ServicoOcorrencias
    virtual bool registrarOcorrencia(const DtoDadosOcorrencia& dados,
                                     DtoOcorrencia& criada,
                                     int idSessao) = 0;
    virtual std::vector<DtoOcorrencia> consultarOcorrencias(const std::string& dataInicio,
                                                            const std::string& dataFim,
                                                            const std::string& situacao,
                                                            int idEquipe,
                                                            int idSessao) = 0;

    // ServicoOrdensServico
    virtual std::vector<DtoOcorrencia> listarFilaPendenteEquipe(int idEquipe,
                                                                int idSessao) const = 0;
    virtual bool registrarExecucaoOS(int protocoloOcorrencia,
                                     const DtoExecucaoOS& execucao,
                                     int idSessao) = 0;
    virtual bool tempoResolucaoMinutos(int protocoloOcorrencia,
                                       int& minutos,
                                       int idSessao) const = 0;
    virtual std::vector<DtoExecucaoOS> consultarHistoricoOS(const std::string& dataInicio,
                                                            const std::string& dataFim,
                                                            int idCidadao,
                                                            int idEquipe,
                                                            int idSessao) = 0;
    virtual bool percentualSLA(const std::string& dataInicio,
                               const std::string& dataFim,
                               int idCidadao,
                               int idEquipe,
                               double& percentual,
                               int idSessao) = 0;
    virtual bool gerarAlertasPendencia(int idSessaoSistema) = 0;
    virtual std::vector<DtoAlerta> consultarAlertas(int idSessao) = 0;
};

extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFix();
extern "C" URBANFIX_EXPORT void destruirNucleoUrbanFix(INucleoUrbanFix* instancia);

#endif // I_NUCLEO_URBANFIX_H