#undef NDEBUG
#include <cassert>
#include <string>
#include <typeinfo>
#include <vector>

#include "unit_HandleBody.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "fabrica_urbanfix.h"
#include "handle_body.h"
#include "handle_body_apoio.h"
#include "regra_capacidade_equipe.h"
#include "repositorio.h"
#include "servico_ocorrencias.h"
#include "servico_ordens_servico.h"
#include "servico_usuarios.h"
#include "alerta.h"
#include "colecao.h"
#include "dados_ocorrencia.h"
#include "dados_usuario.h"
#include "data.h"
#include "execucao_os.h"
#include "filtro_alerta.h"
#include "filtro_historico.h"
#include "filtro_ocorrencia.h"
#include "ocorrencia.h"
#include "pendencia_sla.h"
#include "sessao.h"
#include "usuario.h"

namespace {

// ------------------------------------------------------------------ apoio ao template

// Contadores como os do main.cpp do professor (numBodyCreated / numBodyDeleted).
int corposCriados = 0;
int corposApagados = 0;

/** Corpo de teste: conta quantos corpos nasceram e quantos foram destruídos. */
class CorpoContado : public Body {
public:
    CorpoContado() { ++corposCriados; }
    CorpoContado(const CorpoContado&) : Body() { ++corposCriados; }  // usado pelo separarCorpo
    virtual ~CorpoContado() { ++corposApagados; }
};

/** Handle de teste sobre o corpo contado; também expõe o corpo e as funções de apoio. */
class AlcaContada : public Handle<CorpoContado> {
public:
    int refs() const { return pImpl_->refCount(); }
    const void* corpo() const { return pImpl_; }
    void trocar() { trocarCorpo(pImpl_, new CorpoContado()); }
    void separar() { separarCorpo(pImpl_); }
};

/** Zera os contadores antes de cada teste. */
void zerar() {
    corposCriados = 0;
    corposApagados = 0;
}

// ------------------------------------------------------------------ apoio às classes do UrbanFix

/**
 * Sonda: subclasse de qualquer handle (H derivado de Handle<T>) que expõe o corpo e a contagem
 * de referências, sem alterar as classes do produto.
 */
template <class H>
class Sonda : public H {
public:
    Sonda() : H() {}
    Sonda(const H& h) : H(h) {}
    int refs() const { return this->pImpl_->refCount(); }
    const void* corpo() const { return this->pImpl_; }
};

/** Sonda para os serviços (que não podem ser copiados): expõe a contagem e o tipo do corpo. */
template <class S>
class SondaServico : public S {
public:
    int refs() const { return this->pImpl_->refCount(); }
    const std::type_info& tipoDoCorpo() const { return typeid(*this->pImpl_); }
};

/**
 * Item que conta quantas instâncias existem (para ver os itens da Colecao serem copiados
 * ou compartilhados).
 */
struct Contado {
    static int vivos;
    Contado() { ++vivos; }
    Contado(const Contado&) { ++vivos; }
    Contado& operator=(const Contado&) { return *this; }
    ~Contado() { --vivos; }
};
int Contado::vivos = 0;

// ------------------------------------------------------------------ exemplo do professor (System)

// Contadores com os mesmos nomes do main.cpp do professor.
int numHandleCreated = 0;
int numHandleDeleted = 0;
int numBodyCreated = 0;
int numBodyDeleted = 0;

void zerarContadoresSystem() { numHandleCreated = numHandleDeleted = numBodyCreated = numBodyDeleted = 0; }

/** Interface do exemplo do professor (Sistema.h): só o contrato, sem dados. */
class System {
public:
    virtual ~System() {}
    virtual double getValue(void) = 0;
    virtual std::string getName(void) = 0;
};

/** Body do System: só guarda os dados (a contagem de referências vem de Body). */
class SystemBody : public Body {
public:
    SystemBody() : id_(), value_(0) { numBodyCreated++; }
    virtual ~SystemBody() { numBodyDeleted++; }
    double getValue() const { return value_; }
    std::string getName() const { return id_; }
    void setValue(double v) { value_ = v; }
    void setName(const std::string& n) { id_ = n; }

private:
    std::string id_;
    double value_;
};

/**
 * Handle do System, a resposta à pergunta do professor: implementa a interface System e
 * herda do template Handle<SystemBody>, que cria, compartilha e libera o body.
 */
class SystemHandle : public System, public Handle<SystemBody> {
public:
    SystemHandle() : Handle<SystemBody>() { numHandleCreated++; }
    SystemHandle(const std::string& id, double val) : Handle<SystemBody>() {
        pImpl_->setName(id);   // o template cria o body padrão; os valores entram pelos setters
        pImpl_->setValue(val);
        numHandleCreated++;
    }
    SystemHandle(const SystemHandle& hd) : System(), Handle<SystemBody>(hd) { numHandleCreated++; }
    virtual ~SystemHandle() { numHandleDeleted++; }

