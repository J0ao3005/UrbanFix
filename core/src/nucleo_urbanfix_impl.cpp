#include "../include/i_nucleo_urbanfix.h"

#include <cstdio>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "alerta.h"
#include "colecao.h"
#include "constantes.h"
#include "dados_ocorrencia.h"
#include "dados_usuario.h"
#include "data.h"
#include "execucao_os.h"
#include "filtro_alerta.h"
#include "filtro_historico.h"
#include "filtro_ocorrencia.h"
#include "ocorrencia.h"
#include "pendencia_sla.h"
#include "regra_capacidade_equipe.h"
#include "repositorio.h"
#include "servico_ocorrencias.h"
#include "servico_ordens_servico.h"
#include "servico_usuarios.h"
#include "sessao.h"
#include "usuario.h"

namespace {

std::string trim(const std::string& s) {
    const std::string espacos = " \t\r\n";
    const std::size_t inicio = s.find_first_not_of(espacos);
    if (inicio == std::string::npos) {
        return "";
    }
    const std::size_t fim = s.find_last_not_of(espacos);
    return s.substr(inicio, fim - inicio + 1);
}

// Aceita "dd/mm/aaaa" (padrao Data::toString) e "aaaa-mm-dd".
// Texto vazio retorna Data() (nula, usada em filtros sem limite).
Data parseData(const std::string& textoOriginal) {
    const std::string texto = trim(textoOriginal);
    if (texto.empty()) {
        return Data();
    }

    int p1 = 0, p2 = 0, p3 = 0;
    char extra = '\0';
    if (std::sscanf(texto.c_str(), "%d/%d/%d%c", &p1, &p2, &p3, &extra) == 3) {
        return Data(p3, p2, p1);
    }
    if (std::sscanf(texto.c_str(), "%d-%d-%d%c", &p1, &p2, &p3, &extra) == 3) {
        return Data(p1, p2, p3);
    }
    return Data(1, 1, 1); // nao nula e invalida (rejeitada pela validacao)
}

DtoUsuario toDto(const Usuario& u) {
    DtoUsuario dto;
    dto.id = u.id();
    dto.nome = u.name();
    dto.dataNascimento = u.details().birth().isNull() ? "" : u.details().birth().toString();
    dto.vinculo = u.details().bond();
    dto.papel = u.role();
    dto.idEquipe = u.teamId();
    return dto;
}

DtoOcorrencia toDto(const Ocorrencia& o) {
    DtoOcorrencia dto;
    dto.protocolo = o.id();
    dto.titulo = o.details().title();
    dto.data = o.details().date().isNull() ? "" : o.details().date().toString();
    dto.horario = o.details().startTime();
    dto.endereco = o.details().place();
    dto.foto = o.details().photo();
    dto.categoria = o.details().category();
    dto.porte = o.weight();
    dto.idEquipe = o.teamId();
    dto.idCidadao = o.citizenId();
    dto.situacao = o.status();
    return dto;
}

DtoExecucaoOS toDto(const ExecucaoOS& e) {
    DtoExecucaoOS dto;
    dto.protocoloOcorrencia = e.occurrenceId();
    dto.situacao = e.status();
    dto.foto = e.proofPhoto();
    dto.dataReparo = e.date().isNull() ? "" : e.date().toString();
    dto.horarioReparo = e.time();
    dto.idEquipe = e.teamId();
    return dto;
}

DtoAlerta toDto(const Alerta& a, int indice) {
    DtoAlerta dto;
    dto.id = indice;
    dto.idPendencia = a.pendingSlaId();
    dto.idUsuario = a.recipientId();

    const PendenciaSLA* pend = Repositorio::instance().findPendingSla(a.pendingSlaId());
    if (pend) {
        dto.protocoloOcorrencia = pend->occurrenceId();
        dto.descricao = "Pendencia SLA #" + std::to_string(pend->id()) +
                        " | Ocorrencia #" + std::to_string(pend->occurrenceId()) +
                        " | Equipe " + std::to_string(pend->teamId()) +
                        " | Estado: " + pend->status();
    } else {
        dto.protocoloOcorrencia = 0;
        dto.descricao = "Pendencia SLA #" + std::to_string(a.pendingSlaId());
    }
    return dto;
}

struct SessaoHandles {
    std::unique_ptr<Usuario> usuario;
    std::unique_ptr<Sessao> sessao;
    int idUsuarios = 0;
    int idOcorrencias = 0;
    int idOrdens = 0;
};

class NucleoUrbanFixImpl final : public INucleoUrbanFix {
public:
    NucleoUrbanFixImpl()
        : regraCapacidade_(5, 1)
        , proximoIdSessaoFachada_(1)
    {
        servicoOcorrencias_.add(regraCapacidade_);
    }

