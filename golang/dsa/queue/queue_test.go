package queue

import (
	"errors"
	"reflect"
	"sync"
	"sync/atomic"
	"testing"
)

type op int

const (
	ENQUEUE op = iota
	DEQUEUE
	FRONT
	REAR
	SIZE
	SNAPSHOT
)

type testQueue[T any] struct {
	name        string
	capacity    int
	overwrite   bool
	operations  []op
	args        [][]T
	expectedOps []any
}

type retVal[T any] struct {
	val T
	ok  bool
}

func snapshot[T any](q *queue[T]) []T {
	out := make([]T, 0, q.len)
	for i := 0; i < q.len; i++ {
		out = append(out, q.ring[(q.head+i)%q.capacity])
	}
	return out
}

func runOps[T any](q *queue[T], operations []op, args [][]T) []any {
	got := make([]any, 0, len(operations))
	for i := range operations {
		switch operations[i] {
		case ENQUEUE:
			got = append(got, q.enqueue(args[i][0]))
		case DEQUEUE:
			v, ok := q.dequeue()
			got = append(got, retVal[T]{v, ok})
		case FRONT:
			v, ok := q.getFront()
			got = append(got, retVal[T]{v, ok})
		case REAR:
			v, ok := q.getRear()
			got = append(got, retVal[T]{v, ok})
		case SIZE:
			v := q.size()
			got = append(got, v)
		case SNAPSHOT:
			got = append(got, snapshot(q))
		}
	}

	return got
}

func runCase[T any](t *testing.T, tq []testQueue[T]) {
	t.Helper()
	for _, tt := range tq {
		t.Run(tt.name, func(t *testing.T) {
			q, err := NewQueue[T](tt.capacity, tt.overwrite)
			got := runOps(q, tt.operations, tt.args)

			if err != nil {
				t.Fatalf("failed to create new queue, %v", err)
			}

			if !reflect.DeepEqual(got, tt.expectedOps) {
				t.Errorf("\noperations were not equal\ngot:\t%v\nwanted: %v\ntail is @idx = %d, and head is @idx = %d", got, tt.expectedOps, q.tail, q.head)
			}
		})

	}
}

func TestQueueBehavior(t *testing.T) {
	runCase(t, []testQueue[int]{
		{
			name:       "reject overwrite and fills to capacity",
			capacity:   2,
			overwrite:  false,
			operations: []op{ENQUEUE, ENQUEUE, SIZE, SNAPSHOT, ENQUEUE, SIZE, SNAPSHOT},
			args:       [][]int{{1}, {2}, {}, {}, {3}, {}, {}},
			expectedOps: []any{
				true, true, 2, []int{1, 2},
				false,
				2, []int{1, 2},
			},
		},
		{
			name:        "accepts overwrite data with new data and wraps around",
			capacity:    3,
			overwrite:   true,
			operations:  []op{ENQUEUE, ENQUEUE, ENQUEUE, SIZE, SNAPSHOT, ENQUEUE, ENQUEUE, SIZE, SNAPSHOT},
			args:        [][]int{{10}, {2}, {8}, {}, {}, {67}, {69}, {}, {}},
			expectedOps: []any{true, true, true, 3, []int{10, 2, 8}, true, true, 3, []int{8, 67, 69}},
		},
		{
			name:      "enqueues and dequeues",
			capacity:  4,
			overwrite: false,
			operations: []op{
				ENQUEUE, ENQUEUE, ENQUEUE, ENQUEUE, SIZE, SNAPSHOT, DEQUEUE, DEQUEUE, SIZE, SNAPSHOT,
				DEQUEUE, DEQUEUE, SIZE, SNAPSHOT,
			},
			args: [][]int{{320}, {69}, {420}, {3}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}},
			expectedOps: []any{
				true, true, true, true, 4, []int{320, 69, 420, 3}, retVal[int]{320, true},
				retVal[int]{69, true}, 2, []int{420, 3}, retVal[int]{420, true},
				retVal[int]{3, true}, 0, []int{},
			},
		},
		{
			name:       "dequeu and peek on empty returns false",
			capacity:   2,
			overwrite:  false,
			operations: []op{SIZE, DEQUEUE, FRONT, ENQUEUE, SIZE, DEQUEUE, FRONT},
			args:       [][]int{{}, {}, {}, {2}, {}, {}, {}},
			expectedOps: []any{
				0, retVal[int]{0, false}, retVal[int]{0, false}, true, 1,
				retVal[int]{2, true}, retVal[int]{0, false},
			},
		},
		{
			name:       "peek doesnt mutate value",
			capacity:   3,
			overwrite:  false,
			operations: []op{ENQUEUE, ENQUEUE, FRONT, ENQUEUE, FRONT, DEQUEUE, FRONT},
			args:       [][]int{{2}, {3}, {}, {20}, {}, {}, {}},
			expectedOps: []any{
				true, true, retVal[int]{2, true}, true, retVal[int]{2, true}, retVal[int]{2, true},
				retVal[int]{3, true},
			},
		},
	})

	runCase(t, []testQueue[string]{
		{
			name:      "fifo operations hold true",
			capacity:  4,
			overwrite: false,
			operations: []op{
				ENQUEUE, ENQUEUE, SNAPSHOT, ENQUEUE, SIZE, SNAPSHOT, FRONT, DEQUEUE, DEQUEUE, SIZE, SNAPSHOT,
				FRONT, ENQUEUE, DEQUEUE,
				SIZE, FRONT, SNAPSHOT,
			},
			args: [][]string{
				{"Hello"}, {", world"}, {}, {"!"},
				{}, {}, {}, {}, {}, {}, {}, {},
				{"Saul"},
				{}, {}, {}, {},
			},
			expectedOps: []any{
				true, true, []string{"Hello", ", world"}, true,
				3, []string{"Hello", ", world", "!"}, retVal[string]{"Hello", true},
				retVal[string]{"Hello", true}, retVal[string]{", world", true}, 1, []string{"!"},
				retVal[string]{"!", true}, true, retVal[string]{"!", true}, 1, retVal[string]{"Saul", true},
				[]string{"Saul"},
			},
		},
	})
}

