# Ligação com os 3 componentes (DLLs) do UrbanFix - usado pelo executável e pelos testes.
#   UrbanFixDados (acesso a dados) | UrbanFixCore (negócio) | UrbanFixGUI (apresentação)

INCLUDEPATH += \
    $$PWD/core/include \
    $$PWD/dados/include \
    $$PWD/gui \
    $$PWD/src/persistencia

# No Windows o qmake separa release/ e debug/; no Linux a DLL fica direto na pasta.
win32:CONFIG(release, debug|release): SAIDA = release
else:win32:CONFIG(debug, debug|release): SAIDA = debug
else: SAIDA =

LIBS += \
    -L$$OUT_PWD/../dados/$$SAIDA -lUrbanFixDados \
    -L$$OUT_PWD/../core/$$SAIDA -lUrbanFixCore \
    -L$$OUT_PWD/../gui/$$SAIDA -lUrbanFixGUI

# Linux: o executável encontra as .so sem precisar de LD_LIBRARY_PATH
unix: QMAKE_RPATHDIR += $$OUT_PWD/../dados $$OUT_PWD/../core $$OUT_PWD/../gui

# Windows: copia as 3 DLLs para a pasta do executável depois de ligar
win32 {
    for(componente, $$list(dados/UrbanFixDados core/UrbanFixCore gui/UrbanFixGUI)) {
        QMAKE_POST_LINK += $$QMAKE_COPY $$shell_quote($$shell_path($$OUT_PWD/../$$dirname(componente)/$$SAIDA/$$basename(componente).dll)) $$shell_quote($$shell_path($$OUT_PWD/$$SAIDA)) $$escape_expand(\\n\\t)
    }
}
