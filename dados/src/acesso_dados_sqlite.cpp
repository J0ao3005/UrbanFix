/**
 * \file acesso_dados_sqlite.cpp
 * \brief AcessoDadosSqlite e as funções exportadas pela DLL UrbanFixDados.
 */

#include "acesso_dados_sqlite.h"

#include "conexao_banco.h"
#include "fabrica_acesso_dados.h"

AcessoDadosSqlite::AcessoDadosSqlite(const std::string& caminho)
    : IAcessoDados(), pronto_(ConexaoBanco::instancia().abrir(caminho)), caminho_(caminho),
      usuarios_(), ocorrencias_(), execucoes_(), pendencias_(), alertas_() {}

AcessoDadosSqlite::~AcessoDadosSqlite() {
    if (pronto_) ConexaoBanco::instancia().liberar();
}

bool AcessoDadosSqlite::pronto() const { return pronto_ && ConexaoBanco::instancia().aberta(); }

std::string AcessoDadosSqlite::descricao() const {
    if (!pronto()) return "SQLite indisponível (" + ConexaoBanco::instancia().ultimoErro() + ")";
    return "SQLite: " + caminho_;
}

IMapeador<RegistroUsuario>& AcessoDadosSqlite::usuarios() { return usuarios_; }
IMapeador<RegistroOcorrencia>& AcessoDadosSqlite::ocorrencias() { return ocorrencias_; }
IMapeador<RegistroExecucao>& AcessoDadosSqlite::execucoes() { return execucoes_; }
IMapeador<RegistroPendencia>& AcessoDadosSqlite::pendencias() { return pendencias_; }
IMapeador<RegistroAlerta>& AcessoDadosSqlite::alertas() { return alertas_; }

// Apaga na ordem inversa das dependências entre as tabelas.
void AcessoDadosSqlite::limparTudo() {
    alertas_.removerTodos();
    pendencias_.removerTodos();
    execucoes_.removerTodos();
    ocorrencias_.removerTodos();
    usuarios_.removerTodos();
}

// ------------------------------------------------------------------ fronteira da DLL

IAcessoDados* criarAcessoDadosSqlite(const char* caminhoArquivo) {
    return new AcessoDadosSqlite(caminhoArquivo ? caminhoArquivo : "urbanfix.db");
}

void destruirAcessoDados(IAcessoDados* dados) { delete dados; }