    SystemHandle& operator=(const SystemHandle& hd) {
        Handle<SystemBody>::operator=(hd);
        return *this;
    }

    virtual double getValue(void) { return pImpl_->getValue(); }
    virtual std::string getName(void) { return pImpl_->getName(); }

    int refs() const { return pImpl_->refCount(); }
    const void* body() const { return pImpl_; }
};

/**
 * Verifica o comportamento de handle de uma classe de valor.
 * Entrada: objeto recém-criado (com uma só referência). Saída: nenhuma.
 * Confere: cópia e atribuição dividem o corpo; destruir uma cópia solta uma referência.
 */
template <class H>
void confereCompartilhamento(const H& original) {
    Sonda<H> a(original);
    assert(a.refs() == 2);                    // o original e a
    {
        Sonda<H> b(a);                        // construtor de cópia
        assert(b.corpo() == a.corpo() && a.refs() == 3);
        Sonda<H> c;                           // corpo padrão, só dele
        assert(c.refs() == 1 && c.corpo() != a.corpo());
        c = b;                                // atribuição: larga o corpo padrão e divide o de a
        assert(c.corpo() == a.corpo() && a.refs() == 4);
        Sonda<H>& mesmoC = c;                 // alias: auto-atribuição explícita sem aviso do clang
        c = mesmoC;                           // auto-atribuição não muda nada
        assert(c.corpo() == a.corpo() && a.refs() == 4);
    }                                         // b e c saem de cena
    assert(a.refs() == 2);
    H outro;                                  // objeto novo: corpo próprio
    assert(Sonda<H>(outro).corpo() != a.corpo());
}

}  // namespace

// ====================================================================== o template

// Um Handle cria o próprio corpo (new T) e conta uma referência.
void unit_HandleBody_constructor(void) {
    zerar();
    {
        AlcaContada a;
        assert(corposCriados == 1 && corposApagados == 0);
        assert(a.refs() == 1);
    }
    assert(corposCriados == 1 && corposApagados == 1);
}

// A cópia não cria corpo novo: divide o existente e soma uma referência.
void unit_HandleBody_copyConstructor(void) {
    zerar();
    {
        AlcaContada a;
        AlcaContada b(a);
        assert(corposCriados == 1);           // um só corpo para dois handles
        assert(a.corpo() == b.corpo() && a.refs() == 2);
        AlcaContada c = b;
        assert(corposCriados == 1 && a.refs() == 3);
    }
    assert(corposApagados == 1);              // destruído uma única vez, na última referência
}

// Mesmo roteiro do main.cpp do professor: s3 = s4, e s3 = s3.
void unit_HandleBody_operatorAssign(void) {
    zerar();
    {
        AlcaContada s3, s4;
        assert(corposCriados == 2 && corposApagados == 0);
        s3 = s4;                              // o corpo antigo de s3 perde a última referência
        assert(corposApagados == 1);
        assert(s3.corpo() == s4.corpo() && s3.refs() == 2);
        AlcaContada& mesmoS3 = s3;            // alias: auto-atribuição explícita sem aviso do clang
        s3 = mesmoS3;                         // auto-atribuição: nada muda
        assert(corposApagados == 1 && s3.refs() == 2);
        AlcaContada s5(s4);
        s5 = s3;                              // mesmo corpo dos dois lados: nada é destruído
        assert(corposApagados == 1 && s3.refs() == 3);
    }
    assert(corposCriados == 2 && corposApagados == 2);
}

// O bloco {} força os destrutores: o corpo só some com o último handle.
void unit_HandleBody_destructor(void) {
    zerar();
    AlcaContada* a = new AlcaContada();
    AlcaContada* b = new AlcaContada(*a);
    assert(a->refs() == 2);
    delete a;
    assert(corposApagados == 0 && b->refs() == 1);   // ainda há um handle
    delete b;
    assert(corposApagados == 1);
    {
        AlcaContada interno;
        (void)interno;
        assert(corposApagados == 1);          // ainda dentro do bloco
    }
    assert(corposCriados == 2 && corposApagados == 2);
}

