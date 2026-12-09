#include "dialog.h"
#include "ui_dialog.h"
#include <QSettings>
#include <QTableWidgetItem>
#include <QHeaderView>

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);

    ui->historico->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->historico->setEditTriggers(QAbstractItemView::NoEditTriggers);
    atualizarHistorico();
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::atualizarHistorico()
{
    // Carrega os dados salvos no QSettings
    QSettings settings("Sistema de Irrigação", "SistemaIrrigacao");
    QStringList historico = settings.value("historicoIrrigacao", QStringList()).toStringList();

    ui->historico->setRowCount(0);

    for (const QString &registro : historico) {
        QStringList partes = registro.split(';');
        if (partes.size() >= 2) {
            int linha = ui->historico->rowCount();
            ui->historico->insertRow(linha);

            QTableWidgetItem *itemData = new QTableWidgetItem(partes[0]);
            QTableWidgetItem *itemHora = new QTableWidgetItem(partes[1]);

            itemData->setTextAlignment(Qt::AlignCenter);
            itemHora->setTextAlignment(Qt::AlignCenter);

            ui->historico->setItem(linha, 0, itemData); // Coluna Data
            ui->historico->setItem(linha, 1, itemHora); // Coluna Hora
        }
    }
}
void Dialog::on_limpar_clicked()
{
    QSettings settings("Sistema de Irrigação", "SistemaIrrigacao");
    settings.remove("historicoIrrigacao");
    atualizarHistorico();
}

