#ifndef URBANFIX_GUI_GLOBAL_H
#define URBANFIX_GUI_GLOBAL_H

/**
 * \file urbanfix_gui_global.h
 * \brief Macro de exportação do componente de APRESENTAÇÃO (DLL UrbanFixGUI).
 */

#include <QtCore/qglobal.h>

#if defined(URBANFIX_GUI_LIBRARY)
#  define URBANFIX_GUI_EXPORT Q_DECL_EXPORT
#else
#  define URBANFIX_GUI_EXPORT Q_DECL_IMPORT
#endif

#endif // URBANFIX_GUI_GLOBAL_H
