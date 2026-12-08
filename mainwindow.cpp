#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "dialog.h"
#include <QSettings>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //aloca na memória os gerenciadores garantindo uso
    serialMenager = new SerialMenager(this);
    irrigacaoMenager = new IrrigacaoMenager(this);

    // Recupera a umidade mínima salva anteriormente usando QSettings
    QSettings settings("MinhaEmpresa", "SistemaIrrigacao");
    double minUmidSalva = settings.value("minUmid", 0.0).toDouble();
    ui->minUmid->setValue(minUmidSalva);

    // Salva automaticamente no QSettings sempre que o valor do QDoubleSpinBox mudar
    connect(ui->minUmid, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [=](double valor){
        QSettings settings("MinhaEmpresa", "SistemaIrrigacao");
        settings.setValue("minUmid", valor);

        // Opcional: Enviar para o Arduino se ele precisar saber o novo limite
        // serialMenager->enviarComando("MIN:" + QString::number(valor));
    });

    // USANDO O NOME CORRETO "serialMenager"
    connect(serialMenager, &SerialMenager::dadosRecebidos, this, [=](const QString &dados){
        irrigacaoMenager->processarDados(dados);

        ui->dados_atual->setText(irrigacaoMenager->getUmidadeAtual());
        ui->dados_ultima->setText(irrigacaoMenager->getUltimaIrrigacao());
    });

    //portas do arduino
    serialMenager->conectar();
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
    // Ação de irrigar manualmente e registrar no histórico via QSettings
    QString dataAtual = QDateTime::currentDateTime().toString("dd/MM/yyyy");
    QString horaAtual = QDateTime::currentDateTime().toString("HH:mm:ss");

    QSettings settings("MinhaEmpresa", "SistemaIrrigacao");
    QStringList historico = settings.value("historicoIrrigacao", QStringList()).toStringList();
    historico.append(dataAtual + ";" + horaAtual); // Salva no formato Data;Hora para preencher a tabela
    settings.setValue("historicoIrrigacao", historico);

    ui->dados_ultima->setText(horaAtual);
}

void MainWindow::on_botao_fechar_clicked()
{
    close();
}