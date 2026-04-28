#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

sem_t mutex, wrt;
int readcount = 0;

void* reader(void* arg) {
    int id = *(int*)arg;

    sem_wait(&mutex);
    readcount++;
    if(readcount == 1)
        sem_wait(&wrt);   // first reader blocks writer
    sem_post(&mutex);

    cout << "Reader " << id << " is reading\n";
    sleep(1);

    sem_wait(&mutex);
    readcount--;
    if(readcount == 0)
        sem_post(&wrt);   // last reader allows writer
    sem_post(&mutex);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    sem_wait(&wrt);
    cout << "Writer " << id << " is writing\n";
    sleep(1);
    sem_post(&wrt);

    return NULL;
}

int main() {
    pthread_t r[3], w[2];
    int id[3];

    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    // Create reader threads
    for(int i=0;i<3;i++){
        id[i] = i+1;
        pthread_create(&r[i], NULL, reader, &id[i]);
    }

    // Create writer threads
    for(int i=0;i<2;i++){
        id[i] = i+1;
        pthread_create(&w[i], NULL, writer, &id[i]);
    }

    // Join threads
    for(int i=0;i<3;i++)
        pthread_join(r[i], NULL);

    for(int i=0;i<2;i++)
        pthread_join(w[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&wrt);

    return 0;
}








// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Initialize:
// readcount = 0
// Semaphore mutex = 1 (for readcount protection)
// Semaphore wrt = 1 (for writer access)
// 🔹 Reader Process
// When a reader wants to read:
// Wait (lock) mutex
// Increment readcount
// If readcount == 1:
// Wait (lock) wrt → block writers
// Signal (unlock) mutex
// Perform reading operation
// Wait (lock) mutex
// Decrement readcount
// If readcount == 0:
// Signal (unlock) wrt → allow writers
// Signal (unlock) mutex
// 🔹 Writer Process
// When a writer wants to write:
// Wait (lock) wrt
// Perform writing operation
// Signal (unlock) wrt
// 🔹 End
// Stop
// 🎯 Viva Summary:
// Multiple readers can read at same time ✔️
// Writers need exclusive access ✔️
// First reader blocks writers ✔️
// Last reader allows writers ✔️
// This is Reader Priority solution ❗