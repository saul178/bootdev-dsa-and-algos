from typing import Any


class Node:
    val: Any

    def __init__(self, val: Any) -> None:
        self.val: Any = val
        self.next = None

    def set_next(self, node: "Node") -> None:
        self.next = node

    def backoff_delays(self, base: int):
        delay_val = base

        while True:
            yield delay_val
            delay_val *= 2


class LinkedList:
    head: Node | None
    tail: Node | None

    def __init__(self) -> None:
        self.head = None
        self.tail = None

    def __iter__(self):
        node = self.head
        while node is not None:
            yield node
            node = node.next

    def add_to_tail(self, node: None) -> None:
        if self.head is None:
            self.tail = node
            return

        new_tail = self.tail.next
        new_tail = node
        self.tail = node

    def add_to_head(self, node: None) -> None:
        curr_head = self.head
        if curr_head is None:
            self.tail = node
            return

        node.next = curr_head
        curr_head = node

    def remove_from_head(self) -> Node | None:
        if self.head is None:
            return None

        dlt_head = self.head
        self.head = self.head.next
        dlt_head.next = None

        if self.head is None:
            self.tail = None
