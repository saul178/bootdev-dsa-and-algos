package queue

import "sync"

// TODO: implement a queue ring buffer, generic and add thread safety
type queue[T any] struct {
	ring     []T
	capacity int
	head     int // index of the first item in line
	tail     int // index keeping track of the last item in line
	len      int // keep count of the len so that we compare to the capacity
	mu       sync.Mutex
	// (head + 1) % len(ring) <- adjust the head pointer when dequeuing
	// (tail + 1) % len(ring) <- adjust the tail pointer when enqueuing
}

func NewQueue[T any](initialCapacity int) *queue[T] {
	return &queue[T]{
		ring:     make([]T, initialCapacity),
		capacity: initialCapacity,
		head:     0,
		len:      0,
	}
}

func (q *queue[T]) enqueue(item T) {}

func (q *queue[T]) dequeue() T {}

func (q *queue[T]) peek() T {}

func (q *queue[T]) size() int {}