// trocarCorpo descarta o corpo padrão do Handle e fica com o corpo do cliente.
void unit_HandleBody_trocarCorpo(void) {
    zerar();
    {
        AlcaContada a;
        const void* padrao = a.corpo();
        a.trocar();
        assert(corposCriados == 2 && corposApagados == 1);  // o padrão foi liberado
        assert(a.corpo() != padrao && a.refs() == 1);
        AlcaContada b(a);
        b.trocar();                           // só b troca; a mantém o seu
        assert(a.refs() == 1 && b.refs() == 1 && a.corpo() != b.corpo());
    }
    assert(corposCriados == corposApagados);
}

// separarCorpo (copy-on-write) só copia quando o corpo é dividido.
void unit_HandleBody_separarCorpo(void) {
    zerar();
    {
        AlcaContada a;
        const void* corpo = a.corpo();
        a.separar();                          // dono único: não copia
        assert(a.corpo() == corpo && corposCriados == 1);
        AlcaContada b(a);
        b.separar();                          // dividido: b ganha uma cópia própria
        assert(corposCriados == 2);
        assert(b.corpo() != a.corpo() && a.refs() == 1 && b.refs() == 1);
        b.separar();                          // agora é dono único: não copia de novo
        assert(corposCriados == 2);
    }
    assert(corposCriados == 2 && corposApagados == 2);
}

// ====================================================================== as classes do UrbanFix

// Classes de valor sem alteração: copiar e atribuir só divide o corpo.
void unit_HandleBody_valoresImutaveis(void) {
    confereCompartilhamento(Data(2026, 10, 13));
    confereCompartilhamento(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura",
                                         Papel::EQUIPE_CAMPO, 2));
    confereCompartilhamento(Usuario(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade",
                                                    Papel::CIDADAO)));
    DadosOcorrencia buraco("Buraco na via", Data(2026, 10, 13), "10:15", "Rua A, 10 (-19.6, -43.2)",
                           "buraco.jpg", "Pavimentacao", Porte::LEVE, 2);
    confereCompartilhamento(buraco);
    confereCompartilhamento(Ocorrencia(100, 7, buraco, SituacaoOcorrencia::CONFIRMADA));
    confereCompartilhamento(Alerta(5, 201));
    confereCompartilhamento(FiltroOcorrencia(Data(2026, 10, 1), Data(2026, 10, 31),
                                             SituacaoOcorrencia::CONFIRMADA, 2));
    confereCompartilhamento(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 7, 2));
    confereCompartilhamento(FiltroAlerta());

    // os valores continuam iguais nas cópias que dividem o corpo
    Data d(2026, 10, 13);
    Data copia(d);
    assert(copia == d && copia.toString() == "13/10/2026");
}

