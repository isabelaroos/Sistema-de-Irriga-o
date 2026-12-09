#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "irrigacaomenager.h"
#include "serialmenager.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionVer_Historico_triggered();
    void on_botao_irrigar_clicked();
    void on_botao_fechar_clicked();

private:
    Ui::MainWindow *ui;
    SerialMenager *serialMenager;
    IrrigacaoMenager *irrigacaoMenager;
};

#endif