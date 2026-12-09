#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();

    // Recarrega os registros do QSettings na tabela historico
    void atualizarHistorico();

private slots:
    void on_limpar_clicked();

private:
    Ui::Dialog *ui;
};

#endif // DIALOG_H