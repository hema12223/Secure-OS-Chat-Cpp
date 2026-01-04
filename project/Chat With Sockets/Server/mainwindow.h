#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ServerManager.h"
//#include "ClientChatWidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void newClientConnected(QTcpSocket *client); // declare the function handle new client connection
    void clientDisconnected(QTcpSocket *client); // declare the function handle client discconection
    void on_btnDisconnectAll_clicked(); //once clicked DisconnectAll button
private:
    Ui::MainWindow *ui;
    ServerManager *_server;

private:
    void setupServer();
};
#endif // MAINWINDOW_H
