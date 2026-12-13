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
