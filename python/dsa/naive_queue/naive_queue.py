from typing import Any, List

"""
NOTE: this is a naive way to implement a queue because enqueue is O(n)
"""


class Queue:
    def __init__(self) -> None:
        self.items: list[Any] = []

    def enqueue(self, item: Any) -> None:
        self.items.insert(0, item)  # issue here not O(1)

    def dequeue(self) -> Any:
        if len(self.items) == 0:
            return None

        item = self.items[-1]
        del self.items[-1]
        return item

    def peek(self) -> Any:
        if len(self.items) == 0:
            return None
        return self.items[-1]

    def size(self) -> int:
        return len(self.items)

    def search_and_remove(self, item) -> Any:
        if item not in self.items:
            return None

        self.items.remove(item)
        return item
