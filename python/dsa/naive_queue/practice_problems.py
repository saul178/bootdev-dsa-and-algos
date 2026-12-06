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
