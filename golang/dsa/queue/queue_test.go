package queue

import (
	"reflect"
	"testing"
)

type op int

const (
	ENQUEUE op = iota
	DEQUEUE
	PEEK
	SIZE
	SNAPSHOT
)

type testQueue[T any] struct {
	name        string
	capacity    int
	operations  []op
	args        [][]T
	expectedOps []any
	wantQueue   []T
	overwrite   bool
}

func snapshot[T any](q *queue[T]) []T {
	out := make([]T, 0, q.len)
	for i := 0; i < q.len; i++ {
		out = append(out, q.ring[(q.head+i)%len(q.ring)])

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
			v := q.dequeue()
			got = append(got, v)
		case PEEK:
			v := q.peek()
			got = append(got, v)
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

		q, err := NewQueue[T](tt.capacity, tt.overwrite)
		got := runOps(q, tt.operations, tt.args)

		if err != nil {
			t.Fatalf("failed to create new queue, %v", err)
		}

		if !reflect.DeepEqual(got, tt.expectedOps) {
			t.Errorf("operations were not equal: got %v, wanted, %v", got, tt.expectedOps)
		}

	}
}

func TestQueueBehavior(t *testing.T) {
	runCase(t, []testQueue[int]{
		{
			name:       "reject: fills to capacity",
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
	})
}
