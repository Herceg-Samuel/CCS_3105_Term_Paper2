#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define SIZE 5          // Shared buffer size
int buffer[SIZE];
int in = 0;             // Index for producer
int out = 0;            // Index for consumer
int count = 0;          // Tracks buffer status

pthread_mutex_t mutex;  // Mutex for buffer protection
sem_t empty;            // Counts empty slots
sem_t full;             // Counts occupied slots

void *producer(void *arg) {
    int item;
    for(int i = 0; i < 10; i++) {
        item = i + 1; // Produce item

        sem_wait(&empty);           // Wait if buffer is full
        pthread_mutex_lock(&mutex); // Enter critical section

        buffer[in] = item;
        in = (in + 1) % SIZE;
        count++;
        // b) Display Production Activity
        printf("[Producer] Thread ID: %lu | Produced Product #%d | Buffer Status: %d/%d\n",
               (unsigned long)pthread_self(), item, count, SIZE);

        pthread_mutex_unlock(&mutex); // Leave critical section
        sem_post(&full);              // Signal that an item is available

        usleep(500000); // Simulate production time
    }
    return NULL;
}

void *consumer(void *arg) {
    int item;
    for(int i = 0; i < 10; i++) {
        sem_wait(&full);            // Wait if buffer is empty
        pthread_mutex_lock(&mutex); // Enter critical section

        item = buffer[out];
        out = (out + 1) % SIZE;
        count--;
        // b) Display Consumption Activity
        printf("[Consumer] Thread ID: %lu | Purchased Product #%d | Buffer Status: %d/%d\n",
               (unsigned long)pthread_self(), item, count, SIZE);

        pthread_mutex_unlock(&mutex); // Leave critical section
        sem_post(&empty);             // Signal that a slot is free

        sleep(1); // Simulate consumption time
    }
    return NULL;
}

int main() {
    pthread_t prod_tid, cons_tid;

    pthread_mutex_init(&mutex, NULL); // Initialize mutex
    sem_init(&empty, 0, SIZE);        // Initialize empty count to 5
    sem_init(&full, 0, 0);           // Initialize full count to 0

    pthread_create(&prod_tid, NULL, producer, NULL);
    pthread_create(&cons_tid, NULL, consumer, NULL);

    pthread_join(prod_tid, NULL);
    pthread_join(cons_tid, NULL);

    pthread_mutex_destroy(&mutex); // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}
