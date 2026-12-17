#include "single_linked_list.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Node;
struct LinkedList;

static void test_create_new_node(void) {
  Node *node = create_new_node(69);
  assert(node != NULL);
  assert(node->data == 69);
  assert(node->next == NULL);

  free_node(node);
}

static void test_create_new_linked_list(void) {
  LinkedList *list = create_new_linked_list();
  assert(list != NULL);
  assert(list->head == NULL);
  assert(list->tail == NULL);
  assert(list->size == 0);

  Node *first = create_new_node(10);
  Node *second = create_new_node(20);
  assert(first != NULL);
  assert(second != NULL);

  first->next = second;
  list->head = first;
  list->size++;
  list->tail = second;
  list->size++;

  assert(list->head->data == 10);
  assert(list->head->next == list->tail);
  assert(list->tail->data == 20);
  assert(list->tail->next == NULL);
  assert(list->size == 2);

  free_linked_list(list);
}

static void test_insert_head(void) {
  LinkedList *ll = create_new_linked_list();
  assert(ll != NULL);

  // insert into an empty list
  assert(insert_head(ll, 1));
  assert(ll->head != NULL);
  assert(ll->head == ll->tail);
  assert(ll->head->data == 1);
  assert(ll->tail->next == NULL);

  // insert into a non-empty list
  assert(insert_head(ll, 2));
  assert(ll->head->data == 2);
  assert(ll->head->next == ll->tail);
  assert(ll->tail->data == 1);
  assert(ll->tail->next == NULL);

  free_linked_list(ll);
}

static void test_insert_tail(void) {
  LinkedList *ll = create_new_linked_list();
  assert(ll != NULL);

  // test adding one node to tail should assign it to head and tail
  assert(insert_tail(ll, 420));
  assert(ll->head != NULL);
  assert(ll->tail != NULL);
  assert(ll->head == ll->tail);
  assert(ll->head->data == 420);
  assert(ll->tail->next == NULL);

  for (size_t i = 0; i < 5; ++i) {
    assert(insert_head(ll, i * 2));
  }

  assert(insert_tail(ll, 69));
  assert(ll->tail->data == 69);
  assert(ll->tail->next == NULL);

  int expected[] = {8, 6, 4, 2, 0, 420, 69};
  size_t expected_len = sizeof(expected) / sizeof(expected[0]);

  Node *current = ll->head;
  Node *last = NULL;
  for (size_t i = 0; i < expected_len; ++i) {
    assert(current != NULL);
    assert(current->data == expected[i]);
    last = current;
    current = current->next;
  }

  assert(current == NULL);
  assert(last == ll->tail);
  assert(last->data == 69);

  free_linked_list(ll);
}

static void test_removal_at_head(void) {
  LinkedList *ll = create_new_linked_list();
  assert(ll != NULL);

  int expected[] = {420, 67, 69, 10};
  size_t len = sizeof(expected) / sizeof(expected[0]);
  for (size_t i = 0; i < len; ++i) {
    assert(insert_head(ll, expected[i]));
  }

  Node out;
  assert(insert_head(ll, 42));
  assert(ll->size == len + 1);
  assert(remove_from_head(ll, &out));
  assert(ll->size == len);
  assert(out.data == 42 && out.next == NULL);

  Node *current = ll->head;
  for (size_t i = len; i-- > 0;) {
    assert(current != NULL);
    assert(current->data == expected[i]);
    current = current->next;
  }
  assert(current == NULL);
  free_linked_list(ll);
}

static void test_removal_of_only_element(void) {
  LinkedList *ll = create_new_linked_list();
  assert(ll != NULL);
  assert(insert_head(ll, 69));

  Node out;
  assert(remove_from_head(ll, &out));
  assert(out.data == 69 && out.next == NULL);
  assert(ll->head == NULL && ll->tail == NULL && ll->size == 0);
  assert(is_list_empty(ll));
  // assert that we return false on NULL and NULL
  assert(!remove_from_head(ll, &out));

  assert(insert_tail(ll, 420));
  assert(remove_from_tail(ll, &out));
  assert(out.data == 420 && out.next == NULL);
  assert(ll->head == NULL && ll->tail == NULL && ll->size == 0);
  assert(is_list_empty(ll));
  assert(!remove_from_tail(ll, &out));

  free_linked_list(ll);
}

static void test_removal_at_tail(void) {
  LinkedList *ll = create_new_linked_list();
  assert(ll);

  int expected[] = {420, 67, 69, 10};
  size_t len = sizeof(expected) / sizeof(expected[0]);
  for (size_t i = 0; i < len; ++i) {
    assert(insert_tail(ll, expected[i]));
  }

  Node out;
  assert(remove_from_tail(ll, &out));

  Node *current = ll->head;
  for (size_t i = 0; i < len - 1; ++i) {
    assert(current != NULL);
    assert(current->data == expected[i]);
    current = current->next;
  }
  assert(current == NULL);

  assert(ll->size == len - 1 && out.data == 10 && out.next == NULL);
  free_linked_list(ll);
}

int main(void) {
  test_create_new_node();
  test_create_new_linked_list();
  test_insert_head();
  test_insert_tail();
  test_removal_at_head();
  test_removal_of_only_element();
  test_removal_at_tail();
  puts("tests passed.");

  return 0;
}
