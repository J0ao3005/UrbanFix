#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "i_nucleo_urbanfix.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void atualizarDadosNucleo();

private:
    Ui::MainWindow *ui;
    INucleoUrbanFix *nucleo;
};

#endif // MAINWINDOW_H