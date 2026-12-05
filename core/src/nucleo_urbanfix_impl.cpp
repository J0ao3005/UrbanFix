#include "../include/i_nucleo_urbanfix.h"
#include "repositorio.h"
#include "servico.h"
#include "servico_usuarios.h"
#include "servico_ocorrencias.h"
#include "servico_ordens_servico.h"

namespace {
class NucleoUrbanFixImpl final : public INucleoUrbanFix {
public:
    std::string versaoNucleo() const override {
        const auto& repo = Repositorio::instance();
        const int total = static_cast<int>(repo.ocorrencias.size());
        return "UrbanFixCore DLL v1.0 | Ocorrencias ativas/registradas: " + std::to_string(total);
    }

    int totalOcorrencias() const override {
        const auto& repo = Repositorio::instance();
        return static_cast<int>(repo.ocorrencias.size());
    }
};
} // namespace

extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFix() {
    return new NucleoUrbanFixImpl();
}

extern "C" URBANFIX_EXPORT void destruirNucleoUrbanFix(INucleoUrbanFix* instancia) {
    delete instancia;
}