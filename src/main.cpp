// UrbanFix - aplicação de console (produto).
// Reúne os atores num único menu: Administrador, Cidadão, Equipe de Campo,
// Gestor Público e a rotina interna do Sistema.
// CAMADA DE APRESENTAÇÃO. Enxerga somente a camada de API (src/api) e os objetos
// de domínio (src/dominio): o Makefile a compila sem acesso a src/servicos e
// src/persistencia. Todos os serviços vêm da fábrica abstrata IFabricaUrbanFix,
// que é a dona deles; a aplicação só libera a própria fábrica.

#include <cstdlib>
#include <iostream>
#include <list>
#include <sstream>
#include <string>

#include "constantes.h"
#include "i_fabrica_urbanfix.h"
#include "i_servico_ocorrencias.h"
#include "i_servico_ordens_servico.h"
#include "i_servico_usuarios.h"
#include "utilitarios.h"

namespace {

// ------------------------------------------------------------------ entrada

/** Lê uma linha. Entrada: rótulo exibido. Saída: texto digitado (encerra o programa no fim da entrada). */
std::string lerLinha(const std::string& rotulo) {
    std::cout << rotulo;
    std::string s;
    if (!std::getline(std::cin, s)) std::exit(0);
    return s;
}

/** Lê um inteiro. Entrada: rótulo exibido. Saída: número digitado, ou -1 se inválido. */
int lerInt(const std::string& rotulo) {
    std::istringstream in(lerLinha(rotulo));
    int v = -1;
    in >> v;
    return in.fail() ? -1 : v;
}

/** Lê uma data dd/mm/aaaa. Entrada: rótulo exibido. Saída: data digitada, ou Data() se vazio ou inválido. */
Data lerData(const std::string& rotulo) {
    Data data;
    if (!textoParaData(lerLinha(rotulo + " (dd/mm/aaaa, vazio = sem limite): "), data)) return Data();
    return data;
}

/** Mostra o resultado. Entrada: true se a operação deu certo. Saída: nenhuma (imprime a mensagem). */
void resultado(bool ok) { std::cout << (ok ? ">> Operacao realizada.\n" : ">> Operacao recusada.\n"); }

// ------------------------------------------------------------------ saída

/** Imprime uma ocorrência. Entrada: ocorrência. Saída: nenhuma. */
void mostrar(const Ocorrencia& o) {
    const DadosOcorrencia& d = o.details();
    std::cout << "  #" << o.id() << " | " << d.title() << " | " << d.date().toString() << " "
              << d.startTime() << " | " << d.place() << " | " << d.category() << " (" << d.weight()
              << ") | equipe " << o.teamId() << " | " << o.status() << "\n";
}

/** Imprime uma execução de OS. Entrada: execução. Saída: nenhuma. */
void mostrar(const ExecucaoOS& e) {
    std::cout << "  OS da ocorrencia #" << e.occurrenceId() << " | " << e.status() << " | foto "
              << e.proofPhoto() << " | equipe " << e.teamId() << "\n";
}

/** Imprime uma coleção de ocorrências. Entrada: coleção. Saída: nenhuma. */
void listar(const Colecao<Ocorrencia>& c) {
    if (c.empty()) std::cout << "  (nenhuma ocorrencia)\n";
    for (Iterador<Ocorrencia> it = c.iterator(); it.hasNext();) mostrar(it.next());
}

/** Imprime uma coleção de execuções. Entrada: coleção. Saída: nenhuma. */
void listar(const Colecao<ExecucaoOS>& c) {
    if (c.empty()) std::cout << "  (nenhum registro)\n";
    for (Iterador<ExecucaoOS> it = c.iterator(); it.hasNext();) mostrar(it.next());
}

// ------------------------------------------------------------------ aplicação

// Aplicação de console: guarda a fábrica do componente, os serviços (pelas
// interfaces), os usuários cadastrados e a regra da prefeitura.
class Aplicacao {
public:
    /** Construtor. Entradas: nenhuma. Saída: aplicação com Administrador e Sistema da carga inicial e a regra de capacidade plugada. */
    Aplicacao()
        : cadastrados_(),
          admin_(1, DadosUsuario("Administrador", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR)),
          sistema_(2, DadosUsuario("Sistema", Data(1980, 1, 1), "Prefeitura", Papel::SISTEMA)),
          fabrica_(criarFabricaUrbanFix()),
          usuarios_(fabrica_->criarServicoUsuarios()),
          ocorrencias_(fabrica_->criarServicoOcorrencias()),
          ordens_(fabrica_->criarServicoOrdensServico()),
          capacidade_(fabrica_->criarRegraCapacidadeEquipe(5, 1)) {
        ocorrencias_.add(capacidade_);  // configuração da prefeitura: 5 ativas e 1 Pesado/dia
    }

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (a fábrica destrói os serviços e a regra). */
    ~Aplicacao() { delete fabrica_; }

