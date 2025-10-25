#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define ITEMS_PER_PRODUCER 10

// Unbounded buffer node
typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int count;
} Buffer;

Buffer buffer = {NULL, NULL, 0};
pthread_mutex_t mutex;
sem_t items;

void buffer_insert(int item) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = item;
    node->next = NULL;
    
    if (buffer.tail == NULL) {
        buffer.head = buffer.tail = node;
    } else {
        buffer.tail->next = node;
        buffer.tail = node;
    }
    buffer.count++;
}

int buffer_remove() {
    if (buffer.head == NULL) return -1;
    
    Node* temp = buffer.head;
    int data = temp->data;
    buffer.head = buffer.head->next;
    
    if (buffer.head == NULL) {
        buffer.tail = NULL;
    }
    
    free(temp);
    buffer.count--;
    return data;
}

void* producer(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {
        int item = id * 100 + i;
        
        pthread_mutex_lock(&mutex);
        buffer_insert(item);
        printf("Producer %d produced item %d (Buffer size: %d)\n", 
               id, item, buffer.count);
        pthread_mutex_unlock(&mutex);
        
        sem_post(&items);
        usleep(100000); // Sleep 100ms
    }
    
    printf("Producer %d finished\n", id);
    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    int consumed = 0;
    
    while (consumed < ITEMS_PER_PRODUCER * NUM_PRODUCERS / NUM_CONSUMERS) {
        sem_wait(&items);
        
        pthread_mutex_lock(&mutex);
        int item = buffer_remove();
        printf("Consumer %d consumed item %d (Buffer size: %d)\n", 
               id, item, buffer.count);
        pthread_mutex_unlock(&mutex);
        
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
    sem_init(&items, 0, 0);
    
    printf("Starting Unbounded Buffer Producer-Consumer\n");
    printf("Producers: %d, Consumers: %d\n\n", NUM_PRODUCERS, NUM_CONSUMERS);
    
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
    sem_destroy(&items);
    
    printf("\nAll threads completed. Final buffer size: %d\n", buffer.count);
    
    return 0;
}