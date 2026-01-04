#ifndef SERVERMANAGER_H
#define SERVERMANAGER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

class ServerManager : public QObject
{
    Q_OBJECT
public:
    explicit ServerManager(ushort port = 3333, QObject *parent = nullptr);
    void disconnectAllClients();

signals:
    void newClientConnected(QTcpSocket *client);
    void clientDisconnected(QTcpSocket *client);

private slots:
    void onNewConnection();
    void onClientDisconnected();

private:
    QTcpServer *_server;
    QList<QTcpSocket *> _clients;
};

#endif
