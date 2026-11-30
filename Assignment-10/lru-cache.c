#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CAPACITY 1000
#define MAX_VALUE 100
#define HASH_SIZE 1009

typedef struct node {
  int key;
  char value[MAX_VALUE + 1];
  struct node *prev;
  struct node *next;
  struct node *hash_next;
} node;

node *hash_table[HASH_SIZE];
node *queue_head = NULL;
node *queue_tail = NULL;
int cache_capacity = 0;
int cache_size = 0;


int hash_index(int key) {

  return (unsigned int)key % HASH_SIZE;

}

node *find_node(int key) {

  node *current = hash_table[hash_index(key)];

  while (current != NULL && current->key != key) {
    current = current->hash_next;
  }

  return current;

}

void remove_from_hash(node *selected_node) {

  int index = hash_index(selected_node->key);
  node *current = hash_table[index];

  if (current == selected_node) {
    hash_table[index] = selected_node->hash_next;
    return;
  }

  while (current->hash_next != selected_node) {
    current = current->hash_next;
  }

  current->hash_next = selected_node->hash_next;

}

void remove_from_queue(node *selected_node) {

  if (selected_node->prev == NULL) {
    queue_head = selected_node->next;
  }

  else {
    selected_node->prev->next = selected_node->next;
  }

  if (selected_node->next == NULL) {
    queue_tail = selected_node->prev;
  }

  else {
    selected_node->next->prev = selected_node->prev;
  }

}

void add_to_front(node *selected_node) {

  selected_node->prev = NULL;
  selected_node->next = queue_head;

  if (queue_head == NULL) {
    queue_tail = selected_node;
  }

  else {
    queue_head->prev = selected_node;
  }

  queue_head = selected_node;

}

void clear_cache() {

  node *next_node;

  while (queue_head != NULL) {
    next_node = queue_head->next;
    free(queue_head);
    queue_head = next_node;
  }

  queue_tail = NULL;
  cache_size = 0;
  memset(hash_table, 0, sizeof(hash_table));

}

void create_cache(int capacity) {

  clear_cache();

  cache_capacity = capacity;

}

char *get_value(int key) {

  node *selected_node = find_node(key);

  if (selected_node == NULL) {
    return NULL;
  }

  remove_from_queue(selected_node);
  add_to_front(selected_node);

  return selected_node->value;

}

void put_value(int key, const char value[]) {

  node *selected_node = find_node(key);

  if (selected_node != NULL) {
    snprintf(selected_node->value, sizeof(selected_node->value), "%s", value);
    remove_from_queue(selected_node);
    add_to_front(selected_node);
    return;
  }

  if (cache_size == cache_capacity) {
    selected_node = queue_tail;
    remove_from_queue(selected_node);
    remove_from_hash(selected_node);
  }

  else {
    selected_node = calloc(1, sizeof(node));

    if (selected_node == NULL) {
      printf("Memory allocation failed.\n");
      return;
    }

    cache_size++;
  }

  selected_node->key = key;
  snprintf(selected_node->value, sizeof(selected_node->value), "%s", value);
  selected_node->hash_next = hash_table[hash_index(key)];
  hash_table[hash_index(key)] = selected_node;
  add_to_front(selected_node);

}


int main() {

  char command[20];
  char value[MAX_VALUE + 1];
  char *result;
  int number;

  while (scanf("%19s", command) == 1) {

    if (strcmp(command, "exit") == 0) {
      break;
    }

    else if (strcmp(command, "createCache") == 0) {

      if (scanf("%d", &number) != 1 || number < 1 || number > MAX_CAPACITY) {
        printf("Invalid capacity.\n");
        break;
      }

      create_cache(number);

    }

    else if (cache_capacity == 0) {
      printf("Create the cache first.\n");
      break;
    }

    else if (strcmp(command, "put") == 0) {

      if (scanf("%d %100s", &number, value) != 2) {
        printf("Invalid input.\n");
        break;
      }

      put_value(number, value);

    }

    else if (strcmp(command, "get") == 0) {

      if (scanf("%d", &number) != 1) {
        printf("Invalid input.\n");
        break;
      }

      result = get_value(number);

      if (result == NULL) {
        printf("NULL\n");
      }

      else {
        printf("%s\n", result);
      }

    }

    else {
      printf("Invalid command.\n");
      break;
    }

  }

  clear_cache();

  return 0;

}