    /** Laço do menu principal. Entradas: nenhuma (lê do teclado). Saída: nenhuma (termina na opção 0). */
    void executar() {
        for (;;) {
            std::cout << "\n===== UrbanFix =====\n"
                      << "1. Entrar como Administrador\n"
                      << "2. Entrar como usuario cadastrado\n"
                      << "3. Executar rotina de alertas (Sistema)\n"
                      << "4. Carregar dados de demonstracao\n"
                      << "0. Sair\n";
            int op = lerInt("Opcao: ");
            if (op == 0) return;
            if (op == 1) sessao(admin_);
            else if (op == 2) entrarComoUsuario();
            else if (op == 3) rotinaAlertas();
            else if (op == 4) demonstracao();
        }
    }

private:
    // Os Usuarios ficam numa std::list para que os endereços não mudem,
    // pois cada Sessao guarda uma referência ao Usuario.
    std::list<Usuario> cadastrados_;
    Usuario admin_;
    Usuario sistema_;
    IFabricaUrbanFix* fabrica_;           // dona de todos os objetos abaixo
    IServicoUsuarios& usuarios_;          // interfaces: a aplicação não conhece as classes concretas
    IServicoOcorrencias& ocorrencias_;
    IServicoOrdensServico& ordens_;
    Regra<DadosOcorrencia>& capacidade_;

    Aplicacao(const Aplicacao&);             // cópia proibida (dona da fábrica)
    Aplicacao& operator=(const Aplicacao&);  // atribuição proibida

    struct Ids {
        int usuarios, ocorrencias, ordens;
    };

    /** Abre a sessão nos três serviços. Entrada: sessão (deve existir até fechar()). Saída: ids de sessão. */
    Ids abrir(const Sessao& s) {
        Ids ids;
        ids.usuarios = usuarios_.add(s);
        ids.ocorrencias = ocorrencias_.add(s);
        ids.ordens = ordens_.add(s);
        return ids;
    }

    /** Encerra a sessão nos três serviços. Entrada: ids devolvidos por abrir(). Saída: nenhuma. */
    void fechar(const Ids& ids) {
        usuarios_.remove(ids.usuarios);
        ocorrencias_.remove(ids.ocorrencias);
        ordens_.remove(ids.ordens);
    }

    /** Cadastra um usuário e guarda a cópia. Entradas: dados e idSessao do Administrador. Saída: true se cadastrou. */
    bool cadastrar(const DadosUsuario& dados, int idSessaoAdmin) {
        Usuario novo;
        if (!usuarios_.registrar(dados, novo, idSessaoAdmin)) return false;
        cadastrados_.push_back(novo);
        return true;
    }

    /** Lista os usuários e abre a sessão do escolhido. Entradas: nenhuma (lê do teclado). Saída: nenhuma. */
    void entrarComoUsuario() {
        if (cadastrados_.empty()) {
            std::cout << "Nenhum usuario cadastrado.\n";
            return;
        }
        for (std::list<Usuario>::const_iterator it = cadastrados_.begin(); it != cadastrados_.end(); ++it) {
            std::cout << "  " << it->id() << " - " << it->name() << " (" << it->role();
            if (it->teamId()) std::cout << ", equipe " << it->teamId();
            std::cout << ")\n";
        }
        int id = lerInt("Id do usuario: ");
        for (std::list<Usuario>::const_iterator it = cadastrados_.begin(); it != cadastrados_.end(); ++it)
            if (it->id() == id) {
                sessao(*it);
                return;
            }
        std::cout << "Usuario nao encontrado.\n";
    }

    /** Executa a rotina de alertas com a sessão do Sistema. Entradas: nenhuma. Saída: nenhuma (imprime o resultado). */
    void rotinaAlertas() {
        Sessao s(sistema_);
        int id = ordens_.add(s);
        resultado(ordens_.generatePendingAlerts(id));
        ordens_.remove(id);
    }

