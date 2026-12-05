#ifndef I_NUCLEO_URBANFIX_H
#define I_NUCLEO_URBANFIX_H

#include "urbanfix_global.h"
#include <string>

class INucleoUrbanFix {
public:
    virtual ~INucleoUrbanFix() = default;
    virtual std::string versaoNucleo() const = 0;
    virtual int totalOcorrencias() const = 0;
};

extern "C" URBANFIX_EXPORT INucleoUrbanFix* criarNucleoUrbanFix();
extern "C" URBANFIX_EXPORT void destruirNucleoUrbanFix(INucleoUrbanFix* instancia);

#endif // I_NUCLEO_URBANFIX_H