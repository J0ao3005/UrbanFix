#ifndef CENARIO_TESTE_H
#define CENARIO_TESTE_H

#include <string>

#include "../../src/dados_ocorrencia.h"
#include "../../src/data.h"
#include "../../src/sessao.h"
#include "../../src/usuario.h"

// Apoio aos testes unitários dos serviços: monta, com o Repositorio limpo, o
// mesmo elenco dos casos de uso do Projeto da API.
//   admin (Administrador, id 1) e sistema (Sistema, id 2): carga inicial, fora do Repositorio
//   carlos (Equipe de Campo, equipe 2), pedro (Equipe de Campo, equipe 3),
//   marina (Gestor Publico, equipe 2), joao e maria (Cidadao): cadastrados pelo Administrador
// Cada usuário tem a sua Sessao, que o teste abre no serviço que estiver testando.
// Cópia proibida: as Sessoes apontam para os Usuarios deste objeto.
struct CenarioTeste {
    Usuario admin, sistema, carlos, pedro, marina, joao, maria;
    Sessao sAdmin, sSistema, sCarlos, sPedro, sMarina, sJoao, sMaria;

    /** Construtor. Entradas: nenhuma. Saída: Repositorio limpo com os 5 usuários cadastrados. */
    CenarioTeste();

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (limpa o Repositorio para o próximo teste). */
    ~CenarioTeste();

private:
    CenarioTeste(const CenarioTeste&);
    CenarioTeste& operator=(const CenarioTeste&);
};

/**
 * Monta os dados de uma ocorrência no formato do CT-01 do Projeto da API.
 * Entradas: endereço, data, porte, equipe e, opcionalmente, categoria, foto e horário.
 * Saída: DadosOcorrencia pronto para registrar.
 */
DadosOcorrencia dadosOcorrencia(const std::string& local, const Data& data, const std::string& porte,
                                int equipe, const std::string& categoria = "Pavimentacao",
                                const std::string& foto = "buraco.jpg",
                                const std::string& horario = "10:15");

/** Imprime a classe aprovada. Entradas: nome da classe e quantidade de funções de teste. Saída: nenhuma. */
void aprovado(const char* classe, int testes);

#endif
