#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int departments_done = 0;        // Shared counter
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER; // Mutex
pthread_cond_t all_done_cond = PTHREAD_COND_INITIALIZER; // Condition Variable

const char *depts[] = {"Computer Science", "Mathematics", "Physics", "Statistics"};

void *process_marks(void *arg) {
    long id = (long)arg;

    // a) Display processing progress
    printf("[Worker] Department of %s: Processing marks...\n", depts[id]);
    sleep(1 + id); // Simulate variable processing time
    printf("[Worker] Department of %s: Mark submission complete.\n", depts[id]);

    pthread_mutex_lock(&count_mutex);
    departments_done++;

    // Signal the reporting thread if all 4 departments are finished
    if (departments_done == 4) {
        pthread_cond_signal(&all_done_cond);
    }
    pthread_mutex_unlock(&count_mutex);

    return NULL;
}

void *generate_report(void *arg) {
    pthread_mutex_lock(&count_mutex);

    // b) Ensure reporting thread waits until all 4 departments are done
    while (departments_done < 4) {
        printf("[Reporter] Waiting for all departments to submit marks...\n");
        pthread_cond_wait(&all_done_cond, &count_mutex); // Sleep and release mutex
    }

    printf("\n--- FINAL CLASS REPORT ---\n");
    printf("All scheduled marks have been processed successfully.\n");
    printf("Status: COMPLETED\n");

    pthread_mutex_unlock(&count_mutex);
    return NULL;
}

int main() {
    pthread_t workers[4], reporter;

    pthread_create(&reporter, NULL, generate_report, NULL);

    for (long i = 0; i < 4; i++) {
        pthread_create(&workers[i], NULL, process_marks, (void *)i);
    }

    for (int i = 0; i < 4; i++) pthread_join(workers[i], NULL);
    pthread_join(reporter, NULL);

    return 0;
}

