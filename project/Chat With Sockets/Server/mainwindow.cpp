#include "mainwindow.h"
#include "ClientChatWidget.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , _server(nullptr)
{
    ui->setupUi(this);
    setupServer();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupServer()
{
    _server = new ServerManager();
    connect(_server, &ServerManager::newClientConnected, this, &MainWindow::newClientConnected);
    connect(_server, &ServerManager::clientDisconnected, this, &MainWindow::clientDisconnected);
}

void MainWindow::newClientConnected(QTcpSocket *client){
    auto id = client->property("id").toInt();
    ui->lstClients->addItem(QString("New Client Connected: %1").arg(id));

    auto chatWidget = new ClientChatWidget(client);
    ui->tbChats->addTab(chatWidget, QString("Client (%1)").arg(id));
}

void MainWindow::clientDisconnected(QTcpSocket *client){
    auto id = client->property("id").toInt();
    ui->lstClients->addItem(QString("Client Disconnected: %1").arg(id));
}

void MainWindow::on_btnDisconnectAll_clicked(){
    _server->disconnectAllClients();
    ui->lstClients->clear();

    while(ui->tbChats->count() > 0){
        QWidget *widget = ui->tbChats->widget(0);
        ui->tbChats->removeTab(0);
        widget->deleteLater();
    }
}
