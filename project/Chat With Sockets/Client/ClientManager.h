#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <QObject>
#include <QTcpSocket>

class ClientManager : public QObject
{
    Q_OBJECT
public:
    explicit ClientManager(QHostAddress ip = QHostAddress::LocalHost, ushort port = 3333, QObject *parent = nullptr); //specify if the ip address will be in linux machine
    void connectToServer();
    void sendMessage(QString message);


signals:
    void connected();
    void disconnected();
    void dataReceived(QByteArray data);
private slots:
    void readyRead();
private:
    QTcpSocket *_socket;
    QHostAddress _ip;
    ushort _port;


};

#endif // CLIENTMANAGER_H