    ~NucleoUrbanFixImpl() override {
        limparSessoes();
    }

    std::string versaoNucleo() const override {
        const auto& repo = Repositorio::instance();
        const int total = static_cast<int>(repo.ocorrencias.size());
        return "UrbanFixCore DLL v1.0 | Usuarios: " +
               std::to_string(repo.usuarios.size()) +
               " | Ocorrencias: " + std::to_string(total);
    }

    int totalOcorrencias() const override {
        return static_cast<int>(Repositorio::instance().ocorrencias.size());
    }

    void inicializarDadosIniciais() override {
        Repositorio& repo = Repositorio::instance();
        if (!repo.usuarios.empty()) {
            return;
        }

        repo.usuarios.push_back(Usuario(
            repo.newId(),
            DadosUsuario("Administrador UrbanFix", Data(1990, 1, 1), "Prefeitura", Papel::ADMINISTRADOR, 0)));
        repo.usuarios.push_back(Usuario(
            repo.newId(),
            DadosUsuario("Sistema SLA", Data(2000, 1, 1), "Sistema", Papel::SISTEMA, 0)));
        repo.usuarios.push_back(Usuario(
            repo.newId(),
            DadosUsuario("Equipe Pavimentacao 01", Data(1988, 5, 10), "Prefeitura", Papel::EQUIPE_CAMPO, 1)));
        repo.usuarios.push_back(Usuario(
            repo.newId(),
            DadosUsuario("Gestor Infraestrutura", Data(1985, 3, 20), "Prefeitura", Papel::GESTOR, 1)));
        repo.usuarios.push_back(Usuario(
            repo.newId(),
            DadosUsuario("Joao Cidadao", Data(1998, 7, 15), "Comunidade", Papel::CIDADAO, 0)));
    }

    void resetarEstado() override {
        limparSessoes();
        Repositorio::instance().clear();
    }

    int abrirSessao(int idUsuario) override {
        const Usuario* encontrado = Repositorio::instance().findUser(idUsuario);
        if (!encontrado) {
            return 0;
        }

        SessaoHandles h;
        h.usuario = std::make_unique<Usuario>(*encontrado);
        h.sessao = std::make_unique<Sessao>(*h.usuario);
        h.idUsuarios = servicoUsuarios_.add(*h.sessao);
        h.idOcorrencias = servicoOcorrencias_.add(*h.sessao);
        h.idOrdens = servicoOrdens_.add(*h.sessao);

        const int idFachada = proximoIdSessaoFachada_++;
        sessoes_.emplace(idFachada, std::move(h));
        return idFachada;
    }

    int abrirSessaoSistema() override {
        Repositorio& repo = Repositorio::instance();
        for (const auto& u : repo.usuarios) {
            if (u.role() == Papel::SISTEMA) {
                return abrirSessao(u.id());
            }
        }
        const int idSistema = repo.newId();
        repo.usuarios.push_back(Usuario(
            idSistema,
            DadosUsuario("Sistema SLA", Data(2000, 1, 1), "Sistema", Papel::SISTEMA, 0)));
        return abrirSessao(idSistema);
    }

    bool registrarUsuario(const DtoDadosUsuario& dados,
                          DtoUsuario& criado,
                          int idSessao) override {
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return false;
        }

        DadosUsuario entrada(
            trim(dados.nome),
            parseData(dados.dataNascimento),
            trim(dados.vinculo),
            trim(dados.papel),
            dados.idEquipe);

        Usuario novo;
        if (!servicoUsuarios_.registrar(entrada, novo, it->second.idUsuarios)) {
            return false;
        }

        criado = toDto(novo);
        return true;
    }

    std::vector<DtoUsuario> listarUsuarios() const override {
        std::vector<DtoUsuario> resultado;
        const auto& usuarios = Repositorio::instance().usuarios;
        resultado.reserve(usuarios.size());
        for (const auto& u : usuarios) {
            resultado.push_back(toDto(u));
        }
        return resultado;
    }

    bool registrarOcorrencia(const DtoDadosOcorrencia& dados,
                             DtoOcorrencia& criada,
                             int idSessao) override {
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return false;
        }

        DadosOcorrencia entrada(
            trim(dados.titulo),
            parseData(dados.data),
            trim(dados.horario),
            trim(dados.endereco),
            trim(dados.foto),
            trim(dados.categoria),
            trim(dados.porte),
            dados.idEquipe);

        Ocorrencia nova;
        if (!servicoOcorrencias_.registrar(entrada, nova, it->second.idOcorrencias)) {
            return false;
        }

