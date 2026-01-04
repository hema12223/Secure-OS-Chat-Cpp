#ifndef CLIENTCHATWIDGET_H
#define CLIENTCHATWIDGET_H

#include <QWidget>
#include <QTcpSocket>
namespace Ui {
class ClientChatWidget;
}

class ClientChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ClientChatWidget(QTcpSocket *client, QWidget *parent = nullptr);
    ~ClientChatWidget();
private slots:
    void dataReceived(); //socket has new data to read
    void on_btnSend_clicked();  //when trigger the send button
    void clientDisconnected();  // when client disconnected "disable ui elements"
private:
    Ui::ClientChatWidget *ui; //pointer to elements in GUI
    QTcpSocket *_client; //store the pointer to network socket
};

#endif // CLIENTCHATWIDGET_H
