/**
 * \file nucleo_urbanfix_impl.cpp
 * \brief Implementação da fachada INucleoUrbanFix (DLL UrbanFixCore, lógica de negócio).
 *
 * Adapta os DTOs da fronteira da DLL para a API do componente (serviços, fábrica e
 * repositório). Recebe por injeção o acesso a dados e as regras (Sprint 10).
 */

#include "../include/i_nucleo_urbanfix.h"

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
#include "i_fabrica_urbanfix.h"
#include "i_repositorio.h"
#include "i_servico_ocorrencias.h"
#include "i_servico_ordens_servico.h"
#include "i_servico_usuarios.h"
#include "sessao.h"
#include "usuario.h"
#include "utilitarios.h"
#include "handle_body.h"
#include "handle_body_apoio.h"
#include "i_acesso_dados.h"
#include "sistema_composto.h"
#include "sistema_equipe.h"

namespace {

std::string trim(const std::string& s) { return aparar(s); }

// Aceita "dd/mm/aaaa" (padrao Data::toString) e "aaaa-mm-dd" (funcao global textoParaData).
// Texto vazio retorna Data() (nula, usada em filtros sem limite).
Data parseData(const std::string& texto) {
    Data data;
    if (!textoParaData(texto, data)) {
        return Data(1, 1, 1); // nao nula e invalida (rejeitada pela validacao)
    }
    return data;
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

    const PendenciaSLA* pend = repositorio().findPendingSla(a.pendingSlaId());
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

// Body (Sprint 8): guarda os dados da fachada e faz o trabalho.
// Sprint 10: recebe por INJEÇÃO o acesso a dados e as regras escolhidas pela aplicação.
class NucleoUrbanFixImplBody : public Body {
public:
    // Corpo padrão (usado pelo Handle<T>): só memória e regras padrão.
    NucleoUrbanFixImplBody() : NucleoUrbanFixImplBody(nullptr, ConfiguracaoRegras()) {}

    NucleoUrbanFixImplBody(IAcessoDados* dados, const ConfiguracaoRegras& regras)
        : fabrica_(criarFabricaUrbanFix())
        , regras_(regras)
        , regraCapacidade_(fabrica_->criarRegraCapacidadeEquipe(regras.maxAtivasPorEquipe,
                                                                regras.maxPesadosPorDia))
        , servicoUsuarios_(fabrica_->criarServicoUsuarios())
        , servicoOcorrencias_(fabrica_->criarServicoOcorrencias())
        , servicoOrdens_(fabrica_->criarServicoOrdensServico())
        , dados_(nullptr)
        , proximoIdSessaoFachada_(1)
    {
        servicoOcorrencias_.add(regraCapacidade_);
        servicoOrdens_.setSlaHours(regras.prazoSlaHoras);
        // injeção do acesso a dados no repositório (o singleton carrega o que está no banco)
        if (dados && repositorio().setStorage(dados)) dados_ = dados;
    }

    ~NucleoUrbanFixImplBody() {
        limparSessoes();
        // devolve o repositório ao modo memória se o banco injetado ainda for o deste núcleo
        if (dados_ && repositorio().storage() == dados_) repositorio().setStorage(nullptr);
    }

    std::string descricaoArmazenamento() const {
        return dados_ ? dados_->descricao() : std::string("Memoria (sem banco)");
    }

    ConfiguracaoRegras regras() const { return regras_; }

    // Composite: raiz (município) -> regional -> uma folha por equipe de campo. O valor de
    // cada nó é calculado pela recursão do padrão (o composto soma os filhos).
    std::vector<DtoNoSistema> consultarSistemas() const {
        SistemaComposto municipio("Prefeitura de Ouro Preto");
        SistemaComposto infraestrutura("Zeladoria urbana");
        municipio.add(infraestrutura);

        std::vector<std::unique_ptr<SistemaEquipe>> equipes;
        std::vector<int> vistas;
        for (const auto& u : repositorio().users()) {
            if (u.role() != Papel::EQUIPE_CAMPO) continue;
            bool repetida = false;
            for (int id : vistas) repetida = repetida || id == u.teamId();
            if (repetida) continue;  // uma folha por equipe (não conta duas vezes)
            vistas.push_back(u.teamId());
            equipes.push_back(std::make_unique<SistemaEquipe>(
                "Equipe " + std::to_string(u.teamId()) + " - " + u.name(), u.teamId()));
            infraestrutura.add(*equipes.back());
        }

        std::vector<DtoNoSistema> nos;
        nos.push_back(no(municipio, 0, true));
        nos.push_back(no(infraestrutura, 1, true));
        for (const auto& e : equipes) nos.push_back(no(*e, 2, false));
        return nos;
    }

    std::string versaoNucleo() const {
        const IRepositorio& repo = repositorio();
        const int total = static_cast<int>(repo.occurrences().size());
        return "UrbanFixCore DLL v2.0 | Usuarios: " +
               std::to_string(repo.users().size()) +
               " | Ocorrencias: " + std::to_string(total);
    }

    int totalOcorrencias() const {
        return static_cast<int>(repositorio().occurrences().size());
    }

    void inicializarDadosIniciais() {
        IRepositorio& repo = repositorio();
        if (!repo.users().empty()) {
            return;
        }

        repo.addUser(Usuario(
            repo.newId(),
            DadosUsuario("Administrador UrbanFix", Data(1990, 1, 1), "Prefeitura", Papel::ADMINISTRADOR, 0)));
        repo.addUser(Usuario(
            repo.newId(),
            DadosUsuario("Sistema SLA", Data(2000, 1, 1), "Sistema", Papel::SISTEMA, 0)));
        repo.addUser(Usuario(
            repo.newId(),
            DadosUsuario("Equipe Pavimentacao 01", Data(1988, 5, 10), "Prefeitura", Papel::EQUIPE_CAMPO, 1)));
        repo.addUser(Usuario(
            repo.newId(),
            DadosUsuario("Gestor Infraestrutura", Data(1985, 3, 20), "Prefeitura", Papel::GESTOR, 1)));
        repo.addUser(Usuario(
            repo.newId(),
            DadosUsuario("Joao Cidadao", Data(1998, 7, 15), "Comunidade", Papel::CIDADAO, 0)));
    }

    void resetarEstado() {
        limparSessoes();
        repositorio().clear();
    }

    int abrirSessao(int idUsuario) {
        const Usuario* encontrado = repositorio().findUser(idUsuario);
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

    int abrirSessaoSistema() {
        IRepositorio& repo = repositorio();
        for (const auto& u : repo.users()) {
            if (u.role() == Papel::SISTEMA) {
                return abrirSessao(u.id());
            }
        }
        const int idSistema = repo.newId();
        repo.addUser(Usuario(
            idSistema,
            DadosUsuario("Sistema SLA", Data(2000, 1, 1), "Sistema", Papel::SISTEMA, 0)));
        return abrirSessao(idSistema);
    }

    bool registrarUsuario(const DtoDadosUsuario& dados,
                          DtoUsuario& criado,
                          int idSessao) {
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

    std::vector<DtoUsuario> listarUsuarios() const {
        std::vector<DtoUsuario> resultado;
        const auto& usuarios = repositorio().users();
        resultado.reserve(usuarios.size());
        for (const auto& u : usuarios) {
            resultado.push_back(toDto(u));
        }
        return resultado;
    }

    bool registrarOcorrencia(const DtoDadosOcorrencia& dados,
                             DtoOcorrencia& criada,
                             int idSessao) {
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
                                                    int idSessao) {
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
                                                        int idSessao) const {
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
                             int idSessao) {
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
                               int idSessao) const {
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
                                                    int idSessao) {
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
                       int idSessao) {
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

    bool gerarAlertasPendencia(int idSessaoSistema) {
        const auto it = sessoes_.find(idSessaoSistema);
        if (it == sessoes_.end()) {
            return false;
        }
        return servicoOrdens_.generatePendingAlerts(it->second.idOrdens);
    }

    std::vector<DtoAlerta> consultarAlertas(int idSessao) {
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
    static DtoNoSistema no(const Sistema& sistema, int nivel, bool composto) {
        DtoNoSistema dto;
        dto.nome = sistema.getName();
        dto.nivel = nivel;
        dto.ocorrenciasAtivas = sistema.getValue();
        dto.composto = composto;
        return dto;
    }

    void limparSessoes() {
        for (const auto& par : sessoes_) {
            servicoUsuarios_.remove(par.second.idUsuarios);
            servicoOcorrencias_.remove(par.second.idOcorrencias);
            servicoOrdens_.remove(par.second.idOrdens);
        }
        sessoes_.clear();
    }

    // Fábrica abstrata do componente (Sprint 7): dona dos serviços e da regra abaixo.
    std::unique_ptr<IFabricaUrbanFix> fabrica_;
    ConfiguracaoRegras regras_;
    Regra<DadosOcorrencia>& regraCapacidade_;
    IServicoUsuarios& servicoUsuarios_;
    IServicoOcorrencias& servicoOcorrencias_;
    IServicoOrdensServico& servicoOrdens_;
    IAcessoDados* dados_;  // acesso a dados injetado (não pertence ao núcleo)
    std::map<int, SessaoHandles> sessoes_;
    int proximoIdSessaoFachada_;
};

// Handle (Sprint 8): implementa a interface da DLL e delega ao body. O Handle<T> do
// professor cria o body (new T) e o destrói junto com a última referência.
class NucleoUrbanFixImpl final : public INucleoUrbanFix, public Handle<NucleoUrbanFixImplBody> {
public:
    NucleoUrbanFixImpl() = default;
    // Injeção (Sprint 10): troca o corpo padrão pelo corpo com o banco e as regras recebidos.
    NucleoUrbanFixImpl(IAcessoDados* dados, const ConfiguracaoRegras& regras) {
        trocarCorpo(pImpl_, new NucleoUrbanFixImplBody(dados, regras));
    }
    // As sessões abertas pertencem a uma única fachada: cópia proibida, como nos serviços.
    NucleoUrbanFixImpl(const NucleoUrbanFixImpl&) = delete;
    NucleoUrbanFixImpl& operator=(const NucleoUrbanFixImpl&) = delete;

    std::string versaoNucleo() const override {
        return pImpl_->versaoNucleo();
    }

    int totalOcorrencias() const override {
        return pImpl_->totalOcorrencias();
    }

    void inicializarDadosIniciais() override {
        pImpl_->inicializarDadosIniciais();
    }

    void resetarEstado() override {
        pImpl_->resetarEstado();
    }

    int abrirSessao(int idUsuario) override {
        return pImpl_->abrirSessao(idUsuario);
    }

    int abrirSessaoSistema() override {
        return pImpl_->abrirSessaoSistema();
    }

    bool registrarUsuario(const DtoDadosUsuario& dados,
                          DtoUsuario& criado,
                          int idSessao) override {
        return pImpl_->registrarUsuario(dados, criado, idSessao);
    }

    std::vector<DtoUsuario> listarUsuarios() const override {
        return pImpl_->listarUsuarios();
    }

    bool registrarOcorrencia(const DtoDadosOcorrencia& dados,
                             DtoOcorrencia& criada,
                             int idSessao) override {
        return pImpl_->registrarOcorrencia(dados, criada, idSessao);
    }

    std::vector<DtoOcorrencia> consultarOcorrencias(const std::string& dataInicio,
                                                    const std::string& dataFim,
                                                    const std::string& situacao,
                                                    int idEquipe,
                                                    int idSessao) override {
        return pImpl_->consultarOcorrencias(dataInicio, dataFim, situacao, idEquipe, idSessao);
    }

    std::vector<DtoOcorrencia> listarFilaPendenteEquipe(int idEquipe,
                                                        int idSessao) const override {
        return pImpl_->listarFilaPendenteEquipe(idEquipe, idSessao);
    }

    bool registrarExecucaoOS(int protocoloOcorrencia,
                             const DtoExecucaoOS& execucao,
                             int idSessao) override {
        return pImpl_->registrarExecucaoOS(protocoloOcorrencia, execucao, idSessao);
    }

    bool tempoResolucaoMinutos(int protocoloOcorrencia,
                               int& minutos,
                               int idSessao) const override {
        return pImpl_->tempoResolucaoMinutos(protocoloOcorrencia, minutos, idSessao);
    }

    std::vector<DtoExecucaoOS> consultarHistoricoOS(const std::string& dataInicio,
                                                    const std::string& dataFim,
                                                    int idCidadao,
                                                    int idEquipe,
                                                    int idSessao) override {
        return pImpl_->consultarHistoricoOS(dataInicio, dataFim, idCidadao, idEquipe, idSessao);
    }

    bool percentualSLA(const std::string& dataInicio,
                       const std::string& dataFim,
                       int idCidadao,
                       int idEquipe,
                       double& percentual,
                       int idSessao) override {
        return pImpl_->percentualSLA(dataInicio, dataFim, idCidadao, idEquipe, percentual, idSessao);
    }

    bool gerarAlertasPendencia(int idSessaoSistema) override {
        return pImpl_->gerarAlertasPendencia(idSessaoSistema);
    }

    std::vector<DtoAlerta> consultarAlertas(int idSessao) override {
        return pImpl_->consultarAlertas(idSessao);
    }

    std::string descricaoArmazenamento() const override {
        return pImpl_->descricaoArmazenamento();
    }

    ConfiguracaoRegras regras() const override { return pImpl_->regras(); }

    std::vector<DtoNoSistema> consultarSistemas() const override {
        return pImpl_->consultarSistemas();
    }
};

} // namespace

extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFix() {
    return new NucleoUrbanFixImpl();
}

extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFixCom(IAcessoDados* dados,
                                                                   const ConfiguracaoRegras* regras) {
    return new NucleoUrbanFixImpl(dados, regras ? *regras : ConfiguracaoRegras());
}

extern "C" URBANFIX_EXPORT void destruirNucleoUrbanFix(INucleoUrbanFix* instancia) {
    delete instancia;
}