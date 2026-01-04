// user1.cpp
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

        sem_wait(&shm_ptr->data_ready2);
        
        cout << "\n[User 2]: " << shm_ptr->msg_from_2 << endl;
        cout << "[Me]: " << flush; 
    }
}

int main() {

    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    

    ftruncate(fd, sizeof(ChatMemory));



    shm_ptr = (ChatMemory*)mmap(0, sizeof(ChatMemory), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);



    sem_init(&shm_ptr->mutex1, 1, 1);      
    sem_init(&shm_ptr->data_ready1, 1, 0);  
    
    sem_init(&shm_ptr->mutex2, 1, 1);
    sem_init(&shm_ptr->data_ready2, 1, 0);

    cout << "User 1 Chat Started... Waiting for User 2." << endl;


    thread reader(read_messages);
    reader.detach(); 


    string input;
    while (true) {
        cout << "[Me]: ";
        getline(cin, input); 


        sem_wait(&shm_ptr->mutex1);
        

        strcpy(shm_ptr->msg_from_1, input.c_str());
        

        sem_post(&shm_ptr->mutex1);
        

        sem_post(&shm_ptr->data_ready1);
    }

   
    shm_unlink(SHM_NAME);
    return 0;
}
