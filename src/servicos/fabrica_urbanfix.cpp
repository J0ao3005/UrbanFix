#include "fabrica_urbanfix.h"

#include "fabrica.h"

// Construtor: nenhum objeto ainda.
FabricaUrbanFix::FabricaUrbanFix() : IFabricaUrbanFix(), objetos_() {}

// Destrói tudo, do último criado para o primeiro (os serviços que guardam
// referências a regras criadas antes deles somem antes delas).
FabricaUrbanFix::~FabricaUrbanFix() {
    for (size_t i = objetos_.size(); i > 0; --i) {
        delete objetos_[i - 1].servico;
        delete objetos_[i - 1].regra;
    }
}

IServicoUsuarios& FabricaUrbanFix::criarServicoUsuarios() {
    IServicoUsuarios* s = ::criarServicoUsuarios();
    Objeto o = {s, 0};
    objetos_.push_back(o);
    return *s;
}

IServicoOcorrencias& FabricaUrbanFix::criarServicoOcorrencias() {
    IServicoOcorrencias* s = ::criarServicoOcorrencias();
    Objeto o = {s, 0};
    objetos_.push_back(o);
    return *s;
}

IServicoOrdensServico& FabricaUrbanFix::criarServicoOrdensServico() {
    IServicoOrdensServico* s = ::criarServicoOrdensServico();
    Objeto o = {s, 0};
    objetos_.push_back(o);
    return *s;
}

Regra<DadosOcorrencia>& FabricaUrbanFix::criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia) {
    Regra<DadosOcorrencia>* r = ::criarRegraCapacidadeEquipe(maxAtivas, maxPesadosDia);
    Objeto o = {0, r};
    objetos_.push_back(o);
    return *r;
}

int FabricaUrbanFix::quantidadeObjetos() const { return static_cast<int>(objetos_.size()); }

// Ponto de entrada do componente.
IFabricaUrbanFix* criarFabricaUrbanFix() { return new FabricaUrbanFix(); }
