#ifndef SERIALMENAGER_H
#define SERIALMENAGER_H

#include <QObject>
#include <QSerialPort> //conecta ao usb

class SerialMenager : public QObject
{
    Q_OBJECT
public:
    explicit SerialMenager(QObject *parent = nullptr); //construtor que roda quando a classe é criada
    ~SerialMenager();

    bool conectar(const QString &porta, qint32 baudRate); // abre o arduino
    void desconectar();
    void enviarComando(const QString &comando);

signals:
    void dadosRecebidos(const QString &dados);

private slots:
    void lerPorta(); //usb

private:
    QSerialPort *serialPort; //representante do cabo usb
    QByteArray bufferSerial;
};

#endif