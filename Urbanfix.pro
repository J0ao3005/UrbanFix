# UrbanFix - arquitetura em 3 camadas (Sprint 10): exe + 3 DLLs
#   dados : UrbanFixDados (acesso a dados, SQLite)
#   core  : UrbanFixCore  (lógica de negócio)
#   gui   : UrbanFixGUI   (apresentação, Qt Designer)
#   app   : UrbanFix      (executável: framework + injeção das camadas)
#   tests : QTest de aceitação (GUI) e testes dos componentes

TEMPLATE = subdirs

SUBDIRS += dados core gui app tests

app.depends = dados core gui
tests.depends = dados core gui
