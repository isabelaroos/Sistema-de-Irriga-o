#include "irrigacaomenager.h"
#include <QStringList>
#include <QString>

IrrigacaoMenager::IrrigacaoMenager(QObject *parent) : QObject(parent)
{
    umidadeAtual = "0%";
    ultimaIrrigacao = "Nunca";
}

void IrrigacaoMenager::processarDados(const QString &mensagem)
{
    // Divide a mensagem usando a vírgula como separador (ex: "45,14:30")
    QStringList partes = mensagem.trimmed().split(',');

    if (partes.size() >= 2) { //verifica se vieram os dois dados
        umidadeAtual = partes[0].trimmed() + "%";

        ultimaIrrigacao = partes[1].trimmed();
    }
}

QString IrrigacaoMenager::getUmidadeAtual() const
{
    return umidadeAtual;
}

QString IrrigacaoMenager::getUltimaIrrigacao() const
{
    return ultimaIrrigacao;
}