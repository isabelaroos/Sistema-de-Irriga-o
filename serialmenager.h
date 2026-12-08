#ifndef SERIALMENAGER_H
#define SERIALMENAGER_H

#include <QObject>
#include <QSerialPort> //conrcta ao usb
class SerialMenager : public QObject {
    Q_OBJECT
public:
    explicit SerialMenager(QObject *parent = nullptr); //construtor que roda quando a classe é criada
    ~SerialMenager(); //destrutor

    bool conectar(const QString &porta, qint32 baudRate); // abre o arduino
    void desconectar(); //encerra coneccao com a porta serial
    void enviarComando(const QString &comando);

signals:
    void dadosRecebidos(const QString &dados);

private slots:
    void lerPorta(); //usb

private:
    QSerialPort *serialPort; //representante do cabo usb
};

#endif