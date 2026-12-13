from naive_queue import Queue


def matchmake(queue: Queue, user: tuple[str, str]) -> str:
    msg = ""
    name = user[0]
    action = user[1]

    if action == "join":
        queue.enqueue(name)
    elif action == "leave":
        queue.search_and_remove(name)
    if queue.size() >= 4:
        user1 = queue.dequeue()
        user2 = queue.dequeue()
        msg = f"{user1} matched {user2}!"
    else:
        msg = "No match found"

    return msg


class MyCircularQueue:
    def __init__(self, k: int):
        self.buffer: list[int] = [0] * k
        self.front: int = 0
        self.rear: int = 0
        self.len: int = 0
        self.capacity: int = k

    def enQueue(self, value: int) -> bool:
        if self.len == self.capacity:
            return False

        self.buffer[self.rear] = value
        self.rear = (self.rear + 1) % self.capacity
        self.len += 1
        return True

    def deQueue(self) -> bool:
        if self.len == 0:
            return False

        self.front = (self.rear + 1) % self.capacity
        self.len -= 1
        return True

    def Front(self) -> int:
        if self.len == 0:
            return -1

        return self.buffer[self.front]

    def Rear(self) -> int:
        if self.len == 0:
            return -1

        return self.buffer[(self.rear - 1 + self.capacity) % self.capacity]

    def isEmpty(self) -> bool:
        return self.len == 0

    def isFull(self) -> bool:
        return self.len == self.capacity
