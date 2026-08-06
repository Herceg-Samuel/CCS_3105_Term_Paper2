#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define DEPOSITS_PER_THREAD 10000
#define DEPOSIT_AMOUNT 1000

// Shared customer account balance 
long bank_balance = 0; 

// Declare and statically initialize a POSIX Mutex Lock
pthread_mutex_t balance_lock = PTHREAD_MUTEX_INITIALIZER;

// Thread function executed safely by multiple ATM terminals
void *protected_deposit(void *arg) {
    for (int i = 0; i < DEPOSITS_PER_THREAD; i++) {
        // 1. Acquire lock. Other threads must wait here if the lock is held.
        pthread_mutex_lock(&balance_lock);

        // 2. Critical Section: Safely manipulate the shared variable alone
        bank_balance += DEPOSIT_AMOUNT; 

        // 3. Release lock. The next waiting thread can now safely proceed.
        pthread_mutex_unlock(&balance_lock);
    }
    return NULL;
}

int main() {
    pthread_t atm_terminals[NUM_THREADS];

    printf("Starting 4 ATM terminals (Mutex Protected Deposits)...\n");

    // Create 4 concurrent threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&atm_terminals[i], NULL, protected_deposit, NULL) != 0) {
            perror("Failed to create ATM terminal thread");
            return 1;
        }
    }

    // Wait for all 4 ATM terminals to finish execution
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(atm_terminals[i], NULL);
    }

    // Destroy the mutex after use to clean up kernel structures
    pthread_mutex_destroy(&balance_lock);

    // Display final balance results
    printf("\n--- Mutex Synchronized Execution Results ---\n");
    printf("Expected Balance: KES %d\n", NUM_THREADS * DEPOSITS_PER_THREAD * DEPOSIT_AMOUNT);
    printf("Actual Balance:   KES %ld\n", bank_balance);
    printf("--------------------------------------------\n");

    return 0;
}