        criada = toDto(nova);
        return true;
    }

    std::vector<DtoOcorrencia> consultarOcorrencias(const std::string& dataInicio,
                                                    const std::string& dataFim,
                                                    const std::string& situacao,
                                                    int idEquipe,
                                                    int idSessao) override {
        std::vector<DtoOcorrencia> resultado;
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return resultado;
        }

        FiltroOcorrencia filtro(
            parseData(dataInicio),
            parseData(dataFim),
            trim(situacao),
            idEquipe);

        Colecao<Ocorrencia> col = servicoOcorrencias_.query(filtro, it->second.idOcorrencias);
        resultado.reserve(static_cast<std::size_t>(col.size()));
        for (int i = 0; i < col.size(); ++i) {
            resultado.push_back(toDto(col.at(i)));
        }
        return resultado;
    }

    std::vector<DtoOcorrencia> listarFilaPendenteEquipe(int idEquipe,
                                                        int idSessao) const override {
        std::vector<DtoOcorrencia> resultado;
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return resultado;
        }

        Colecao<Ocorrencia> col = servicoOrdens_.listPending(idEquipe, it->second.idOrdens);
        resultado.reserve(static_cast<std::size_t>(col.size()));
        for (int i = 0; i < col.size(); ++i) {
            resultado.push_back(toDto(col.at(i)));
        }
        return resultado;
    }

    bool registrarExecucaoOS(int protocoloOcorrencia,
                             const DtoExecucaoOS& execucao,
                             int idSessao) override {
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return false;
        }

        ExecucaoOS dom(
            protocoloOcorrencia,
            trim(execucao.situacao),
            trim(execucao.foto),
            parseData(execucao.dataReparo),
            trim(execucao.horarioReparo));

        return servicoOrdens_.record(protocoloOcorrencia, dom, it->second.idOrdens);
    }

    bool tempoResolucaoMinutos(int protocoloOcorrencia,
                               int& minutos,
                               int idSessao) const override {
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return false;
        }
        return servicoOrdens_.resolutionTime(protocoloOcorrencia, minutos, it->second.idOrdens);
    }

    std::vector<DtoExecucaoOS> consultarHistoricoOS(const std::string& dataInicio,
                                                    const std::string& dataFim,
                                                    int idCidadao,
                                                    int idEquipe,
                                                    int idSessao) override {
        std::vector<DtoExecucaoOS> resultado;
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return resultado;
        }

        FiltroHistorico filtro(
            parseData(dataInicio),
            parseData(dataFim),
            idCidadao,
            idEquipe);

        Colecao<ExecucaoOS> col = servicoOrdens_.query(filtro, it->second.idOrdens);
        resultado.reserve(static_cast<std::size_t>(col.size()));
        for (int i = 0; i < col.size(); ++i) {
            resultado.push_back(toDto(col.at(i)));
        }
        return resultado;
    }

    bool percentualSLA(const std::string& dataInicio,
                       const std::string& dataFim,
                       int idCidadao,
                       int idEquipe,
                       double& percentual,
                       int idSessao) override {
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return false;
        }

        FiltroHistorico filtro(
            parseData(dataInicio),
            parseData(dataFim),
            idCidadao,
            idEquipe);

        return servicoOrdens_.slaPercentage(filtro, percentual, it->second.idOrdens);
    }

    bool gerarAlertasPendencia(int idSessaoSistema) override {
        const auto it = sessoes_.find(idSessaoSistema);
        if (it == sessoes_.end()) {
            return false;
        }
        return servicoOrdens_.generatePendingAlerts(it->second.idOrdens);
    }

    std::vector<DtoAlerta> consultarAlertas(int idSessao) override {
        std::vector<DtoAlerta> resultado;
        const auto it = sessoes_.find(idSessao);
        if (it == sessoes_.end()) {
            return resultado;
        }

        FiltroAlerta filtro;
        Colecao<Alerta> col = servicoOrdens_.query(filtro, it->second.idOrdens);
        resultado.reserve(static_cast<std::size_t>(col.size()));
        for (int i = 0; i < col.size(); ++i) {
            resultado.push_back(toDto(col.at(i), i + 1));
        }
        return resultado;
    }

private:
    void limparSessoes() {
        for (const auto& par : sessoes_) {
            servicoUsuarios_.remove(par.second.idUsuarios);
            servicoOcorrencias_.remove(par.second.idOcorrencias);
            servicoOrdens_.remove(par.second.idOrdens);
        }
        sessoes_.clear();
    }

    RegraCapacidadeEquipe regraCapacidade_;
    ServicoUsuarios servicoUsuarios_;
    ServicoOcorrencias servicoOcorrencias_;
    ServicoOrdensServico servicoOrdens_;
    std::map<int, SessaoHandles> sessoes_;
    int proximoIdSessaoFachada_;
};

} // namespace

extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFix() {
    return new NucleoUrbanFixImpl();
}

extern "C" URBANFIX_EXPORT void destruirNucleoUrbanFix(INucleoUrbanFix* instancia) {
    delete instancia;
}