#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_ELEMENTS 100000
#define MAX_THREADS 10
#define MAX_CAPACITY 1000

typedef struct thread_data {
  int id;
  int consumed;
  long long sum;
} thread_data;

int *input = NULL;
int *buffer = NULL;
int total_elements;
int producer_count;
int consumer_count;
int buffer_capacity;
int buffer_front;
int buffer_rear;
int buffer_count;
pthread_mutex_t buffer_mutex;
pthread_cond_t not_full;
pthread_cond_t not_empty;


int initialize_buffer(int capacity) {

  buffer = malloc(capacity * sizeof(int));

  if (buffer == NULL) {
    return 0;
  }

  buffer_capacity = capacity;
  buffer_front = 0;
  buffer_rear = 0;
  buffer_count = 0;

  pthread_mutex_init(&buffer_mutex, NULL);
  pthread_cond_init(&not_full, NULL);
  pthread_cond_init(&not_empty, NULL);

  return 1;

}

void destroy_buffer() {

  pthread_cond_destroy(&not_full);
  pthread_cond_destroy(&not_empty);
  pthread_mutex_destroy(&buffer_mutex);

  free(buffer);
  buffer = NULL;

}

void insert_value(int value) {

  pthread_mutex_lock(&buffer_mutex);

  while (buffer_count == buffer_capacity) {
    pthread_cond_wait(&not_full, &buffer_mutex);
  }

  buffer[buffer_rear] = value;
  buffer_rear = (buffer_rear + 1) % buffer_capacity;
  buffer_count++;

  pthread_cond_signal(&not_empty);
  pthread_mutex_unlock(&buffer_mutex);

}

int remove_value() {

  int value;

  pthread_mutex_lock(&buffer_mutex);

  while (buffer_count == 0) {
    pthread_cond_wait(&not_empty, &buffer_mutex);
  }

  value = buffer[buffer_front];
  buffer_front = (buffer_front + 1) % buffer_capacity;
  buffer_count--;

  pthread_cond_signal(&not_full);
  pthread_mutex_unlock(&buffer_mutex);

  return value;

}

void *produce(void *argument) {

  thread_data *data = argument;
  int index;

  for (index = data->id; index < total_elements; index += producer_count) {
    insert_value(input[index]);
  }

  return NULL;

}

void *consume(void *argument) {

  thread_data *data = argument;
  int quota = (total_elements - data->id + consumer_count - 1) / consumer_count;

  while (data->consumed < quota) {
    data->sum += remove_value();
    data->consumed++;
  }

  return NULL;

}


int main() {

  pthread_t producers[MAX_THREADS];
  pthread_t consumers[MAX_THREADS];
  thread_data producer_data[MAX_THREADS] = {0};
  thread_data consumer_data[MAX_THREADS] = {0};
  long long total_consumed = 0;
  long long total_sum = 0;
  int buffer_size;
  int index;

  if (scanf("%d %d %d %d", &total_elements, &producer_count, &consumer_count, &buffer_size) != 4 || total_elements < 1 || total_elements > MAX_ELEMENTS || producer_count < 1 || producer_count > MAX_THREADS || consumer_count < 1 || consumer_count > MAX_THREADS || buffer_size < 1 || buffer_size > MAX_CAPACITY) {
    printf("Invalid input.\n");
    return 1;
  }

  input = malloc(total_elements * sizeof(int));

  if (input == NULL) {
    printf("Memory allocation failed.\n");
    return 1;
  }

  for (index = 0; index < total_elements; index++) {
    if (scanf("%d", &input[index]) != 1 || input[index] < 1) {
      printf("Invalid element. Enter positive integers.\n");
      free(input);
      return 1;
    }
  }

  if (!initialize_buffer(buffer_size)) {
    printf("Memory allocation failed.\n");
    free(input);
    return 1;
  }

  for (index = 0; index < producer_count; index++) {
    producer_data[index].id = index;

    if (pthread_create(&producers[index], NULL, produce, &producer_data[index]) != 0) {
      printf("Thread creation failed.\n");
      return 1;
    }
  }

  for (index = 0; index < consumer_count; index++) {
    consumer_data[index].id = index;

    if (pthread_create(&consumers[index], NULL, consume, &consumer_data[index]) != 0) {
      printf("Thread creation failed.\n");
      return 1;
    }
  }

  for (index = 0; index < producer_count; index++) {
    pthread_join(producers[index], NULL);
  }

  for (index = 0; index < consumer_count; index++) {
    pthread_join(consumers[index], NULL);
    total_consumed += consumer_data[index].consumed;
    total_sum += consumer_data[index].sum;
  }

  printf("Total elements consumed: %lld\n", total_consumed);
  printf("Sum of elements: %lld\n", total_sum);

  destroy_buffer();
  free(input);

  return 0;

}