func TestNewQueue(t *testing.T) {
	invalidCaps := []int{0, -1, -100}
	for _, ic := range invalidCaps {
		_, err := NewQueue[int](ic, false)

		if err == nil {
			t.Errorf("NewQueue(%d, false), should have errored", ic)
		}

		if !errors.Is(err, ErrCapacityMustBeGreaterThanZero) {
			t.Fatalf("unexpected error happened: %v", err)

		}
	}
}

func TestConcurrentEnqueue(t *testing.T) {
	cap := 64
	q, err := NewQueue[int](cap, true)
	if err != nil {
		t.Fatalf("NewQueue(), failed: %v", err)
	}

	const goroutines, perG = 4, 10000
	done := make(chan struct{})
	for range goroutines {
		go func() {
			for i := range perG {
				q.enqueue(i)
			}
			done <- struct{}{}

		}()
	}

	for range goroutines {
		<-done
	}

	if got := q.size(); got > 64 {
		t.Fatalf("size = %d exceeds capacity %d", q.size(), cap)
	}

	for q.size() > 0 {
		q.dequeue()
	}

	if q.size() != 0 {
		t.Errorf("size = %d, should be empty", q.size())
	}
}

func TestQueueConcurrent(t *testing.T) {
	const capacity = 128
	q, err := NewQueue[int](capacity, false) // reject mode — no evictions
	if err != nil {
		t.Fatalf("NewQueue: %v", err)
	}

	const goroutines, opsPerG = 20, 2000

	var enqueues, dequeues, emptyDequeues, fullEnqueues atomic.Int64
	var wg sync.WaitGroup
	start := make(chan struct{})

	for g := range goroutines {
		wg.Add(1)
		go func(g int) {
			defer wg.Done()
			<-start
			for i := range opsPerG {
				switch (g + i) % 5 {
				case 0:
					if q.enqueue(i) {
						enqueues.Add(1)
					} else {
						fullEnqueues.Add(1)
					}
				case 1:
					if _, ok := q.dequeue(); ok {
						dequeues.Add(1)
					} else {
						emptyDequeues.Add(1)
					}
				case 2:
					q.getFront()
				case 3:
					q.size()

				case 4:
					q.getRear()
				}
			}
		}(g)
	}

	close(start)
	wg.Wait()

	got := q.size()
	want := int(enqueues.Load() - dequeues.Load())
	if got != want {
		t.Fatalf("size() = %d, want enqueues - dequeues = %d "+
			"(enq=%d, deq=%d, full=%d, empty=%d)",
			got, want,
			enqueues.Load(), dequeues.Load(),
			fullEnqueues.Load(), emptyDequeues.Load())
	}
	if got < 0 || got > capacity {
		t.Fatalf("size() = %d out of bounds [0, %d]", got, capacity)
	}
}