    /** Abre a sessão do usuário e mostra o menu do papel. Entrada: usuário. Saída: nenhuma. */
    void sessao(const Usuario& u) {
        Sessao s(u);
        Ids ids = abrir(s);
        std::cout << "\nOla, " << u.name() << " (" << u.role() << ").\n";
        if (u.role() == Papel::ADMINISTRADOR) menuAdministrador(ids);
        else if (u.role() == Papel::CIDADAO) menuCidadao(ids);
        else if (u.role() == Papel::EQUIPE_CAMPO) menuEquipe(ids, u.teamId());
        else if (u.role() == Papel::GESTOR) menuGestor(ids);
        fechar(ids);
    }

    // ---- consultas compartilhadas ----

    /** Pergunta os filtros e lista ocorrências. Entradas: ids da sessão e se pergunta a equipe. Saída: nenhuma. */
    void consultarOcorrencias(const Ids& ids, bool perguntarEquipe) {
        Data ini = lerData("Inicio");
        Data fim = lerData("Fim");
        std::string sit = lerLinha("Situacao (Confirmada/Realizada/Impedida, vazio = todas): ");
        int equipe = perguntarEquipe ? lerInt("Equipe (0 = todas): ") : 0;
        listar(ocorrencias_.query(FiltroOcorrencia(ini, fim, sit, equipe < 0 ? 0 : equipe), ids.ocorrencias));
    }

    /** Pergunta os filtros, lista o histórico e mostra o SLA. Entradas: ids da sessão e se pergunta cidadão/equipe. Saída: nenhuma. */
    void consultarHistorico(const Ids& ids, bool perguntarFiltros) {
        Data ini = lerData("Inicio");
        Data fim = lerData("Fim");
        int cidadao = 0, equipe = 0;
        if (perguntarFiltros) {
            cidadao = lerInt("Id do cidadao (0 = todos): ");
            equipe = lerInt("Equipe (0 = todas): ");
        }
        FiltroHistorico f(ini, fim, cidadao < 0 ? 0 : cidadao, equipe < 0 ? 0 : equipe);
        listar(ordens_.query(f, ids.ordens));
        double perc = 0;
        if (ordens_.slaPercentage(f, perc, ids.ordens))
            std::cout << "  Cumprimento de SLA: " << perc << "%\n";
        else
            std::cout << "  Cumprimento de SLA: sem execucoes no periodo\n";
    }

    // ---- menus por papel ----

    /** Menu do Administrador. Entrada: ids da sessão. Saída: nenhuma. */
    void menuAdministrador(const Ids& ids) {
        for (;;) {
            std::cout << "\n[Administrador] 1. Cadastrar usuario  2. Consultar ocorrencias  "
                         "3. Historico e SLA  0. Sair\n";
            int op = lerInt("Opcao: ");
            if (op == 0) return;
            if (op == 1) {
                std::string nome = lerLinha("Nome: ");
                Data nasc = lerData("Nascimento");
                std::string vinculo = lerLinha("Vinculo: ");
                std::cout << "Papel: 1. Cidadao  2. Equipe de Campo  3. Gestor Publico\n";
                int p = lerInt("Papel: ");
                std::string papel = p == 2 ? Papel::EQUIPE_CAMPO : (p == 3 ? Papel::GESTOR : Papel::CIDADAO);
                int equipe = (p == 2 || p == 3) ? lerInt("Equipe: ") : 0;
                resultado(cadastrar(DadosUsuario(nome, nasc, vinculo, papel, equipe), ids.usuarios));
            } else if (op == 2) {
                consultarOcorrencias(ids, true);
            } else if (op == 3) {
                consultarHistorico(ids, true);
            }
        }
    }

    /** Menu do Cidadão. Entrada: ids da sessão. Saída: nenhuma. */
    void menuCidadao(const Ids& ids) {
        for (;;) {
            std::cout << "\n[Cidadao] 1. Registrar ocorrencia  2. Minhas ocorrencias  "
                         "3. Meu historico e SLA  0. Sair\n";
            int op = lerInt("Opcao: ");
            if (op == 0) return;
            if (op == 1) {
                std::string titulo = lerLinha("Titulo: ");
                Data data = lerData("Data");
                std::string hora = lerLinha("Horario (HH:MM): ");
                std::string endereco = lerLinha("Endereco/GPS: ");
                std::string foto = lerLinha("Arquivo da foto: ");
                std::string categoria = lerLinha("Categoria (Pavimentacao/Iluminacao/Limpeza): ");
                std::string porte = lerLinha("Porte (Leve/Pesado): ");
                int equipe = lerInt("Equipe responsavel: ");
                Ocorrencia nova;
                bool ok = ocorrencias_.registrar(
                    DadosOcorrencia(titulo, data, hora, endereco, foto, categoria, porte, equipe),
                    nova, ids.ocorrencias);
                resultado(ok);
                if (ok) std::cout << "  Protocolo: " << nova.id() << "\n";
            } else if (op == 2) {
                consultarOcorrencias(ids, false);
            } else if (op == 3) {
                consultarHistorico(ids, false);
            }
        }
    }

