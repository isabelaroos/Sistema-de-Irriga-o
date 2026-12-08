#ifndef IRRIGACAOMENAGER_H
#define IRRIGACAOMENAGER_H

#include <QString>

class IrrigacaoMenager {
public:
    IrrigacaoMenager();
    void processarDados(const QString &mensagem);
    QString getUmidadeAtual() const;
    QString getUltimaIrrigacao() const;

private:
    QString umidadeAtual;
    QString ultimaIrrigacao;
};

#endif