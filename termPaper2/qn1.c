#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Function executed by each worker thread
void *execute_task(void *arg) {
    // Part c: Casting the argument back to an integer
    int task_num = *(int *)arg;

    // Part a: Display Thread ID, Task Number, and start message
    printf("Thread ID: %lu | Task #%d: Started execution.\n",
           (unsigned long)pthread_self(), task_num);

    // Simulate some work
    sleep(1);

    return NULL;
}

int main() {
    pthread_t worker_threads[5]; // Array to hold 5 thread identifiers
    int task_numbers[5];         // Array to store unique task IDs

    // Part a: Creating five worker threads
    for (int i = 0; i < 5; i++) {
        task_numbers[i] = i + 1; // Assign unique task number

        // pthread_create starts the thread and passes the address of the task number
        if (pthread_create(&worker_threads[i], NULL, execute_task, &task_numbers[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Part b: Main thread waits for all worker threads to complete
    for (int i = 0; i < 5; i++) {
        pthread_join(worker_threads[i], NULL);
    }

    // Message displayed after all joins are successful
    printf("All scheduled tasks have completed successfully.\n");

    return 0;
}
