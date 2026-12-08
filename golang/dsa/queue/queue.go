package queue

import (
	"errors"
	"sync"
)

// TODO: implement a queue ring buffer, generic and add thread safety
var ErrCapacityMustBeGreaterThanZero error = errors.New("capacity must be > 0")

type queue[T any] struct {
	ring      []T
	capacity  int
	head      int // index of the first item in line
	tail      int // index keeping track of the last item in line
	len       int // keep count of the len so that we compare to the capacity
	overwrite bool
	mu        sync.Mutex
	// (head + 1) % len(ring) <- adjust the head pointer when dequeuing
	// (tail + 1) % len(ring) <- adjust the tail pointer when enqueuing
}

func NewQueue[T any](initialCapacity int, overwrite bool) (*queue[T], error) {
	if initialCapacity <= 0 {
		return nil, ErrCapacityMustBeGreaterThanZero
	}

	return &queue[T]{
		ring:      make([]T, initialCapacity),
		capacity:  initialCapacity,
		head:      0,
		tail:      0,
		len:       0,
		overwrite: overwrite,
	}, nil
}

func (q *queue[T]) enqueue(item T) bool {
	q.mu.Lock()
	defer q.mu.Unlock()

	if q.len == q.capacity {
		if !q.overwrite {
			return false
		}

		q.head = (q.head + 1) % q.capacity
		q.len--
	}

	q.ring[q.tail] = item
	q.tail = (q.tail + 1) % q.capacity
	q.len++
	return true

}

func (q *queue[T]) dequeue() T {
	var zero T
	return zero
}

func (q *queue[T]) peek() T {
	var zero T
	return zero
}

func (q *queue[T]) size() int {
	q.mu.Lock()
	defer q.mu.Unlock()
	return q.len
}
