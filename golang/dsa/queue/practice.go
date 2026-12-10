package queue

/*
NOTE:
https://leetcode.com/problems/implement-queue-using-stacks -> EASY
https://leetcode.com/problems/number-of-recent-calls -> EASY
https://leetcode.com/problems/design-circular-queue -> MEDIUM
https://leetcode.com/problems/rotting-oranges -> MEDIUM
https://leetcode.com/problems/dota2-senate -> MEDIUM
*/

type MyQueue struct {
	inbox  []int
	outbox []int
}

func Constructor() MyQueue {
	return MyQueue{
		inbox:  []int{},
		outbox: []int{},
	}
}

func (q *MyQueue) Push(x int) {
	q.inbox = append(q.inbox, x)
}

func (q *MyQueue) transfer() {
	if len(q.outbox) != 0 {
		return
	}

	for len(q.inbox) > 0 {
		inV := q.inbox[len(q.inbox)-1]
		q.inbox = q.inbox[:len(q.inbox)-1]
		q.outbox = append(q.outbox, inV)
	}
}

func (q *MyQueue) Pop() int {
	q.transfer()
	outV := q.outbox[len(q.outbox)-1]
	q.outbox = q.outbox[:len(q.outbox)-1]
	return outV
}

func (q *MyQueue) Peek() int {
	q.transfer()
	front := q.outbox[len(q.outbox)-1]
	return front
}

func (q *MyQueue) Empty() bool {
	return len(q.inbox) == 0 && len(q.outbox) == 0
}
