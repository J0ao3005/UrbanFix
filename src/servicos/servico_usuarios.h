#ifndef URBANFIX_SERVICO_USUARIOS_H
#define URBANFIX_SERVICO_USUARIOS_H

#include <vector>

#include "dados_usuario.h"
#include "i_servico_usuarios.h"
#include "regra.h"
#include "servico.h"
#include "usuario.h"

// CORPO (Body) de ServicoUsuarios: implementa o cadastro de usuários e guarda as regras
// plugadas. Herda de ServicoBody a guarda das sessões. Lado "implementação" do idioma
// Handle-Body; o ServicoUsuarios (handle) delega a este corpo.
class ServicoUsuariosBody : public ServicoBody {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: corpo sem sessões e sem regras. */
    ServicoUsuariosBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói as regras). */
    virtual ~ServicoUsuariosBody();

    using ServicoBody::add;  // add(const Sessao&): int

    bool registrar(const DadosUsuario& dados, Usuario& usuario, int idSessao);
    void add(const Regra<DadosUsuario>& regra);

private:
    ServicoUsuariosBody(const ServicoUsuariosBody&);             // cópia proibida
    ServicoUsuariosBody& operator=(const ServicoUsuariosBody&);  // atribuição proibida

    std::vector<const Regra<DadosUsuario>*> regras_;
};

// CLASSE CONCRETA da interface IServicoUsuarios: cadastro de usuários (somente
// Administrador). Herda de Servico a guarda das sessões. É o HANDLE do idioma Handle-Body
// (template Handle<T>): no construtor troca o corpo de Servico por um ServicoUsuariosBody
// e delega a ele. Cópia proibida.
class ServicoUsuarios : public IServicoUsuarios, public Servico {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: serviço sem sessões e sem regras. */
    ServicoUsuarios();

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói as regras; libera o corpo). */
    virtual ~ServicoUsuarios();

    using Servico::add;  // add(const Sessao&): int

    /**
     * Cadastra um usuário.
     * Entradas:
     *   dados    - nome, nascimento, vínculo, papel e equipe do novo usuário
     *   usuario  - (saída) recebe o usuário criado, com id novo
     *   idSessao - sessão de quem pede (deve ser de um Administrador)
     * Validações, nesta ordem (para no primeiro erro):
     *   1) sessão de Administrador
     *   2) nome e vínculo preenchidos; nascimento válido e não futuro
     *   3) papel permitido: Cidadao, Equipe de Campo ou Gestor Publico
     *   4) equipe > 0 para Equipe de Campo e Gestor Publico; equipe 0 para Cidadao
     *   5) não existe cadastro com o mesmo nome e a mesma data de nascimento
     *   6) regras do cliente
     * Saída: true se o usuário foi criado; false se alguma validação falhou
     *        (nada é gravado e 'usuario' não muda).
     */
    virtual bool registrar(const DadosUsuario& dados, Usuario& usuario, int idSessao);

    /**
     * Pluga uma regra da prefeitura cliente.
     * Entrada: regra (só a referência é guardada; ela deve existir enquanto o serviço for usado).
     * Saída: nenhuma.
     */
    virtual void add(const Regra<DadosUsuario>& regra);

private:
    ServicoUsuarios(const ServicoUsuarios&);             // cópia proibida
    ServicoUsuarios& operator=(const ServicoUsuarios&);  // atribuição proibida

    /** Entradas: nenhuma. Saída: o corpo, visto como ServicoUsuariosBody. */
    ServicoUsuariosBody* corpo() const;
};

#endif
