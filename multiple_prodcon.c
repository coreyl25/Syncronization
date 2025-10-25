#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdbool.h>

#define BUFFER_SIZE 10
#define NUM_TYPE_A_PRODUCERS 2
#define NUM_TYPE_B_PRODUCERS 2
#define NUM_TYPE_A_CONSUMERS 2
#define NUM_TYPE_B_CONSUMERS 2
#define ITEMS_PER_PRODUCER 6

typedef struct {
    int data;
    char type; // 'A' or 'B'
} Item;

Item buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int count = 0;

pthread_mutex_t mutex;
sem_t empty;
sem_t full_A;
sem_t full_B;

int countA = 0;
int countB = 0;

void* producer_A(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {
        Item item;
        item.data = id * 100 + i;
        item.type = 'A';
        
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);
        
        buffer[in] = item;
        countA++;
        printf("Producer-A %d produced item %d (Type A) at position %d (A:%d, B:%d)\n", 
               id, item.data, in, countA, countB);
        in = (in + 1) % BUFFER_SIZE;
        count++;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&full_A);
        
        usleep(100000);
    }
    
    printf("Producer-A %d finished\n", id);
    return NULL;
}

void* producer_B(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {
        Item item;
        item.data = id * 200 + i;
        item.type = 'B';
        
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);
        
        buffer[in] = item;
        countB++;
        printf("Producer-B %d produced item %d (Type B) at position %d (A:%d, B:%d)\n", 
               id, item.data, in, countA, countB);
        in = (in + 1) % BUFFER_SIZE;
        count++;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&full_B);
        
        usleep(120000);
    }
    
    printf("Producer-B %d finished\n", id);
    return NULL;
}

void* consumer_A(void* arg) {
    int id = *(int*)arg;
    int consumed = 0;
    int expected = ITEMS_PER_PRODUCER * NUM_TYPE_A_PRODUCERS / NUM_TYPE_A_CONSUMERS;
    
    while (consumed < expected) {
        sem_wait(&full_A);
        pthread_mutex_lock(&mutex);
        
        Item item = buffer[out];
        countA--;
        printf("Consumer-A %d consumed item %d (Type %c) from position %d (A:%d, B:%d)\n", 
               id, item.data, item.type, out, countA, countB);
        out = (out + 1) % BUFFER_SIZE;
        count--;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        
        consumed++;
        usleep(150000);
    }
    
    printf("Consumer-A %d finished\n", id);
    return NULL;
}

void* consumer_B(void* arg) {
    int id = *(int*)arg;
    int consumed = 0;
    int expected = ITEMS_PER_PRODUCER * NUM_TYPE_B_PRODUCERS / NUM_TYPE_B_CONSUMERS;
    
    while (consumed < expected) {
        sem_wait(&full_B);
        pthread_mutex_lock(&mutex);
        
        Item item = buffer[out];
        countB--;
        printf("Consumer-B %d consumed item %d (Type %c) from position %d (A:%d, B:%d)\n", 
               id, item.data, item.type, out, countA, countB);
        out = (out + 1) % BUFFER_SIZE;
        count--;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        
        consumed++;
        usleep(180000);
    }
    
    printf("Consumer-B %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t prodA_threads[NUM_TYPE_A_PRODUCERS];
    pthread_t prodB_threads[NUM_TYPE_B_PRODUCERS];
    pthread_t consA_threads[NUM_TYPE_A_CONSUMERS];
    pthread_t consB_threads[NUM_TYPE_B_CONSUMERS];
    
    int prodA_ids[NUM_TYPE_A_PRODUCERS];
    int prodB_ids[NUM_TYPE_B_PRODUCERS];
    int consA_ids[NUM_TYPE_A_CONSUMERS];
    int consB_ids[NUM_TYPE_B_CONSUMERS];
    
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full_A, 0, 0);
    sem_init(&full_B, 0, 0);
    
    printf("Starting Multiple Producer-Consumer Problem\n");
    printf("Buffer Size: %d\n", BUFFER_SIZE);
    printf("Type-A Producers: %d, Type-A Consumers: %d\n", 
           NUM_TYPE_A_PRODUCERS, NUM_TYPE_A_CONSUMERS);
    printf("Type-B Producers: %d, Type-B Consumers: %d\n\n", 
           NUM_TYPE_B_PRODUCERS, NUM_TYPE_B_CONSUMERS);
    
    // Create Type-A producers
    for (int i = 0; i < NUM_TYPE_A_PRODUCERS; i++) {
        prodA_ids[i] = i + 1;
        pthread_create(&prodA_threads[i], NULL, producer_A, &prodA_ids[i]);
    }
    
    // Create Type-B producers
    for (int i = 0; i < NUM_TYPE_B_PRODUCERS; i++) {
        prodB_ids[i] = i + 1;
        pthread_create(&prodB_threads[i], NULL, producer_B, &prodB_ids[i]);
    }
    
    // Create Type-A consumers
    for (int i = 0; i < NUM_TYPE_A_CONSUMERS; i++) {
        consA_ids[i] = i + 1;
        pthread_create(&consA_threads[i], NULL, consumer_A, &consA_ids[i]);
    }
    
    // Create Type-B consumers
    for (int i = 0; i < NUM_TYPE_B_CONSUMERS; i++) {
        consB_ids[i] = i + 1;
        pthread_create(&consB_threads[i], NULL, consumer_B, &consB_ids[i]);
    }
    
    // Wait for all threads
    for (int i = 0; i < NUM_TYPE_A_PRODUCERS; i++) {
        pthread_join(prodA_threads[i], NULL);
    }
    for (int i = 0; i < NUM_TYPE_B_PRODUCERS; i++) {
        pthread_join(prodB_threads[i], NULL);
    }
    for (int i = 0; i < NUM_TYPE_A_CONSUMERS; i++) {
        pthread_join(consA_threads[i], NULL);
    }
    for (int i = 0; i < NUM_TYPE_B_CONSUMERS; i++) {
        pthread_join(consB_threads[i], NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full_A);
    sem_destroy(&full_B);
    
    printf("\nAll threads completed. Final buffer count: %d\n", count);
    
    return 0;
}