    /** Menu da Equipe de Campo. Entradas: ids da sessão e equipe do usuário. Saída: nenhuma. */
    void menuEquipe(const Ids& ids, int equipe) {
        for (;;) {
            std::cout << "\n[Equipe " << equipe << "] 1. Fila pendente  2. Registrar execucao de OS  "
                         "3. Tempo de resolucao  4. Historico e SLA da equipe  0. Sair\n";
            int op = lerInt("Opcao: ");
            if (op == 0) return;
            if (op == 1) {
                listar(ordens_.listPending(equipe, ids.ordens));
            } else if (op == 2) {
                int id = lerInt("Protocolo da ocorrencia: ");
                std::cout << "Situacao: 1. Concluida  2. Impedida\n";
                std::string sit = lerInt("Situacao: ") == 2 ? SituacaoExecucao::IMPEDIDA
                                                            : SituacaoExecucao::CONCLUIDA;
                std::string foto = lerLinha("Foto de comprovacao: ");
                Data data = lerData("Data do reparo (vazio = agora)");
                std::string hora = data.isNull() ? "" : lerLinha("Horario do reparo (HH:MM): ");
                resultado(ordens_.record(id, ExecucaoOS(id, sit, foto, data, hora), ids.ordens));
            } else if (op == 3) {
                int id = lerInt("Protocolo da ocorrencia: ");
                int minutos = 0;
                if (ordens_.resolutionTime(id, minutos, ids.ordens))
                    std::cout << "  Resolvida em " << minutos / 60 << " h " << minutos % 60 << " min\n";
                else
                    std::cout << "  Sem tempo de resolucao para essa ocorrencia.\n";
            } else if (op == 4) {
                consultarHistorico(ids, false);
            }
        }
    }

    /** Menu do Gestor Público. Entrada: ids da sessão. Saída: nenhuma. */
    void menuGestor(const Ids& ids) {
        for (;;) {
            std::cout << "\n[Gestor] 1. Consultar ocorrencias  2. Historico e SLA  3. Meus alertas  0. Sair\n";
            int op = lerInt("Opcao: ");
            if (op == 0) return;
            if (op == 1) {
                consultarOcorrencias(ids, true);
            } else if (op == 2) {
                consultarHistorico(ids, true);
            } else if (op == 3) {
                Colecao<Alerta> alertas = ordens_.query(FiltroAlerta(), ids.ordens);
                if (alertas.empty()) std::cout << "  (nenhum alerta)\n";
                for (Iterador<Alerta> it = alertas.iterator(); it.hasNext();) {
                    PendenciaSLA p;
                    if (ordens_.pendingSla(it.next().pendingSlaId(), p, ids.ordens))
                        std::cout << "  SLA pendente na ocorrencia #" << p.occurrenceId()
                                  << " (equipe " << p.teamId() << ")\n";
                }
            }
        }
    }

    /** Cadastra Carlos, Marina e João para demonstração. Entradas: nenhuma. Saída: nenhuma. */
    void demonstracao() {
        Sessao s(admin_);
        int id = usuarios_.add(s);
        bool ok = cadastrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), id);
        ok = cadastrar(DadosUsuario("Marina Costa", Data(1985, 4, 10), "Prefeitura", Papel::GESTOR, 2), id) && ok;
        ok = cadastrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO), id) && ok;
        usuarios_.remove(id);
        std::cout << (ok ? "Cadastrados: Carlos (Equipe 2), Marina (Gestora 2) e Joao (Cidadao).\n"
                         : "Dados de demonstracao ja carregados.\n");
    }
};

}  // namespace

/** Ponto de entrada do produto. Entradas: nenhuma. Saída: 0 ao sair pelo menu. */
int main() {
    Aplicacao app;
    app.executar();
    return 0;
}
