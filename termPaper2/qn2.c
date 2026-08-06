#include <stdio.h>
#include <pthread.h>

long balance = 0;              // Shared bank balance
pthread_mutex_t balance_lock;  // Mutex lock

void *deposit(void *arg) {
    for (int i = 0; i < 10000; i++) {
        // b) Protecting the shared balance using mutex
        pthread_mutex_lock(&balance_lock);
        balance += 1000;
        pthread_mutex_unlock(&balance_lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[4];

    // Initializing the mutex
    pthread_mutex_init(&balance_lock, NULL);

    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, deposit, NULL);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final Account Balance: KES %ld\n", balance);

    // Destroying the mutex after use to release resources
    pthread_mutex_destroy(&balance_lock);

    return 0;
}
