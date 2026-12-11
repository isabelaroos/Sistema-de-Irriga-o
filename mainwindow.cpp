#include "mainwindow.h"
#include <QDateTime>
#include <QSettings>
#include <QStringList>
#include "./ui_mainwindow.h"
#include "dialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //aloca na memória os gerenciadores garantindo uso
    serialMenager = new SerialMenager(this);
    irrigacaoMenager = new IrrigacaoMenager(this);

    // Recupera a umidade mínima e o último registro do histórico via QSettings
    QSettings settings("Sistema de Irrigação", "SistemaIrrigacao");
    double minUmidSalva = settings.value("minUmid", 0.0).toDouble();
    ui->minUmid->setValue(minUmidSalva);

    QStringList historicoInicial = settings.value("historicoIrrigacao", QStringList()).toStringList();
    if (!historicoInicial.isEmpty()) {
        QStringList ultimo = historicoInicial.last().split(';');
        ui->dados_ultima->setText(ultimo.size() >= 2
                                      ? ultimo[0].trimmed() + " " + ultimo[1].trimmed()
                                      : historicoInicial.last());
    } else {
        ui->dados_ultima->setText(irrigacaoMenager->getUltimaIrrigacao());
    }

    // Salva automaticamente no QSettings sempre que o valor do QDoubleSpinBox mudar
    connect(ui->minUmid,
            QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this,
            [=](double valor) {
                QSettings settings("Sistema de Irrigação", "SistemaIrrigacao");
                settings.setValue("minUmid", valor);

                //serialMenager->enviarComando("MIN:" + QString::number(valor) + "\n");
            });

    connect(serialMenager, &SerialMenager::dadosRecebidos, this, [=](const QString &dados) {
        irrigacaoMenager->processarDados(dados);

        ui->dados_atual->setText(irrigacaoMenager->getUmidadeAtual());
    });

    //portas do arduino
    serialMenager->conectar("COM5", 9600);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionVer_Historico_triggered()
{
    Dialog dlg(this);
    dlg.exec(); //exibe o dialog
}

void MainWindow::on_botao_irrigar_clicked()
{
    // Envia comando para acionar o Pin 8 (MOSFET/bomba) no Arduino
    serialMenager->enviarComando("IRRIGAR_AGORA\n");

    // Ação de irrigar manualmente e registrar no histórico via QSettings
    QString dataAtual = QDateTime::currentDateTime().toString("dd/MM/yyyy");
    QString horaAtual = QDateTime::currentDateTime().toString("HH:mm:ss");

    QSettings settings("Sistema de Irrigação", "SistemaIrrigacao");
    QStringList historico = settings.value("historicoIrrigacao", QStringList()).toStringList();
    historico.append(dataAtual + ";"
                     + horaAtual); // Salva no formato Data;Hora para preencher a tabela
    settings.setValue("historicoIrrigacao", historico);

    if (!historico.isEmpty()) {
        QStringList ultimo = historico.last().split(';');
        ui->dados_ultima->setText(ultimo.size() >= 2
                                      ? ultimo[0].trimmed() + " " + ultimo[1].trimmed()
                                      : historico.last());
    }
}

void MainWindow::on_botao_fechar_clicked()
{
    close();
}