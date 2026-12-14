#include "single_linked_list.h"
#include <stdlib.h>
struct Node {
  int data;
  struct Node *next;
};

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

struct LinkedList {
  Node *head;
  Node *tail;
};

LinkedList *create_new_linked_list() {
  LinkedList *list = malloc(sizeof(*list));
  if (!list) {
    return NULL;
  }

  list->head = NULL;
  list->tail = NULL;
  return list;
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
