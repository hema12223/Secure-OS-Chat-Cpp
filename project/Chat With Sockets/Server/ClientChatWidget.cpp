#include "ClientChatWidget.h"
#include "ui_ClientChatWidget.h"

ClientChatWidget::ClientChatWidget(QTcpSocket *client, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ClientChatWidget)
    , _client(client)
{
    ui->setupUi(this);
    connect(_client, &QTcpSocket::readyRead, this, &ClientChatWidget::dataReceived);
    connect(_client, &QTcpSocket::disconnected, this, &ClientChatWidget::clientDisconnected);
}

ClientChatWidget::~ClientChatWidget()
{
    delete ui;
}


void ClientChatWidget::dataReceived(){
    auto data = _client->readAll();
    QString message = QString(data);


    QListWidgetItem *item = new QListWidgetItem("Client: " + message);
    item->setTextAlignment(Qt::AlignLeft);
    ui->lstMessages->addItem(item);
}


void ClientChatWidget::on_btnSend_clicked(){
    QString message = ui->lnMessage->text().trimmed();
    if(message.isEmpty()) return;

    _client->write(message.toUtf8());

    QListWidgetItem *item = new QListWidgetItem("Me: " + message);
    item->setTextAlignment(Qt::AlignRight);

    ui->lstMessages->addItem(item);
    ui->lnMessage->setText("");
}

void ClientChatWidget::clientDisconnected(){
    ui->wdgSend->setEnabled(false);
}
