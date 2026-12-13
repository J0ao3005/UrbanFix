#ifndef URBANFIX_FRAMEWORK_URBANFIX_H
#define URBANFIX_FRAMEWORK_URBANFIX_H

/**
 * \file framework_urbanfix.h
 * \brief INVERSÃO DE CONTROLE em tempo de compilação: o framework UrbanFix (Sprint 10).
 *
 * Quem controla o fluxo de inicialização é o framework, não a aplicação ("não nos
 * chame, nós chamamos você"). A aplicação só escreve os GANCHOS e escolhe a POLÍTICA
 * de regras; os dois são parâmetros de template, então a customização é resolvida
 * pelo compilador:
 *
 * - **Ganchos (CRTP):** a aplicação herda de FrameworkUrbanFix<Aplicacao, Politica> e
 *   declara os métodos que quer customizar (criarAcessoDados, prepararDados,
 *   apresentar...). O framework chama a versão da aplicação sem função virtual; se ela
 *   não declarar um gancho opcional, vale o padrão do framework; se não declarar o
 *   gancho obrigatório apresentar(), o programa não compila.
 * - **Política de regras:** uma classe só com constantes (veja PoliticaPadrao). O
 *   framework a valida com static_assert: uma política inválida (ex.: prazo de SLA zero)
 *   é recusada na compilação, antes de o programa existir.
 *
 * O fluxo controlado pelo framework também é onde as camadas são ligadas por
 * INJEÇÃO: o acesso a dados criado pela aplicação é injetado no núcleo de negócio, e o
 * núcleo é injetado na apresentação.
 */

#include "i_nucleo_urbanfix.h"

/**
 * \brief Política de regras padrão do UrbanFix (valores do DER).
 *
 * Uma política é qualquer classe com estas três constantes inteiras. A aplicação pode
 * usar esta ou declarar a sua própria.
 */
struct PoliticaPadrao {
    static const int MAX_ATIVAS_POR_EQUIPE = 5;  ///< ocorrências ativas por equipe
    static const int MAX_PESADOS_POR_DIA = 1;    ///< serviços pesados por equipe por dia
    static const int PRAZO_SLA_HORAS = 48;       ///< prazo do SLA de resolução
};

/**
 * \brief Framework do UrbanFix: dono do fluxo de inicialização (Template Method por CRTP).
 *
 * \tparam Aplicacao a própria classe da aplicação (CRTP): class App : public
 *         FrameworkUrbanFix<App, MinhaPolitica>.
 * \tparam Politica  classe de política com MAX_ATIVAS_POR_EQUIPE, MAX_PESADOS_POR_DIA e
 *         PRAZO_SLA_HORAS, validada em tempo de compilação.
 */
template <class Aplicacao, class Politica = PoliticaPadrao>
class FrameworkUrbanFix {
    static_assert(Politica::MAX_ATIVAS_POR_EQUIPE > 0,
                  "Politica invalida: cada equipe precisa aceitar pelo menos 1 ocorrencia ativa");
    static_assert(Politica::MAX_PESADOS_POR_DIA >= 0 &&
                      Politica::MAX_PESADOS_POR_DIA <= Politica::MAX_ATIVAS_POR_EQUIPE,
                  "Politica invalida: servicos pesados por dia entre 0 e o maximo de ativas");
    static_assert(Politica::PRAZO_SLA_HORAS > 0 && Politica::PRAZO_SLA_HORAS <= 720,
                  "Politica invalida: prazo de SLA entre 1 e 720 horas");

public:
    /**
     * Fluxo de execução controlado pelo framework:
     *  1. aplicação cria o acesso a dados        (gancho criarAcessoDados)
     *  2. framework cria o núcleo de negócio e INJETA nele o acesso a dados e as regras
     *  3. aplicação prepara os dados             (gancho prepararDados)
     *  4. aplicação apresenta o núcleo ao usuário (gancho obrigatório apresentar)
     *  5. framework libera o núcleo; a aplicação libera os dados (gancho liberarAcessoDados)
     * Entradas: nenhuma. Saída: o código devolvido por apresentar() (1 se o núcleo não foi criado).
     */
    int executar() {
        Aplicacao& app = static_cast<Aplicacao&>(*this);

        IAcessoDados* dados = app.criarAcessoDados();
        const ConfiguracaoRegras regras = regrasDaPolitica();
        INucleoUrbanFix* nucleo = criarNucleoUrbanFixCom(dados, &regras);

        int codigo = 1;
        if (nucleo) {
            app.prepararDados(*nucleo);
            codigo = app.apresentar(*nucleo);
        }
        destruirNucleoUrbanFix(nucleo);
        app.liberarAcessoDados(dados);
        return codigo;
    }

    /** Entradas: nenhuma. Saída: as regras da política, prontas para injetar no núcleo. */
    static ConfiguracaoRegras regrasDaPolitica() {
        ConfiguracaoRegras r;
        r.maxAtivasPorEquipe = Politica::MAX_ATIVAS_POR_EQUIPE;
        r.maxPesadosPorDia = Politica::MAX_PESADOS_POR_DIA;
        r.prazoSlaHoras = Politica::PRAZO_SLA_HORAS;
        return r;
    }

    // ---------------- ganchos opcionais (padrões do framework) ----------------
    // A aplicação "sobrescreve" um gancho declarando um método de mesmo nome.

    /** Gancho padrão: sem banco (núcleo só em memória). Entradas: nenhuma. Saída: 0. */
    IAcessoDados* criarAcessoDados() { return nullptr; }

    /** Gancho padrão: cadastra os usuários de demonstração. Entrada: núcleo. Saída: nenhuma. */
    void prepararDados(INucleoUrbanFix& nucleo) { nucleo.inicializarDadosIniciais(); }

    /** Gancho padrão: nada a liberar. Entrada: acesso a dados. Saída: nenhuma. */
    void liberarAcessoDados(IAcessoDados* /*dados*/) {}

protected:
    /** Só a aplicação (classe derivada) constrói. Entradas: nenhuma. Saída: nenhuma. */
    FrameworkUrbanFix() {}
};

#endif // URBANFIX_FRAMEWORK_URBANFIX_H
