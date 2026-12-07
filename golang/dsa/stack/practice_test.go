package stack

import (
	"reflect"
	"slices"
	"testing"
)

func TestIsValid(t *testing.T) {
	testCases := []struct {
		name     string
		input    string
		expected bool
	}{
		{
			name:     "in valid case should be false",
			input:    "([)]",
			expected: false,
		},
		{
			name:     "basic true case",
			input:    "()[]{}",
			expected: true,
		},
		{
			name:     "single incomplete char",
			input:    "]",
			expected: false,
		},
	}

	for _, tt := range testCases {
		t.Run(tt.name, func(t *testing.T) {
			got := isValid(tt.input)
			if got != tt.expected {
				t.Errorf("wanted %v, got instead %v", tt.expected, got)
			}
		})

	}
}

type minStackCase struct {
	name string
	ops  []string
	args [][]int
	want []any // nil for void ops (Push/Pop), int for Top/GetMin
}

func runOps(ms *MinStack, ops []string, args [][]int) []any {
	got := make([]any, 0, len(ops))
	for i, op := range ops {
		var res any
		switch op {
		case "push":
			ms.Push(args[i][0])
		case "pop":
			ms.Pop()
		case "top":
			res = ms.Top()
		case "getMin":
			res = ms.GetMin()
		}
		got = append(got, res)
	}
	return got
}

func TestMinStack(t *testing.T) {
	runCases := []minStackCase{
		{
			name: "classic example",
			ops:  []string{"push", "push", "push", "getMin", "pop", "top", "getMin"},
			args: [][]int{{-2}, {0}, {-3}, {}, {}, {}, {}},
			want: []any{nil, nil, nil, -3, nil, 0, -2},
		},
		{
			name: "single element",
			ops:  []string{"push", "top", "getMin"},
			args: [][]int{{5}, {}, {}},
			want: []any{nil, 5, 5},
		},
		{
			name: "push smaller updates min",
			ops:  []string{"push", "push", "getMin", "pop", "getMin"},
			args: [][]int{{1}, {0}, {}, {}, {}},
			want: []any{nil, nil, 0, nil, 1},
		},
		{
			name: "push larger leaves min alone",
			ops:  []string{"push", "push", "top", "getMin"},
			args: [][]int{{0}, {1}, {}, {}},
			want: []any{nil, nil, 1, 0},
		},
	}

	submitCases := []minStackCase{
		{
			// Catches the strict `<` bug: pushing duplicate mins must not collapse
			name: "duplicate minimums",
			ops:  []string{"push", "push", "getMin", "pop", "getMin"},
			args: [][]int{{2}, {2}, {}, {}, {}},
			want: []any{nil, nil, 2, nil, 2},
		},
		{
			name: "three duplicate mins, pop two",
			ops:  []string{"push", "push", "push", "getMin", "pop", "getMin", "pop", "getMin"},
			args: [][]int{{0}, {0}, {0}, {}, {}, {}, {}, {}},
			want: []any{nil, nil, nil, 0, nil, 0, nil, 0},
		},
		{
			name: "empty out then reuse",
			ops:  []string{"push", "pop", "push", "top", "getMin"},
			args: [][]int{{1}, {}, {2}, {}, {}},
			want: []any{nil, nil, nil, 2, 2},
		},
		{
			name: "interleaved push/pop with top checks",
			ops:  []string{"push", "push", "push", "pop", "top", "getMin", "pop", "getMin"},
			args: [][]int{{5}, {3}, {7}, {}, {}, {}, {}, {}},
			want: []any{nil, nil, nil, nil, 3, 3, nil, 5},
		},
		{
			name: "negative values",
			ops:  []string{"push", "push", "getMin", "push", "getMin", "pop", "getMin"},
			args: [][]int{{-2}, {-1}, {}, {-3}, {}, {}, {}},
			want: []any{nil, nil, -2, nil, -3, nil, -2},
		},
		{
			name: "two duplicate mins, pop one at a time",
			ops:  []string{"push", "push", "push", "push", "getMin", "pop", "getMin", "pop", "pop", "getMin"},
			args: [][]int{{4}, {2}, {4}, {2}, {}, {}, {}, {}, {}, {}},
			want: []any{nil, nil, nil, nil, 2, nil, 2, nil, nil, 4},
		},
		{
			name: "monotonically increasing, min never changes",
			ops:  []string{"push", "push", "push", "getMin", "pop", "getMin", "pop", "getMin"},
			args: [][]int{{1}, {2}, {3}, {}, {}, {}, {}, {}},
			want: []any{nil, nil, nil, 1, nil, 1, nil, 1},
		},
	}

	// Build a fresh slice so we don't alias runCases' backing array.
	all := append(append([]minStackCase{}, runCases...), submitCases...)

	for _, tc := range all {
		t.Run(tc.name, func(t *testing.T) {
			ms := NewMinStack()
			got := runOps(ms, tc.ops, tc.args)
			if !reflect.DeepEqual(got, tc.want) {
				t.Fatalf("ops    = %v\nargs   = %v\nwant   = %v\ngot    = %v",
					tc.ops, tc.args, tc.want, got)
			}
		})
	}
}

func TestEvalRPN(t *testing.T) {
	testCase := []struct {
		name     string
		input    []string
		expected int
	}{
		{
			name:     "normal RPN ops",
			input:    []string{"1", "2", "+", "3", "*", "4", "-"},
			expected: 5,
		},
		{
			name:     "division ops",
			input:    []string{"4", "13", "5", "/", "+"},
			expected: 6,
		},
	}

	for _, tt := range testCase {
		t.Run(tt.name, func(t *testing.T) {
			got := evalRPN(tt.input)

			if got != tt.expected {
				t.Errorf("%s: got %v, wanted %v", tt.name, got, tt.expected)
			}
		})
	}
}

func TestDailyTemperatures(t *testing.T) {
	testCases := []struct {
		name     string
		input    []int
		expected []int
	}{
		{
			name:     "simple case",
			input:    []int{30, 38, 30, 36, 35, 40, 28},
			expected: []int{1, 4, 1, 2, 1, 0, 0},
		},
		{
			name:     "all zero's",
			input:    []int{22, 21, 20},
			expected: []int{0, 0, 0},
		},
	}

	for _, tt := range testCases {
		t.Run(tt.name, func(t *testing.T) {
			got := dailyTemperatures(tt.input)

			if !slices.Equal(got, tt.expected) {
				t.Errorf("%s FAILED: got %v, wanted %v", tt.name, got, tt.expected)
			}
		})
	}
}
