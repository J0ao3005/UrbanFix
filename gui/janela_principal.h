#ifndef URBANFIX_JANELA_PRINCIPAL_H
#define URBANFIX_JANELA_PRINCIPAL_H

/**
 * \file janela_principal.h
 * \brief Fronteira pública do componente de APRESENTAÇÃO (DLL UrbanFixGUI).
 *
 * Quem monta a aplicação só precisa desta função: recebe a janela pronta, com o
 * núcleo de negócio injetado, sem conhecer a classe MainWindow nem o arquivo .ui.
 */

#include <QMainWindow>

#include "i_nucleo_urbanfix.h"
#include "urbanfix_gui_global.h"

/**
 * Cria a janela principal com o núcleo INJETADO.
 * Entrada: núcleo de negócio (precisa viver mais que a janela).
 * Saída: janela principal (pertence a quem chamou; libere com delete).
 */
URBANFIX_GUI_EXPORT QMainWindow* criarJanelaPrincipal(INucleoUrbanFix& nucleo);

#endif // URBANFIX_JANELA_PRINCIPAL_H
