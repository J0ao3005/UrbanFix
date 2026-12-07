#ifndef URBANFIX_DADOS_USUARIO_H
#define URBANFIX_DADOS_USUARIO_H

#include <string>

#include "data.h"

// Dados de entrada para cadastrar um usuário (ValueObject, cópia profunda).
class DadosUsuario {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: dados vazios (equipe 0). */
    DadosUsuario();

    /**
     * Construtor com valores.
     * Entradas:
     *   nome           - nome completo
     *   dataNascimento - data de nascimento
     *   vinculo        - vínculo com a prefeitura ou comunidade (ex.: "Prefeitura")
     *   papel          - "Cidadao", "Equipe de Campo" ou "Gestor Publico"
     *   idEquipe       - equipe (obrigatória para Equipe de Campo e Gestor; 0 para Cidadão)
     * Saída: objeto com os dados informados (a validação é feita no ServicoUsuarios).
     */
    DadosUsuario(const std::string& nome, const Data& dataNascimento,
                 const std::string& vinculo, const std::string& papel,
                 int idEquipe = 0);

    /** Construtor de cópia. Entrada: outros dados. Saída: cópia independente. */
    DadosUsuario(const DadosUsuario& outro);

    /** Atribuição. Entrada: outros dados. Saída: referência a este objeto, igual ao outro. */
    DadosUsuario& operator=(const DadosUsuario& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~DadosUsuario();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: nome. */
    std::string name() const;
    /** Entradas: nenhuma. Saída: data de nascimento. */
    Data birth() const;
    /** Entradas: nenhuma. Saída: vínculo. */
    std::string bond() const;
    /** Entradas: nenhuma. Saída: papel. */
    std::string role() const;
    /** Entradas: nenhuma. Saída: id da equipe (0 se não tiver). */
    int teamId() const;

private:
    std::string nome_;
    std::string vinculo_;
    std::string papel_;
    Data nascimento_;
    int idEquipe_;
};

#endif
