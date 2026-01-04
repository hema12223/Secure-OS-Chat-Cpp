#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , _client(nullptr)
{
    ui->setupUi(this);
    ui->centralwidget->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionConnect_triggered()
{
    if (_client) return;


    QString serverIp = "192.168.1.4";
    ushort serverPort = 3333;

    _client = new ClientManager(QHostAddress(serverIp), serverPort);

    connect(_client, &ClientManager::connected, [this](){
        ui->centralwidget->setEnabled(true);
    });
    connect(_client, &ClientManager::disconnected, [this](){
        ui->centralwidget->setEnabled(false);
        _client->deleteLater();
        _client = nullptr;
    });
    connect(_client, &ClientManager::dataReceived, this, &MainWindow::dataReceived);
    _client->connectToServer();
}

void MainWindow::dataReceived(QByteArray data){
    QString message = "Server: " + QString(data);
    QListWidgetItem *item = new QListWidgetItem(message);
    item->setTextAlignment(Qt::AlignLeft);
    ui->lstMessage->addItem(item);
}

void MainWindow::on_btnSend_clicked()
{
    auto message = ui->lnMessage->text().trimmed();
    if (message.isEmpty()) return;

    _client->sendMessage(message);

    QListWidgetItem *item = new QListWidgetItem(message);
    item->setTextAlignment(Qt::AlignRight);

    ui->lstMessage->addItem(item);
    ui->lnMessage->setText("");
}
