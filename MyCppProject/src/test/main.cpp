// semaphore_example.cpp
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <vector>
#include <sys/sem.h>
#include <sys/ipc.h>

#define INVALID_HANDLE -1
#define NO_OF_SEMAPHORES 1

int main() {

key_t semkey = 0;
if(INVALID_HANDLE == (semget(semkey, NO_OF_SEMAPHORES, IPC_CREAT | IPC_EXCL))){
    int t = 0;
}

    return 0;
}
