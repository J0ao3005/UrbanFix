#ifndef URBANFIX_APLICACAO_URBANFIX_H
#define URBANFIX_APLICACAO_URBANFIX_H

/**
 * \file aplicacao_urbanfix.h
 * \brief A aplicação UrbanFix: ganchos do framework e RAIZ DE COMPOSIÇÃO das 3 camadas.
 *
 * É o único lugar que conhece as três DLLs. O framework chama os ganchos abaixo na ordem
 * que ele decide (inversão de controle) e faz a injeção:
 *   UrbanFixDados (acesso a dados) -> UrbanFixCore (negócio) -> UrbanFixGUI (apresentação).
 */

#include <string>

#include <QApplication>
#include <QMainWindow>

#include "fabrica_acesso_dados.h"
#include "framework_urbanfix.h"
#include "janela_principal.h"
#include "politica_ouro_preto.h"

/**
 * \brief Aplicação UrbanFix com SQLite e interface gráfica, sobre o framework (CRTP).
 */
class AplicacaoUrbanFix : public FrameworkUrbanFix<AplicacaoUrbanFix, PoliticaOuroPreto> {
public:
    /** Entrada: arquivo do banco SQLite (criado na primeira execução). */
    explicit AplicacaoUrbanFix(const std::string& arquivoBanco) : arquivoBanco_(arquivoBanco) {}

    /** Gancho: cria o componente de dados (DLL UrbanFixDados). Saída: acesso a dados. */
    IAcessoDados* criarAcessoDados() { return criarAcessoDadosSqlite(arquivoBanco_.c_str()); }

    /** Gancho: devolve o componente de dados. Entrada: acesso a dados. Saída: nenhuma. */
    void liberarAcessoDados(IAcessoDados* dados) { destruirAcessoDados(dados); }

    /**
     * Gancho obrigatório: cria a janela (DLL UrbanFixGUI) com o núcleo injetado e roda o
     * laço de eventos do Qt.
     * Entrada: núcleo de negócio. Saída: código de saída do Qt.
     */
    int apresentar(INucleoUrbanFix& nucleo) {
        QMainWindow* janela = criarJanelaPrincipal(nucleo);
        janela->show();
        const int codigo = QApplication::exec();
        delete janela;
        return codigo;
    }

    // prepararDados(): usa o padrão do framework (usuários de demonstração se o banco estiver vazio)

private:
    std::string arquivoBanco_;  ///< arquivo SQLite
};

#endif // URBANFIX_APLICACAO_URBANFIX_H