// A Sessao copiada divide o corpo, que aponta para o mesmo Usuario (cópia rasa).
void unit_HandleBody_sessao(void) {
    Usuario joao(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
    Sonda<Sessao> s((Sessao(joao)));
    assert(s.refs() == 1 && s.valid());
    Sonda<Sessao> t(s);
    assert(t.corpo() == s.corpo() && s.refs() == 2);
    assert(&t.user() == &joao && &s.user() == &joao);
    t = Sessao();                             // t passa a ter outro corpo, sem usuário
    assert(!t.valid() && s.valid() && s.refs() == 1);
}

// ExecucaoOS::attach altera a execução: quem divide o corpo ganha uma cópia própria antes.
void unit_HandleBody_copyOnWriteExecucaoOS(void) {
    Sonda<ExecucaoOS> original((ExecucaoOS(12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg",
                                           Data(2026, 10, 13), "14:15")));
    assert(original.refs() == 1);
    const void* corpoInicial = original.corpo();
    original.attach(2, 5000);
    assert(original.corpo() == corpoInicial);             // dono único: altera no lugar

    Sonda<ExecucaoOS> copia(original);
    assert(copia.corpo() == original.corpo() && original.refs() == 2);
    copia.attach(3, 1);                                   // copy-on-write
    assert(copia.corpo() != original.corpo());
    assert(original.refs() == 1 && copia.refs() == 1);
    assert(original.teamId() == 2 && original.recordedAt() == 5000);
    assert(copia.teamId() == 3 && copia.recordedAt() == 1 && copia.occurrenceId() == 12);
}

// PendenciaSLA::setStatus altera a pendência: mesmo copy-on-write.
void unit_HandleBody_copyOnWritePendenciaSLA(void) {
    Sonda<PendenciaSLA> original((PendenciaSLA(201, 12, 2)));
    const void* corpoInicial = original.corpo();
    original.setStatus(SituacaoPendencia::ABERTA);
    assert(original.corpo() == corpoInicial);             // dono único: altera no lugar

    Sonda<PendenciaSLA> copia(original);
    assert(copia.corpo() == original.corpo());
    copia.setStatus(SituacaoPendencia::TRATADA);
    assert(copia.corpo() != original.corpo());
    assert(original.status() == SituacaoPendencia::ABERTA);
    assert(copia.status() == SituacaoPendencia::TRATADA && copia.id() == 201);
}

// Colecao::add e Colecao::set: o resultado de uma consulta nunca altera o cadastro.
void unit_HandleBody_copyOnWriteColecao(void) {
    Sonda<Colecao<int> > a;
    a.add(10);
    a.add(20);
    assert(a.refs() == 1);

    Sonda<Colecao<int> > b(a);
    assert(b.corpo() == a.corpo() && a.refs() == 2);
    b.set(0, 99);                                         // separa
    assert(b.corpo() != a.corpo() && a.refs() == 1);
    assert(a.at(0) == 10 && b.at(0) == 99 && b.at(1) == 20);

    Sonda<Colecao<int> > c(a);
    c.add(30);                                            // add também separa
    assert(c.corpo() != a.corpo());
    assert(a.size() == 2 && c.size() == 3);

    Sonda<Colecao<int> > d;
    d = a;                                                // atribuição divide o corpo
    assert(d.corpo() == a.corpo() && a.refs() == 2);
}

// Iterador::next anda a posição: cada cópia do iterador anda por conta própria.
void unit_HandleBody_copyOnWriteIterador(void) {
    Colecao<int> c;
    c.add(1);
    c.add(2);
    Sonda<Iterador<int> > a((c.iterator()));
    Sonda<Iterador<int> > b(a);
    assert(b.corpo() == a.corpo() && a.refs() == 2);
    assert(a.next() == 1);                                // a separa e avança
    assert(a.corpo() != b.corpo() && b.refs() == 1);
    assert(a.hasNext() && b.hasNext());
    assert(b.next() == 1 && b.next() == 2 && !b.hasNext());
    assert(a.next() == 2 && !a.hasNext());
}

// Os itens da Colecao são do corpo: divididos na cópia, copiados na alteração e destruídos
// uma única vez.
void unit_HandleBody_colecaoItens(void) {
    assert(Contado::vivos == 0);
    {
        Colecao<Contado> a;
        a.add(Contado());
        assert(Contado::vivos == 1);
        {
            Colecao<Contado> b(a);
            assert(Contado::vivos == 1);                  // corpo dividido: nada foi copiado
            b.add(Contado());                             // b separa: copia o item de a e acrescenta outro
            assert(Contado::vivos == 3 && a.size() == 1 && b.size() == 2);
        }
        assert(Contado::vivos == 1);                      // o corpo de b foi destruído
        Colecao<Contado> c;
        c = a;
        assert(Contado::vivos == 1 && c.size() == 1);
    }
    assert(Contado::vivos == 0);
}

// Os vetores do Repositorio guardam handles: gravar divide o corpo e clear() solta as referências.
void unit_HandleBody_repositorio(void) {
    IRepositorio& repo = repositorio();
    repo.clear();

    Usuario base(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
    Sonda<Usuario> u(base);
    assert(u.refs() == 2);                                // base e u
    repo.addUser(u);
    assert(u.refs() == 3 && repo.findUser(7) != 0);       // a cópia guardada divide o corpo
    repo.clear();
    assert(u.refs() == 2 && repo.findUser(7) == 0);       // clear() soltou a referência do vetor

    // a situação da ocorrência guardada muda sem alterar a cópia de fora
    DadosOcorrencia dados("Buraco na via", Data(2026, 10, 13), "10:15", "Rua A, 10 (-19.6, -43.2)",
                          "buraco.jpg", "Pavimentacao", Porte::LEVE, 2);
    Ocorrencia oc(100, 7, dados, SituacaoOcorrencia::CONFIRMADA);
    repo.addOccurrence(oc);
    assert(repo.updateOccurrenceStatus(100, SituacaoOcorrencia::REALIZADA));
    assert(oc.status() == SituacaoOcorrencia::CONFIRMADA);
    assert(repo.findOccurrence(100)->status() == SituacaoOcorrencia::REALIZADA);

    // o mesmo vale para a pendência (copy-on-write em setStatus)
    PendenciaSLA p(201, 100, 2);
    repo.addPendingSla(p);
    assert(repo.updatePendingSlaStatus(201, SituacaoPendencia::TRATADA));
    assert(p.status() == SituacaoPendencia::ABERTA);
    assert(repo.findPendingSla(201)->status() == SituacaoPendencia::TRATADA);

    // o singleton é um Handle do RepositorioBody
    assert(dynamic_cast<Handle<RepositorioBody>*>(&repo) != 0);
    repo.clear();
}

// Serviços, regra e fábrica são handles: a interface é só o contrato, o corpo faz o trabalho.
void unit_HandleBody_servicos(void) {
    CenarioTeste c;

    SondaServico<ServicoUsuarios> usuarios;
    SondaServico<ServicoOcorrencias> ocorrencias;
    SondaServico<ServicoOrdensServico> ordens;
    assert(usuarios.refs() == 1 && ocorrencias.refs() == 1 && ordens.refs() == 1);

    // o corpo padrão de Servico foi trocado pelo corpo da classe derivada
    assert(usuarios.tipoDoCorpo() == typeid(ServicoUsuariosBody));
    assert(ocorrencias.tipoDoCorpo() == typeid(ServicoOcorrenciasBody));
    assert(ordens.tipoDoCorpo() == typeid(ServicoOrdensServicoBody));

    // e continuam funcionando pela interface
    IServicoUsuarios& pelaInterface = usuarios;
    int id = pelaInterface.add(c.sAdmin);
    assert(id > 0 && pelaInterface.remove(id));

    // a regra de capacidade é um Handle do seu corpo
    RegraCapacidadeEquipe regra(5, 1);
    assert(dynamic_cast<Handle<RegraCapacidadeEquipeBody>*>(&regra) != 0);
    assert(regra.maxActive() == 5 && regra.maxHeavyPerDay() == 1);

    // a fábrica é um Handle do corpo que é dono dos objetos criados
    IFabricaUrbanFix* fabrica = criarFabricaUrbanFix();
    assert(dynamic_cast<Handle<FabricaUrbanFixBody>*>(fabrica) != 0);
    IServicoUsuarios& criado = fabrica->criarServicoUsuarios();
    assert(dynamic_cast<Handle<ServicoBody>*>(&criado) != 0);
    assert(fabrica->quantidadeObjetos() == 1);
    delete fabrica;                                       // destrói o serviço junto
}

// Roteiro do main.cpp do professor aplicado ao System/SystemHandle: ponteiros para a
// interface, "*s1 = *s2" e o bloco {} com s3 = s4 e s3 = s3, conferindo os contadores.
void unit_HandleBody_system(void) {
    zerarContadoresSystem();
    {
        System* s1 = new SystemHandle("populacao", 10.0);
        System* s2 = new SystemHandle("Teste", 7.90);
        assert(s1->getName() == "populacao" && s2->getName() == "Teste");
        *s1 = *s2;   // pela interface só se atribui a parte System (sem dados): cada handle fica com o seu body
        assert(s1->getName() == "populacao" && s1->getValue() == 10.0);
        {
            SystemHandle s3("tiago", 7), s4("antonio", 8);
            assert(numBodyCreated == 4 && numBodyDeleted == 0);
            s3 = s4;                              // o body de "tiago" perde a última referência
            assert(s3.getName() == "antonio" && s4.getName() == "antonio");
            assert(s3.body() == s4.body() && s4.refs() == 2 && numBodyDeleted == 1);
            SystemHandle& mesmoS3 = s3;           // alias (no main.cpp do professor: s3 = s3)
            s3 = mesmoS3;                         // auto-atribuição não destrói o body
            assert(s3.getName() == "antonio" && s4.refs() == 2 && numBodyDeleted == 1);
        }
        assert(numBodyDeleted == 2);              // os handles s3 e s4 saíram: o body compartilhado sumiu
        delete s1;                                // destrutor virtual da interface apaga o handle e o body
        delete s2;
    }
    assert(numHandleCreated == 4 && numHandleDeleted == 4);
    assert(numBodyCreated == 4 && numBodyDeleted == 4);   // nenhum body vazou
}

void run_unit_tests_HandleBody(void) {
    unit_HandleBody_constructor();
    unit_HandleBody_copyConstructor();
    unit_HandleBody_operatorAssign();
    unit_HandleBody_destructor();
    unit_HandleBody_trocarCorpo();
    unit_HandleBody_separarCorpo();
    unit_HandleBody_valoresImutaveis();
    unit_HandleBody_sessao();
    unit_HandleBody_copyOnWriteExecucaoOS();
    unit_HandleBody_copyOnWritePendenciaSLA();
    unit_HandleBody_copyOnWriteColecao();
    unit_HandleBody_copyOnWriteIterador();
    unit_HandleBody_colecaoItens();
    unit_HandleBody_repositorio();
    unit_HandleBody_servicos();
    unit_HandleBody_system();
    aprovado("HandleBody", 16);
}
