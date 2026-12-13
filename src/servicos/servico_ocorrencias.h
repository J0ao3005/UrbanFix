#ifndef URBANFIX_SERVICO_OCORRENCIAS_H
#define URBANFIX_SERVICO_OCORRENCIAS_H

#include <vector>

#include "dados_ocorrencia.h"
#include "filtro_ocorrencia.h"
#include "i_servico_ocorrencias.h"
#include "ocorrencia.h"
#include "regra.h"
#include "servico.h"

// CORPO (Body) de ServicoOcorrencias: implementa o cadastro e a consulta de ocorrências e
// guarda as regras plugadas. Herda de ServicoBody a guarda das sessões. Lado "implementação"
// do idioma Handle-Body; o ServicoOcorrencias (handle) delega a este corpo.
class ServicoOcorrenciasBody : public ServicoBody {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: corpo sem sessões e sem regras. */
    ServicoOcorrenciasBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói as regras). */
    virtual ~ServicoOcorrenciasBody();

    using ServicoBody::add;  // add(const Sessao&): int

    bool registrar(const DadosOcorrencia& dados, Ocorrencia& ocorrencia, int idSessao);
    Colecao<Ocorrencia> query(const FiltroOcorrencia& f, int idSessao);
    void add(const Regra<DadosOcorrencia>& r);

private:
    ServicoOcorrenciasBody(const ServicoOcorrenciasBody&);             // cópia proibida
    ServicoOcorrenciasBody& operator=(const ServicoOcorrenciasBody&);  // atribuição proibida

    std::vector<const Regra<DadosOcorrencia>*> regras_;
};

// CLASSE CONCRETA da interface IServicoOcorrencias: cadastro e consulta de
// ocorrências urbanas. Herda de Servico a guarda das sessões. É o HANDLE do idioma
// Handle-Body (template Handle<T>): no construtor troca o corpo de Servico por um
// ServicoOcorrenciasBody e delega a ele. Cópia proibida.
class ServicoOcorrencias : public IServicoOcorrencias, public Servico {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: serviço sem sessões e sem regras. */
    ServicoOcorrencias();

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói as regras; libera o corpo). */
    virtual ~ServicoOcorrencias();

    using Servico::add;  // add(const Sessao&): int

    /**
     * Registra uma ocorrência urbana.
     * Entradas:
     *   dados      - título, data, horário, endereço/GPS, foto, categoria, porte e equipe
     *   ocorrencia - (saída) recebe a ocorrência criada, com protocolo e situação "Confirmada"
     *   idSessao   - sessão de quem pede (deve ser de um Cidadão cadastrado)
     * Validações, nesta ordem (para no primeiro erro):
     *   1) sessão de Cidadão cadastrado
     *   2) título, endereço, foto e categoria preenchidos; data válida; horário HH:MM
     *   3) porte "Leve" ou "Pesado"; equipe existente
     *   4) exclusividade: não existe ocorrência ativa no mesmo endereço e categoria
     *   5) regras do cliente (ex.: RegraCapacidadeEquipe: 5 ativas e 1 Pesado/dia)
     * Saída: true se a ocorrência foi criada na fila exclusiva da equipe; false se alguma
     *        validação falhou (nada é gravado e 'ocorrencia' não muda).
     */
    virtual bool registrar(const DadosOcorrencia& dados, Ocorrencia& ocorrencia, int idSessao);

    /**
     * Consulta ocorrências.
     * Entradas:
     *   f        - período (data da ocorrência), situação e equipe
     *   idSessao - sessão de quem pede
     * Escopo: Cidadão vê as próprias; Equipe de Campo, só as da própria equipe;
     *         Gestor Público e Administrador, todas.
     * Saída: Colecao<Ocorrencia> com as ocorrências encontradas (vazia se não houver
     *        ou se o pedido estiver fora do escopo).
     */
    virtual Colecao<Ocorrencia> query(const FiltroOcorrencia& f, int idSessao);

    /**
     * Pluga uma regra da prefeitura cliente.
     * Entrada: regra (só a referência é guardada; ela deve existir enquanto o serviço for usado).
     * Saída: nenhuma.
     */
    virtual void add(const Regra<DadosOcorrencia>& r);

private:
    ServicoOcorrencias(const ServicoOcorrencias&);             // cópia proibida
    ServicoOcorrencias& operator=(const ServicoOcorrencias&);  // atribuição proibida

    /** Entradas: nenhuma. Saída: o corpo, visto como ServicoOcorrenciasBody. */
    ServicoOcorrenciasBody* corpo() const;
};

#endif
