package queue

import (
	_ "fmt"
)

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

func _Constructor() MyQueue {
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

type RecentCounter struct {
	queue []int
}

func Constructor() RecentCounter {
	return RecentCounter{
		queue: []int{},
	}
}

func (rc *RecentCounter) Ping(t int) int {
	lowB := t - 3000
	rc.queue = append(rc.queue, t)

	v := rc.queue[0]
	for v < lowB {
		rc.queue = rc.queue[1:]
		v = rc.queue[0]
	}

	return len(rc.queue)
}

func predictPartyVictory(senate string) string {
	senateSize := len(senate)
	rad := []int{}
	dir := []int{}

	for i, s := range senate {
		if s == 'R' {
			rad = append(rad, i)
		} else {
			dir = append(dir, i)
		}
	}

	for len(rad) > 0 && len(dir) > 0 {
		if dir[0] < rad[0] {
			rad = rad[1:]
			dir[0] = senateSize
			dir = append(dir, dir[0])
			dir = dir[1:]
			senateSize++
		} else {
			dir = dir[1:]
			rad[0] = senateSize
			rad = append(rad, rad[0])
			rad = rad[1:]
			senateSize++
		}
	}

	if len(rad) > 0 {
		return "Radiant"
	} else {
		return "Dire"
	}
}
