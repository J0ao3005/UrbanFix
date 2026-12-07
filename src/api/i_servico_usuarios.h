#ifndef URBANFIX_I_SERVICO_USUARIOS_H
#define URBANFIX_I_SERVICO_USUARIOS_H

#include "dados_usuario.h"
#include "i_servico.h"
#include "regra.h"
#include "usuario.h"

// INTERFACE da API: cadastro de usuários (funcionalidade "Cadastrar usuário").
// Classe concreta: ServicoUsuarios (servico_usuarios.h). Instância:
// IFabricaUrbanFix::criarServicoUsuarios(). Classe abstrata; cópia proibida (herdada de IServico).
class IServicoUsuarios : public virtual IServico {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~IServicoUsuarios() {}

    using IServico::add;  // add(const Sessao&): int continua visível ao lado de add(Regra)

    /**
     * Cadastra um usuário (somente Administrador).
     * Entradas:
     *   dados    - nome, nascimento, vínculo, papel e equipe do novo usuário
     *   usuario  - (saída) recebe o usuário criado, com id novo
     *   idSessao - sessão de quem pede (deve ser de um Administrador)
     * Saída: true se o usuário foi criado; false se alguma validação falhou
     *        (nada é gravado e 'usuario' não muda).
     */
    virtual bool registrar(const DadosUsuario& dados, Usuario& usuario, int idSessao) = 0;

    /**
     * Pluga uma regra da prefeitura cliente.
     * Entrada: regra (só a referência é guardada; ela deve existir enquanto o serviço for usado).
     * Saída: nenhuma.
     */
    virtual void add(const Regra<DadosUsuario>& regra) = 0;

protected:
    /** Construtor protegido. Entradas: nenhuma. */
    IServicoUsuarios() {}
};

#endif
