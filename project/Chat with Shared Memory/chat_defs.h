// chat_defs.h
#ifndef CHAT_DEFS_H
#define CHAT_DEFS_H

#include <semaphore.h>


#define SHM_NAME "/my_chat_memory"
#define BUF_SIZE 1024


struct ChatMemory {
    
    sem_t mutex1;     
    sem_t data_ready1; 
    
    sem_t mutex2;     
    sem_t data_ready2; 

  
    char msg_from_1[BUF_SIZE]; 
    char msg_from_2[BUF_SIZE]; 
};

#endif
