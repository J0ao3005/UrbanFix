#ifndef URBANFIX_BDD_MUNDO_H
#define URBANFIX_BDD_MUNDO_H

/**
 * \file mundo.h
 * \brief O "mundo" dos cenários BDD: o componente montado e os atores do DER.
 *
 * Cada cenário cria um Mundo novo (repositório limpo) e usa só a API pública: a fábrica
 * abstrata IFabricaUrbanFix, as interfaces dos serviços e os objetos de domínio.
 */

#include <string>

#include "constantes.h"
#include "i_fabrica_urbanfix.h"
#include "i_repositorio.h"
#include "i_servico_ocorrencias.h"
#include "i_servico_ordens_servico.h"
#include "i_servico_usuarios.h"
#include "sessao.h"
#include "usuario.h"

/** \brief Componente montado pela fábrica, com os usuários e as sessões dos cenários. */
class Mundo {
public:
    /**
     * Repositório limpo, serviços criados pela fábrica, regra de capacidade 5/1 e os
     * usuários Carlos (equipe 2), Pedro (equipe 3), Marina (gestora, equipe 2) e João (cidadão).
     * Entrada: armazenamento a injetar no repositório (0 = só memória).
     */
    explicit Mundo(IAcessoDados* dados = 0);

    /** Libera a fábrica (e os serviços) e desliga o armazenamento. */
    ~Mundo();

    /**
     * João registra uma ocorrência de pavimentação.
     * Entradas: endereço, data, porte, equipe e horário. Saída: protocolo (0 se recusada).
     */
    int joaoRegistra(const std::string& local, const Data& data, const std::string& porte,
                     int equipe, const std::string& horario = "10:15");

    /**
     * Uma equipe registra a execução de uma OS.
     * Entradas: sessão da equipe (no serviço de OS), protocolo, data e horário do reparo.
     * Saída: true se o registro foi aceito.
     */
    bool executa(int sessaoEquipe, int protocolo, const Data& data, const std::string& horario);

    /** Entrada: protocolo. Saída: situação atual da ocorrência. */
    std::string situacao(int protocolo) const;

    /** Entrada: protocolo. Saída: situação da execução da OS ("" se não executada). */
    std::string situacaoExecucao(int protocolo) const;

    IFabricaUrbanFix* fabrica;          ///< fábrica abstrata (dona dos serviços)
    IServicoUsuarios& usuarios;         ///< serviço de usuários
    IServicoOcorrencias& ocorrencias;   ///< serviço de ocorrências
    IServicoOrdensServico& ordens;      ///< serviço de ordens de serviço

    Usuario admin;    ///< administrador da carga inicial
    Usuario carlos;   ///< equipe de campo 2
    Usuario pedro;    ///< equipe de campo 3
    Usuario marina;   ///< gestora da equipe 2
    Usuario joao;     ///< cidadão

    Sessao sAdmin;    ///< sessão do administrador
    Sessao sCarlos;   ///< sessão de Carlos
    Sessao sPedro;    ///< sessão de Pedro
    Sessao sMarina;   ///< sessão de Marina
    Sessao sJoao;     ///< sessão de João

    int ocJoao;       ///< sessão de João no serviço de ocorrências
    int ocMarina;     ///< sessão de Marina no serviço de ocorrências
    int osCarlos;     ///< sessão de Carlos no serviço de OS
    int osPedro;      ///< sessão de Pedro no serviço de OS
    int osMarina;     ///< sessão de Marina no serviço de OS

private:
    Mundo(const Mundo&);
    Mundo& operator=(const Mundo&);
};

#endif
