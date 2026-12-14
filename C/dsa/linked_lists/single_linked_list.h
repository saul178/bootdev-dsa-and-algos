#ifndef SINGLE_LINKED_LIST
#define SINGLE_LINKED_LIST

typedef struct Node Node;
Node *create_new_node(int val);
void free_node(Node *node);

typedef struct LinkedList LinkedList;
LinkedList *create_new_linked_list();
void free_linked_list(LinkedList *ll);
void insert_head(Node *node);
void insert_tail(Node *node);
Node *remove_from_head(LinkedList *ll);
Node *remove_from_tail(LinkedList *ll);

#endif
