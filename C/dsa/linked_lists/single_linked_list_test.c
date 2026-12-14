#include "single_linked_list.h"
#include <assert.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *next;
};

struct LinkedList {
  Node *head;
  Node *tail;
};

int main(void) {
  Node *node = create_new_node(69);
  assert(node != NULL);
  assert(node->data == 69);
  assert(node->next == NULL);
  free_node(node);

  LinkedList *list = create_new_linked_list();
  assert(list != NULL);
  assert(list->head == NULL);
  assert(list->tail == NULL);

  Node *first = create_new_node(10);
  Node *second = create_new_node(20);
  assert(first != NULL);
  assert(second != NULL);

  first->next = second;
  list->head = first;
  list->tail = second;

  assert(list->head->data == 10);
  assert(list->head->next == list->tail);
  assert(list->tail->data == 20);
  assert(list->tail->next == NULL);

  free_linked_list(list); // Also frees both nodes.

  free_node(NULL);
  free_linked_list(NULL);

  return 0;
}
