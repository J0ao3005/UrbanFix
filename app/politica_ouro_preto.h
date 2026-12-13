#ifndef URBANFIX_POLITICA_OURO_PRETO_H
#define URBANFIX_POLITICA_OURO_PRETO_H

/**
 * \file politica_ouro_preto.h
 * \brief Política de regras escolhida por ESTA aplicação (customização em tempo de compilação).
 *
 * O framework (FrameworkUrbanFix) recebe esta classe como parâmetro de template e a valida
 * com static_assert. Para outro município, basta compilar com outra política: o núcleo de
 * negócio não muda. Uma política inválida (por exemplo PRAZO_SLA_HORAS = 0) não compila.
 */

/** \brief Regras da Prefeitura de Ouro Preto, conforme o DER. */
struct PoliticaOuroPreto {
    static const int MAX_ATIVAS_POR_EQUIPE = 5;  ///< ocorrências ativas por equipe
    static const int MAX_PESADOS_POR_DIA = 1;    ///< serviços pesados por equipe por dia
    static const int PRAZO_SLA_HORAS = 48;       ///< prazo do SLA de resolução
};

#endif // URBANFIX_POLITICA_OURO_PRETO_H
