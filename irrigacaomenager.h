#ifndef IRRIGACAOMENAGER_H
#define IRRIGACAOMENAGER_H

#include <QObject>
#include <QString>
#include <QStringList>

class IrrigacaoMenager : public QObject
{
    Q_OBJECT
public:
    explicit IrrigacaoMenager(QObject *parent = nullptr);
    void processarDados(const QString &mensagem);
    QString getUmidadeAtual() const;
    QString getUltimaIrrigacao() const;

private:
    QString umidadeAtual;
    QString ultimaIrrigacao;
};

#endif // IRRIGACAOMENAGER_H