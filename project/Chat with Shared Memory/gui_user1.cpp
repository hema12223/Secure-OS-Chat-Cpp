#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QThread> 
#include <QMessageBox>


#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include "chat_defs.h" 



class ReceiverThread : public QThread {
    Q_OBJECT 

public:
    ChatMemory* shm_ptr; 

    void run() override {

        while (true) {

            sem_wait(&shm_ptr->data_ready2);
            

            QString msg = QString::fromLocal8Bit(shm_ptr->msg_from_2);
            

            emit messageReceived(msg);
        }
    }

signals:

    void messageReceived(QString msg);
};


class ChatWindow : public QWidget {
    Q_OBJECT

public:
    ChatWindow() {
        setupUI();     
        setupMemory(); 
    }

    /
    ~ChatWindow() {
        shm_unlink(SHM_NAME); 
    }

private slots:
   
    void updateChat(QString msg) {
        chatArea->append("<font color='red'>User 2: " + msg + "</font>");
    }

  
    void sendMessage() {
        QString text = inputField->text();
        if (text.isEmpty()) return;

       
        chatArea->append("<font color='blue'>Me: " + text + "</font>");
        
        
        sem_wait(&shm_ptr->mutex1); 
        
        
        QByteArray ba = text.toLocal8Bit();
        strcpy(shm_ptr->msg_from_1, ba.data());
        
        sem_post(&shm_ptr->mutex1); 
        sem_post(&shm_ptr->data_ready1); 


        inputField->clear();
    }

private:
    ChatMemory* shm_ptr;
    ReceiverThread* worker; 

    QTextEdit *chatArea;
    QLineEdit *inputField;
    QPushButton *sendBtn;

    void setupUI() {
        setWindowTitle("User 1 (Admin) - Shared Memory Chat");
        resize(400, 500);

        chatArea = new QTextEdit();
        chatArea->setReadOnly(true);
        
        inputField = new QLineEdit();
        sendBtn = new QPushButton("Send");

        QVBoxLayout *layout = new QVBoxLayout();
        layout->addWidget(new QLabel("Chat History:"));
        layout->addWidget(chatArea);
        layout->addWidget(inputField);
        layout->addWidget(sendBtn);
        setLayout(layout);

        
        connect(sendBtn, &QPushButton::clicked, this, &ChatWindow::sendMessage);
      
        connect(inputField, &QLineEdit::returnPressed, this, &ChatWindow::sendMessage);
    }

    void setupMemory() {
       
        int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
        ftruncate(fd, sizeof(ChatMemory));
        shm_ptr = (ChatMemory*)mmap(0, sizeof(ChatMemory), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

       
        sem_init(&shm_ptr->mutex1, 1, 1);
        sem_init(&shm_ptr->data_ready1, 1, 0);
        sem_init(&shm_ptr->mutex2, 1, 1);
        sem_init(&shm_ptr->data_ready2, 1, 0);

       
        worker = new ReceiverThread();
        worker->shm_ptr = shm_ptr; 
        
        connect(worker, &ReceiverThread::messageReceived, this, &ChatWindow::updateChat);
        
        worker->start(); 
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ChatWindow window;
    window.show();
    return app.exec();
}
#include "gui_user1.moc" 
