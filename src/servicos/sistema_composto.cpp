#include "sistema_composto.h"

SistemaCompostoBody::~SistemaCompostoBody() {
    for (size_t i = 0; i < filhos_.size(); ++i) filhos_[i]->definirPai(0);
}

bool SistemaCompostoBody::add(const Sistema& dono, Sistema& filho) {
    if (filho.pai() != 0) return false;   // já pertence a alguém (evita contar duas vezes)
    if (filho.contem(dono)) return false; // ele mesmo ou um ancestral (evita ciclo)
    filhos_.push_back(&filho);
    filho.definirPai(this);
    return true;
}

bool SistemaCompostoBody::remove(Sistema& filho) {
    for (size_t i = 0; i < filhos_.size(); ++i) {
        if (filhos_[i] == &filho) {
            filhos_.erase(filhos_.begin() + i);
            filho.definirPai(0);
            return true;
        }
    }
    return false;
}

// Recursão do Composite: cada filho responde por si, seja folha ou outro composto.
int SistemaCompostoBody::getValue() const {
    int total = 0;
    for (size_t i = 0; i < filhos_.size(); ++i) total += filhos_[i]->getValue();
    return total;
}

bool SistemaCompostoBody::contem(const Sistema& outro) const {
    for (size_t i = 0; i < filhos_.size(); ++i)
        if (filhos_[i]->contem(outro)) return true;
    return false;
}

SistemaComposto::SistemaComposto(const std::string& nome) {
    trocarCorpo(pImpl_, new SistemaCompostoBody(nome));
}

SistemaComposto::~SistemaComposto() {
    if (pImpl_->pai_) pImpl_->pai_->remove(*this);
}

bool SistemaComposto::add(Sistema& filho) { return pImpl_->add(*this, filho); }
bool SistemaComposto::remove(Sistema& filho) { return pImpl_->remove(filho); }
int SistemaComposto::size() const { return static_cast<int>(pImpl_->filhos_.size()); }
std::string SistemaComposto::getName() const { return pImpl_->nome_; }
int SistemaComposto::getValue() const { return pImpl_->getValue(); }

bool SistemaComposto::contem(const Sistema& outro) const {
    return &outro == this || pImpl_->contem(outro);
}

SistemaCompostoBody* SistemaComposto::pai() const { return pImpl_->pai_; }

void SistemaComposto::definirPai(SistemaCompostoBody* pai) { pImpl_->pai_ = pai; }
