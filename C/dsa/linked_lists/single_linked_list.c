#include "single_linked_list.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Node;
Node *create_new_node(int val) {
  Node *node = malloc(sizeof(*node));
  if (!node) {
    return NULL;
  }

  node->data = val;
  node->next = NULL;
  return node;
}

void free_node(Node *node) {
  if (!node) {
    return;
  }
  free(node);
}

struct LinkedList;
LinkedList *create_new_linked_list() {
  LinkedList *new_list = malloc(sizeof(*new_list));
  if (!new_list) {
    return NULL;
  }

  new_list->head = NULL;
  new_list->tail = NULL;
  new_list->size = 0;
  return new_list;
}

void free_linked_list(LinkedList *ll) {
  if (!ll) {
    return;
  }

  Node *current = ll->head;
  while (current != NULL) {
    Node *next = current->next;
    free_node(current);
    current = next;
  }
  free(ll);
}

// insert operations
bool insert_head(LinkedList *ll, int data) {
  Node *new_head = create_new_node(data);
  if (!new_head) {
    return false;
  }

  if (ll->head == NULL) {
    ll->head = new_head;
    ll->tail = new_head;
    return true;
  }

  new_head->next = ll->head;
  ll->head = new_head;
  ll->size++;
  return true;
}

bool insert_tail(LinkedList *ll, int data) {
  Node *new_tail = create_new_node(data);
  if (!new_tail) {
    return false;
  }

  if (ll->head == NULL) {
    ll->head = new_tail;
    ll->tail = new_tail;
    return true;
  }

  ll->tail->next = new_tail;
  ll->tail = new_tail;
  new_tail->next = NULL;
  ll->size++;
  return true;
}

bool insert_at_index(LinkedList *ll, size_t index, int data) {}

// remove operations
Node *remove_from_head(LinkedList *ll) {}

Node *remove_from_tail(LinkedList *ll) {}

Node *remove_at_index(LinkedList *ll, size_t index) {}

// list info
size_t list_size(const LinkedList *ll) { return ll->size; }

bool is_list_empty(const LinkedList *ll) { return ll->size == 0; }

void print_list(const LinkedList *ll) {
  if (ll->head == NULL) {
    return;
  }

  Node *current = ll->head;
  while (current != NULL) {
    printf("(%d)->", current->data);
    current = current->next;
  }
  printf("NULL\n");
}

// practice problems
void reverse_list(LinkedList *ll) {}
