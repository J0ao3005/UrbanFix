/**
 * \file cenarios.cpp
 * \brief Passos dos cenários BDD (um bloco por cenário dos arquivos .feature da pasta features).
 */

#undef NDEBUG
#include "cenarios.h"

#include <cassert>
#include <cmath>
#include <ctime>

#include "acesso_dados_memoria.h"
#include "bdd.h"
#include "filtro_historico.h"
#include "i_sistema.h"
#include "mundo.h"

// =====================================================================
// features/registro_ocorrencias.feature
// =====================================================================
void funcionalidadeRegistroOcorrencias() {
    Bdd::funcionalidade("Registro de ocorrencias urbanas");

    {
        Bdd::cenario("Cidadao registra uma ocorrencia leve");
        Mundo m;
        Bdd::dado("que a prefeitura usa a regra de capacidade 5 ativas / 1 pesado por dia");
        Bdd::quando("Joao registra um buraco leve na \"Rua Treze, 23\" para a equipe 2");
        const int protocolo = m.joaoRegistra("Rua Treze, 23", Data(2026, 10, 13), Porte::LEVE, 2);
        Bdd::entao("a ocorrencia fica \"Confirmada\" com um protocolo novo");
        assert(protocolo >= 100 && m.situacao(protocolo) == SituacaoOcorrencia::CONFIRMADA);
        Bdd::e("o prazo de resolucao e de 48 horas a partir da abertura");
        std::time_t abertura = 0, prazo = 0;
        const DadosOcorrencia& d = repositorio().findOccurrence(protocolo)->details();
        assert(d.limitTime(0, abertura) && d.limitTime(Sla::HORAS, prazo));
        assert(prazo - abertura == 48 * 3600);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("Segundo servico pesado no mesmo dia e recusado");
        Mundo m;
        Bdd::dado("que Joao ja registrou um servico pesado para a equipe 2 em 13/10/2026");
        assert(m.joaoRegistra("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2) > 0);
        Bdd::quando("Joao registra outro servico pesado para a equipe 2 no mesmo dia");
        const int segundo = m.joaoRegistra("Rua Dois, 10", Data(2026, 10, 13), Porte::PESADO, 2);
        Bdd::entao("o registro e recusado pela regra de capacidade");
        assert(segundo == 0 && repositorio().occurrences().size() == 1);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("Endereco com servico ativo na mesma categoria e recusado");
        Mundo m;
        Bdd::dado("que existe uma ocorrencia ativa de pavimentacao na \"Rua Treze, 23\"");
        assert(m.joaoRegistra("Rua Treze, 23", Data(2026, 10, 13), Porte::LEVE, 2) > 0);
        Bdd::quando("Joao registra outra ocorrencia de pavimentacao no mesmo endereco");
        const int repetida = m.joaoRegistra("Rua Treze, 23", Data(2026, 10, 14), Porte::LEVE, 2);
        Bdd::entao("o registro e recusado");
        assert(repetida == 0);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("So o cidadao registra ocorrencias");
        Mundo m;
        Bdd::quando("a gestora Marina tenta registrar uma ocorrencia");
        Ocorrencia criada;
        const bool aceito = m.ocorrencias.registrar(
            DadosOcorrencia("Poste", Data(2026, 10, 13), "10:15", "Praca", "p.jpg", "Iluminacao",
                            Porte::LEVE, 2),
            criada, m.ocMarina);
        Bdd::entao("o registro e recusado");
        assert(!aceito && criada.id() == 0);
        Bdd::aprovado();
    }
}

// =====================================================================
// features/ordens_servico.feature
// =====================================================================
void funcionalidadeOrdensServico() {
    Bdd::funcionalidade("Execucao de ordens de servico e SLA");

    {
        Bdd::cenario("Execucao dentro do prazo de 48 horas");
        Mundo m;
        Bdd::dado("que Joao registrou uma ocorrencia para a equipe 2 em 13/10/2026 as 10:15");
        const int oc = m.joaoRegistra("Rua A", Data(2026, 10, 13), Porte::LEVE, 2);
        Bdd::quando("Carlos, da equipe 2, registra a execucao em 14/10/2026 as 14:15 com foto");
        assert(m.executa(m.osCarlos, oc, Data(2026, 10, 14), "14:15"));
        Bdd::entao("a execucao fica \"Concluida\"");
        assert(m.situacaoExecucao(oc) == SituacaoExecucao::CONCLUIDA);
        Bdd::e("a ocorrencia passa para \"Realizada\"");
        assert(m.situacao(oc) == SituacaoOcorrencia::REALIZADA);
        Bdd::e("o percentual de SLA cumprido da equipe 2 e 100%");
        double percentual = 0;
        assert(m.ordens.slaPercentage(FiltroHistorico(Data(), Data(), 0, 2), percentual, m.osMarina));
        assert(std::fabs(percentual - 100.0) < 1e-6);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("Execucao depois do prazo");
        Mundo m;
        Bdd::dado("que Joao registrou uma ocorrencia para a equipe 2 em 13/10/2026 as 10:15");
        const int oc = m.joaoRegistra("Rua A", Data(2026, 10, 13), Porte::LEVE, 2);
        Bdd::quando("Carlos registra a execucao em 15/10/2026 as 11:15, 49 horas depois");
        assert(m.executa(m.osCarlos, oc, Data(2026, 10, 15), "11:15"));
        Bdd::entao("a execucao fica \"Concluida com Atraso\"");
        assert(m.situacaoExecucao(oc) == SituacaoExecucao::CONCLUIDA_ATRASO);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("Equipe de outra area nao executa a OS");
        Mundo m;
        Bdd::dado("que Joao registrou uma ocorrencia para a equipe 2");
        const int oc = m.joaoRegistra("Rua A", Data(2026, 10, 13), Porte::LEVE, 2);
        Bdd::quando("Pedro, da equipe 3, tenta registrar a execucao");
        const bool aceito = m.executa(m.osPedro, oc, Data(2026, 10, 14), "09:00");
        Bdd::entao("o registro e recusado e a ocorrencia continua \"Confirmada\"");
        assert(!aceito && m.situacao(oc) == SituacaoOcorrencia::CONFIRMADA);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("Prazo de SLA escolhido pela aplicacao");
        Mundo m;
        Bdd::dado("que a aplicacao configurou o prazo de SLA em 24 horas");
        assert(m.ordens.setSlaHours(24));
        const int oc = m.joaoRegistra("Rua A", Data(2026, 10, 13), Porte::LEVE, 2);
        Bdd::quando("Carlos registra a execucao 26 horas depois da abertura");
        assert(m.executa(m.osCarlos, oc, Data(2026, 10, 14), "12:15"));
        Bdd::entao("a execucao fica \"Concluida com Atraso\"");
        assert(m.situacaoExecucao(oc) == SituacaoExecucao::CONCLUIDA_ATRASO);
        Bdd::aprovado();
    }
}

// =====================================================================
// features/sistemas.feature
// =====================================================================
void funcionalidadeSistemas() {
    Bdd::funcionalidade("Sistemas formados por sistemas (Composite)");

    {
        Bdd::cenario("O municipio soma as ocorrencias de todos os niveis");
        Mundo m;
        Bdd::dado("que a equipe 2 tem 2 ocorrencias ativas e a equipe 3 tem 1");
        assert(m.joaoRegistra("Rua A", Data(2026, 10, 13), Porte::LEVE, 2) > 0);
        assert(m.joaoRegistra("Rua B", Data(2026, 10, 13), Porte::LEVE, 2) > 0);
        assert(m.joaoRegistra("Rua C", Data(2026, 10, 13), Porte::LEVE, 3) > 0);
        Bdd::e("que \"Ouro Preto\" contem \"Centro\" (equipe 2) e \"Bairros\" (equipe 3)");
        ISistemaComposto& ouroPreto = m.fabrica->criarSistemaComposto("Ouro Preto");
        ISistemaComposto& centro = m.fabrica->criarSistemaComposto("Centro");
        ISistemaComposto& bairros = m.fabrica->criarSistemaComposto("Bairros");
        assert(centro.add(m.fabrica->criarSistemaEquipe("Equipe 2", 2)));
        assert(bairros.add(m.fabrica->criarSistemaEquipe("Equipe 3", 3)));
        assert(ouroPreto.add(centro) && ouroPreto.add(bairros));
        Bdd::quando("a gestora consulta as ocorrencias ativas de cada sistema");
        const Sistema& visto = ouroPreto;  // o cliente trata todos pela mesma interface
        Bdd::entao("\"Centro\" mostra 2, \"Bairros\" mostra 1 e \"Ouro Preto\" mostra 3");
        assert(centro.getValue() == 2 && bairros.getValue() == 1 && visto.getValue() == 3);
        Bdd::aprovado();
    }
    {
        Bdd::cenario("A estrutura e sempre uma arvore");
        Mundo m;
        ISistemaComposto& ouroPreto = m.fabrica->criarSistemaComposto("Ouro Preto");
        ISistemaComposto& centro = m.fabrica->criarSistemaComposto("Centro");
        ISistemaComposto& outro = m.fabrica->criarSistemaComposto("Outro");
        Bdd::dado("que a regional \"Centro\" ja pertence ao sistema \"Ouro Preto\"");
        assert(ouroPreto.add(centro));
        Bdd::quando("alguem tenta incluir \"Centro\" em outro sistema ou \"Ouro Preto\" dentro de \"Centro\"");
        const bool emDois = outro.add(centro);
        const bool ciclo = centro.add(ouroPreto);
        Bdd::entao("as duas inclusoes sao recusadas");
        assert(!emDois && !ciclo && ouroPreto.size() == 1 && centro.size() == 0);
        Bdd::aprovado();
    }
}

// =====================================================================
// features/persistencia.feature
// =====================================================================
void funcionalidadePersistencia() {
    Bdd::funcionalidade("Persistencia dos dados (Data Mapper)");

    Bdd::cenario("Os registros sobrevivem ao fechamento do aplicativo");
    AcessoDadosMemoria banco;
    int protocolo = 0;
    {
        Bdd::dado("que o repositorio recebeu um banco de dados injetado");
        Mundo m(&banco);
        Bdd::quando("Joao registra uma ocorrencia e Carlos registra a execucao");
        protocolo = m.joaoRegistra("Rua A", Data(2026, 10, 13), Porte::LEVE, 2);
        assert(protocolo > 0 && m.executa(m.osCarlos, protocolo, Data(2026, 10, 14), "09:00"));
    }  // o "aplicativo" fecha: o Mundo some e a memoria e apagada
    assert(repositorio().occurrences().empty());

    Bdd::entao("o banco guarda os usuarios, a ocorrencia e a execucao");
    assert(banco.usuarios().listar().size() == 4);
    assert(banco.ocorrencias().listar().size() == 1);
    assert(banco.ocorrencias().listar()[0].situacao == SituacaoOcorrencia::REALIZADA);
    assert(banco.execucoes().listar().size() == 1);

    Bdd::e("ao reabrir o banco os mesmos dados sao recarregados e os protocolos continuam");
    assert(repositorio().setStorage(&banco));
    assert(repositorio().users().size() == 4);
    assert(repositorio().findOccurrence(protocolo) != 0);
    assert(repositorio().findExecution(protocolo)->status() == SituacaoExecucao::CONCLUIDA);
    assert(repositorio().newId() == protocolo + 1);
    repositorio().setStorage(0);
    repositorio().clear();
    Bdd::aprovado();
}
