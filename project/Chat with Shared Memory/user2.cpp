
#include <iostream>
#include <thread>
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "chat_defs.h"

using namespace std;

ChatMemory* shm_ptr;

void read_messages() {
    while (true) {

        sem_wait(&shm_ptr->data_ready1);
        
        cout << "\n[User 1]: " << shm_ptr->msg_from_1 << endl;
        cout << "[Me]: " << flush;
    }
}

int main() {

    int fd = shm_open(SHM_NAME, O_RDWR, 0666);
    
    if (fd == -1) {
        cout << "Error: Run User 1 first!" << endl;
        return 1;
    }


    shm_ptr = (ChatMemory*)mmap(0, sizeof(ChatMemory), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    cout << "User 2 Connected!" << endl;

    thread reader(read_messages);
    reader.detach();

    string input;
    while (true) {
        cout << "[Me]: ";
        getline(cin, input);


        sem_wait(&shm_ptr->mutex2);
        strcpy(shm_ptr->msg_from_2, input.c_str());
        sem_post(&shm_ptr->mutex2);
        

        sem_post(&shm_ptr->data_ready2);
    }

    return 0;
}
