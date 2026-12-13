#include "fabrica_urbanfix.h"

#include "fabrica.h"

// ------------------------------------------------------------------ corpo (FabricaUrbanFixBody)

// Construtor: nenhum objeto ainda.
FabricaUrbanFixBody::FabricaUrbanFixBody() : objetos_() {}

// Destrói tudo, do último criado para o primeiro (os serviços que guardam
// referências a regras criadas antes deles somem antes delas).
FabricaUrbanFixBody::~FabricaUrbanFixBody() {
    for (size_t i = objetos_.size(); i > 0; --i) {
        delete objetos_[i - 1].servico;
        delete objetos_[i - 1].regra;
        delete objetos_[i - 1].sistema;
    }
}

IServicoUsuarios& FabricaUrbanFixBody::criarServicoUsuarios() {
    IServicoUsuarios* s = ::criarServicoUsuarios();
    Objeto o = {s, 0, 0};
    objetos_.push_back(o);
    return *s;
}

IServicoOcorrencias& FabricaUrbanFixBody::criarServicoOcorrencias() {
    IServicoOcorrencias* s = ::criarServicoOcorrencias();
    Objeto o = {s, 0, 0};
    objetos_.push_back(o);
    return *s;
}

IServicoOrdensServico& FabricaUrbanFixBody::criarServicoOrdensServico() {
    IServicoOrdensServico* s = ::criarServicoOrdensServico();
    Objeto o = {s, 0, 0};
    objetos_.push_back(o);
    return *s;
}

Regra<DadosOcorrencia>& FabricaUrbanFixBody::criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia) {
    Regra<DadosOcorrencia>* r = ::criarRegraCapacidadeEquipe(maxAtivas, maxPesadosDia);
    Objeto o = {0, r, 0};
    objetos_.push_back(o);
    return *r;
}

Sistema& FabricaUrbanFixBody::criarSistemaEquipe(const std::string& nome, int idEquipe) {
    Sistema* s = new SistemaEquipe(nome, idEquipe);
    Objeto o = {0, 0, s};
    objetos_.push_back(o);
    return *s;
}

ISistemaComposto& FabricaUrbanFixBody::criarSistemaComposto(const std::string& nome) {
    SistemaComposto* s = new SistemaComposto(nome);
    Objeto o = {0, 0, s};
    objetos_.push_back(o);
    return *s;
}

int FabricaUrbanFixBody::quantidadeObjetos() const { return static_cast<int>(objetos_.size()); }

// ------------------------------------------------------------------ handle (FabricaUrbanFix)

// Construtor: o Handle<FabricaUrbanFixBody> cria o corpo, ainda sem objetos.
FabricaUrbanFix::FabricaUrbanFix() : IFabricaUrbanFix(), Handle<FabricaUrbanFixBody>() {}

// Destrutor: o Handle<FabricaUrbanFixBody> solta a referência; o corpo destrói os objetos criados.
FabricaUrbanFix::~FabricaUrbanFix() {}

IServicoUsuarios& FabricaUrbanFix::criarServicoUsuarios() { return pImpl_->criarServicoUsuarios(); }

IServicoOcorrencias& FabricaUrbanFix::criarServicoOcorrencias() {
    return pImpl_->criarServicoOcorrencias();
}

IServicoOrdensServico& FabricaUrbanFix::criarServicoOrdensServico() {
    return pImpl_->criarServicoOrdensServico();
}

Regra<DadosOcorrencia>& FabricaUrbanFix::criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia) {
    return pImpl_->criarRegraCapacidadeEquipe(maxAtivas, maxPesadosDia);
}

Sistema& FabricaUrbanFix::criarSistemaEquipe(const std::string& nome, int idEquipe) {
    return pImpl_->criarSistemaEquipe(nome, idEquipe);
}

ISistemaComposto& FabricaUrbanFix::criarSistemaComposto(const std::string& nome) {
    return pImpl_->criarSistemaComposto(nome);
}

int FabricaUrbanFix::quantidadeObjetos() const { return pImpl_->quantidadeObjetos(); }

// Ponto de entrada do componente.
IFabricaUrbanFix* criarFabricaUrbanFix() { return new FabricaUrbanFix(); }
