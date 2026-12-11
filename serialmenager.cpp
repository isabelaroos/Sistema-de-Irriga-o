#include "serialmenager.h"
#include <QDebug>

SerialMenager::SerialMenager(QObject *parent)
    : QObject(parent)
{ //ponteiro para outro obj do nivel hierarquico, construtor serial menager
    serialPort = new QSerialPort(this);
    connect(serialPort, &QSerialPort::readyRead, this, &SerialMenager::lerPorta);
    //  emite sinal, emitido quando existirem dados disponíveis, obj receptor, executado quando sinal
}

SerialMenager::~SerialMenager()
{
    desconectar();
}

bool SerialMenager::conectar(const QString &porta, qint32 baudRate)
{
    serialPort->setPortName(porta);    //porta usada
    serialPort->setBaudRate(baudRate); //velocidade da comunicação
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);           //sem paridade
    serialPort->setStopBits(QSerialPort::OneStop);          //bit de parada
    serialPort->setFlowControl(QSerialPort::NoFlowControl); //controle de fluxo

    if (serialPort->open(QIODevice::ReadWrite)) { //abre a conexão
        qDebug() << "Serial conectada com sucesso!";
        return true;
    }
    qDebug() << "Erro ao abrir porta serial!";
    return false;
}

void SerialMenager::desconectar()
{ // encerra comunicação serial
    if (serialPort->isOpen()) {
        serialPort->close();
    }
}

void SerialMenager::lerPorta()
{
    bufferSerial.append(serialPort->readAll()); //le todos os bytes recebidos

    while (bufferSerial.contains('\n')) {
        int indiceQuebra = bufferSerial.indexOf('\n');
        QByteArray linha = bufferSerial.left(indiceQuebra);
        bufferSerial.remove(0, indiceQuebra + 1);


        emit dadosRecebidos(QString::fromUtf8(linha).trimmed()); //transforma p/ string
    }
}

void SerialMenager::enviarComando(const QString &comando)
{ //envia ao arduino
    if (serialPort->isOpen() && serialPort->isWritable()) {
        serialPort->write(comando.toUtf8()); //transforma em bytes
    }
}