#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 3
#define ITEMS_PER_PRODUCER 8

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int count = 0;

pthread_mutex_t mutex;
sem_t empty;
sem_t full;

void* producer(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {
        int item = id * 100 + i;
        
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);
        
        buffer[in] = item;
        printf("Producer %d produced item %d at position %d (Count: %d/%d)\n", 
               id, item, in, count + 1, BUFFER_SIZE);
        in = (in + 1) % BUFFER_SIZE;
        count++;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        
        usleep(100000); // Sleep 100ms
    }
    
    printf("Producer %d finished\n", id);
    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    int consumed = 0;
    int expected = ITEMS_PER_PRODUCER * NUM_PRODUCERS / NUM_CONSUMERS;
    
    while (consumed < expected) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);
        
        int item = buffer[out];
        printf("Consumer %d consumed item %d from position %d (Count: %d/%d)\n", 
               id, item, out, count - 1, BUFFER_SIZE);
        out = (out + 1) % BUFFER_SIZE;
        count--;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        
        consumed++;
        usleep(150000); // Sleep 150ms
    }
    
    printf("Consumer %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t prod_threads[NUM_PRODUCERS];
    pthread_t cons_threads[NUM_CONSUMERS];
    int prod_ids[NUM_PRODUCERS];
    int cons_ids[NUM_CONSUMERS];
    
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    
    printf("Starting Bounded Buffer Producer-Consumer\n");
    printf("Buffer Size: %d, Producers: %d, Consumers: %d\n\n", 
           BUFFER_SIZE, NUM_PRODUCERS, NUM_CONSUMERS);
    
    // Create producers
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        prod_ids[i] = i + 1;
        pthread_create(&prod_threads[i], NULL, producer, &prod_ids[i]);
    }
    
    // Create consumers
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        cons_ids[i] = i + 1;
        pthread_create(&cons_threads[i], NULL, consumer, &cons_ids[i]);
    }
    
    // Wait for all threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(prod_threads[i], NULL);
    }
    
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(cons_threads[i], NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
    
    printf("\nAll threads completed. Final buffer count: %d\n", count);
    
    return 0;
}