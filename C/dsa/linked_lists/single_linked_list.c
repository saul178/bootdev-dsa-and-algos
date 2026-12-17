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
    ll->size++;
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
    ll->size++;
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
bool remove_from_head(LinkedList *ll, Node *out) {
  if (ll == NULL || out == NULL || ll->head == NULL) {
    return false;
  }

  Node *old_head = ll->head;
  *out = *old_head;
  out->next = NULL;

  if (ll->head == ll->tail) {
    ll->head = NULL;
    ll->tail = NULL;
    free_node(old_head);
    ll->size--;
    return true;
  }

  ll->head = old_head->next;
  free_node(old_head);
  ll->size--;
  return true;
}

bool remove_from_tail(LinkedList *ll, Node *out) {
  if (ll == NULL || out == NULL || ll->head == NULL) {
    return false;
  }

  Node *old_tail = ll->tail;
  *out = *old_tail;
  out->next = NULL;

  if (ll->head == ll->tail) {
    ll->head = NULL;
    ll->tail = NULL;
    free_node(old_tail);
    ll->size--;
    return true;
  }

  Node *current = ll->head;
  while (current->next != old_tail) {
    current = current->next;
  }

  ll->tail = current;
  current->next = NULL;
  free_node(old_tail);
  ll->size--;
  return true;
}

// list info
bool remove_at_index(LinkedList *ll, size_t index, Node *out) {}

size_t list_size(const LinkedList *ll) { return ll->size; }

bool is_list_empty(const LinkedList *ll) { return ll->size == 0; }

void print_list(const LinkedList *ll) {
  if (ll->head == NULL) {
    printf("NULL");
    return;
  }

  const Node *current = ll->head;
  while (current != NULL) {
    printf("(%d|%p)%s", current->data, current->next,
           current->next != NULL ? " -> " : "\n");
    current = current->next;
  }
}

// practice problems
void reverse_list(LinkedList *ll) {}
