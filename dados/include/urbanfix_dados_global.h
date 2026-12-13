#ifndef URBANFIX_DADOS_GLOBAL_H
#define URBANFIX_DADOS_GLOBAL_H

/**
 * \file urbanfix_dados_global.h
 * \brief Macro de exportação do componente de acesso a dados (UrbanFixDados).
 *
 * Ao compilar a própria DLL (URBANFIX_DADOS_LIBRARY definido no dados.pro) os símbolos
 * são exportados; quem só usa a DLL (o executável e os testes) os importa.
 */

#include <QtCore/qglobal.h>

#if defined(URBANFIX_DADOS_LIBRARY)
#  define URBANFIX_DADOS_EXPORT Q_DECL_EXPORT
#else
#  define URBANFIX_DADOS_EXPORT Q_DECL_IMPORT
#endif

#endif // URBANFIX_DADOS_GLOBAL_H
