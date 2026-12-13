#ifndef TST_URBANFIX_H
#define TST_URBANFIX_H

#include <QObject>

class TstUrbanFix : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    void dllRegistraOcorrenciaEExecutaOS();
    void guiRegistraOcorrenciaAtualizaTabela();
    void guiBloqueiaExecucaoSemEquipeValida();
    void handleBodyCicloDeVidaDaFachada();
};

#endif // TST_URBANFIX_H