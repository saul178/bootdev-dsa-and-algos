#ifndef SINGLE_LINKED_LIST
#define SINGLE_LINKED_LIST

// node initialization and destruction
#include <stdbool.h>
#include <stddef.h>
typedef struct Node {
  int data;
  struct Node *next;
} Node;

Node *create_new_node(int val);
void free_node(Node *node);

// single linked list initialization and destruction
typedef struct LinkedList {
  Node *head;
  Node *tail;
  size_t size;
} LinkedList;

LinkedList *create_new_linked_list();
void free_linked_list(LinkedList *ll);

// insert operations
bool insert_head(LinkedList *ll, int data);
bool insert_tail(LinkedList *ll, int data);
bool insert_at_index(LinkedList *ll, size_t index, int data);

// remove operations
bool remove_from_head(LinkedList *ll, Node *out);
bool remove_from_tail(LinkedList *ll, Node *out);
bool remove_at_index(LinkedList *ll, size_t index, Node *out);

// list info
size_t list_size(const LinkedList *ll);
bool is_list_empty(const LinkedList *ll);
void print_list(const LinkedList *ll);

// practice problems
void reverse_list(LinkedList *ll);

#endif
