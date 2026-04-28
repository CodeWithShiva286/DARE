#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0;

sem_t empty, full, mutex;

void* producer(void* arg) {
    for(int i = 1; i <= 5; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);

        buffer[in] = i;
        cout << "Produced: " << i << endl;
        in = (in + 1) % SIZE;

        sem_post(&mutex);
        sem_post(&full);

        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    for(int i = 1; i <= 5; i++) {
        sem_wait(&full);
        sem_wait(&mutex);

        int item = buffer[out];
        cout << "Consumed: " << item << endl;
        out = (out + 1) % SIZE;

        sem_post(&mutex);
        sem_post(&empty);

        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t p, c;

    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    return 0;
}


















// ✅ Algorithm (Step-by-Step)
// 🔹 Initialization
// Start
// Initialize:
// Buffer of fixed size
// in = 0, out = 0
// Initialize semaphores:
// empty = buffer size (counts empty slots)
// full = 0 (counts filled slots)
// mutex = 1 (for mutual exclusion)
// 🔹 Producer Process
// Repeat for each item to be produced:
// Wait (lock) empty → ensure space is available
// Wait (lock) mutex → enter critical section
// Insert item into buffer at position in
// Update in = (in + 1) % buffer size
// Signal (unlock) mutex
// Signal (unlock) full → item available
// 🔹 Consumer Process
// Repeat for each item to be consumed:
// Wait (lock) full → ensure item is available
// Wait (lock) mutex → enter critical section
// Remove item from buffer at position out
// Update out = (out + 1) % buffer size
// Signal (unlock) mutex
// Signal (unlock) empty → space available
// 🔹 End
// Stop
// 🎯 Viva Summary:
// empty → empty slots ✔️
// full → filled slots ✔️
// mutex → avoids race condition ✔️
// Prevents:
// Overflow (producer waits)
// Underflow (consumer waits)