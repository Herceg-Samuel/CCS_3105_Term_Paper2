#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

// Shared inventory data
int stock_levels[] = {100, 100, 100, 100}; // Electronics, Groceries, Clothing, Stationery
int total_updates = 0;
const char *categories[] = {"Electronics", "Groceries", "Clothing", "Stationery"};

// Mutex to protect shared inventory and the total_updates counter
pthread_mutex_t inventory_lock;

// Structure to pass data to threads
typedef struct {
    int category_index;
} thread_data;

// Worker thread function
void *update_inventory(void *arg) {
    thread_data *data = (thread_data *)arg;
    int idx = data->category_index;

    // Simulate 5 updates per category to demonstrate concurrency
    for (int i = 0; i < 5; i++) {
        // b) Protect shared inventory data using a mutex
        pthread_mutex_lock(&inventory_lock);

        // a) Update inventory quantities
        int update_amount = (rand() % 10) + 1; // Random stock arrival
        stock_levels[idx] += update_amount;
        total_updates++;

        // a) Display category and updated stock level
        printf("[Thread %lu] Processing: %-12s | New Stock Level: %d\n",
               (unsigned long)pthread_self(), categories[idx], stock_levels[idx]);

        // Release the lock
        pthread_mutex_unlock(&inventory_lock);

        // a) Simulate processing delays using sleep()
        usleep(200000); // 0.2 seconds delay
    }

    return NULL;
}

int main() {
    pthread_t workers[4];
    thread_data t_args[4];

    // Initialize the mutex
    if (pthread_mutex_init(&inventory_lock, NULL) != 0) {
        perror("Mutex init failed");
        return 1;
    }

    // a) Create four worker threads
    for (int i = 0; i < 4; i++) {
        t_args[i].category_index = i;
        if (pthread_create(&workers[i], NULL, update_inventory, &t_args[i]) != 0) {
            perror("Thread creation failed");
            return 1;
        }
    }

    // b) Main thread waits for all worker threads to complete
    for (int i = 0; i < 4; i++) {
        pthread_join(workers[i], NULL);
    }

    // c) Final Inventory Summary
    printf("\n==============================================\n");
    printf("        FINAL INVENTORY SUMMARY\n");
    printf("==============================================\n");
    for (int i = 0; i < 4; i++) {
        printf("%-15s: %d units\n", categories[i], stock_levels[i]);
    }
    printf("----------------------------------------------\n");
    printf("Total number of stock updates performed: %d\n", total_updates);
    printf("Confirmation: Inventory synchronization completed successfully.\n");
    printf("==============================================\n");

    pthread_mutex_destroy(&inventory_lock);
    return 0;
}
