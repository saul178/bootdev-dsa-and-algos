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
}

func (q *MyQueue) Pop() int {
}

func (q *MyQueue) Peek() int {
}

func (q *MyQueue) Empty() bool {
}
