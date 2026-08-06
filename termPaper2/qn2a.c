#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define DEPOSITS_PER_THREAD 10000
#define DEPOSIT_AMOUNT 1000

// Shared customer account balance initialized to KES 0
long bank_balance = 0; 

// Thread function executed simultaneously by multiple ATM terminals
void *unprotected_deposit(void *arg) {
    for (int i = 0; i < DEPOSITS_PER_THREAD; i++) {
        // Without synchronization, threads overlap while updating memory
        bank_balance += DEPOSIT_AMOUNT; 
    }
    return NULL;
}

int main() {
    pthread_t atm_terminals[NUM_THREADS];

    printf("Starting 4 ATM terminals (Unsynchronized Deposits)...\n");

    // Create 4 concurrent threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&atm_terminals[i], NULL, unprotected_deposit, NULL) != 0) {
            perror("Failed to create ATM terminal thread");
            return 1;
        }
    }

    // Wait for all 4 ATM terminals to complete transactions
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(atm_terminals[i], NULL);
    }

    // Display final balance results
    printf("\n--- Unsynchronized Execution Results ---\n");
    printf("Expected Balance: KES %d\n", NUM_THREADS * DEPOSITS_PER_THREAD * DEPOSIT_AMOUNT);
    printf("Actual Balance:   KES %ld\n", bank_balance);
    printf("----------------------------------------\n");

    return 0;
}
