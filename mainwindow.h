#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "serialmenager.h"
#include "irrigacaomenager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionVer_Historico_triggered();
    void on_botao_irrigar_clicked;
    void on_botao_fechar_clicked();

private:
    Ui::MainWindow *ui;
    SerialMenager *serialMenager;
    IrrigacaoMenager *irrigacaoMenager;
};

#endif // MAINWINDOW_H