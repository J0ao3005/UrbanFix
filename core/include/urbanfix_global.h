#ifndef URBANFIX_GLOBAL_H
#define URBANFIX_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(URBANFIX_CORE_LIBRARY)
#  define URBANFIX_EXPORT Q_DECL_EXPORT
#else
#  define URBANFIX_EXPORT Q_DECL_IMPORT
#endif

#endif // URBANFIX_GLOBAL_H