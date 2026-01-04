#include "ServerManager.h"

ServerManager::ServerManager(ushort port, QObject *parent)
    : QObject{parent}
{
    _server = new QTcpServer(this);

    connect(_server, &QTcpServer::newConnection, this, &ServerManager::onNewConnection);


    if(_server->listen(QHostAddress::Any, port)){
        qDebug() << "Server started on port" << port;
    } else {
        qDebug() << "Server failed to start";
    }
}

void ServerManager::onNewConnection(){
    QTcpSocket *client = _server->nextPendingConnection();

    int id = client->socketDescriptor();
    client->setProperty("id", id);

    _clients << client;

    connect(client, &QTcpSocket::disconnected, this, &ServerManager::onClientDisconnected);

    emit newClientConnected(client);
}

void ServerManager::onClientDisconnected(){
    QTcpSocket *client = qobject_cast<QTcpSocket *>(sender());
    if(client){
        _clients.removeOne(client);
        emit clientDisconnected(client);
        client->deleteLater();
    }
}

void ServerManager::disconnectAllClients(){
    for(auto client : _clients){
        client->disconnectFromHost();
    }
    _clients.clear();
}
