package stack

import (
	"strconv"
)

func dailyTemperatures(temperatures []int) []int {
	result := make([]int, len(temperatures))
	stack := NewStack[int]()

	for i, t := range temperatures {
		for index, _ := stack.Pop(); !stack.IsEmpty() && temperatures[index] < t; {
			j, _ := stack.Pop()
			result[j] = i - j
		}
		stack.Push(i)
	}
	return result
}

func isValid(s string) bool {
	stack := NewStack[rune]()

	for _, ch := range s {
		switch ch {
		case '(', '{', '[':
			stack.Push(ch)
		case ')':
			if val, err := stack.Pop(); err != nil || val != '(' {
				return false
			}
		case '}':
			if val, err := stack.Pop(); err != nil || val != '{' {
				return false
			}
		case ']':
			if val, err := stack.Pop(); err != nil || val != '[' {
				return false
			}
		}
	}
	return stack.IsEmpty()
}

func evalRPN(tokens []string) int {
	s := NewStack[int]()

	for _, t := range tokens {
		switch t {
		case "+":
			b, _ := s.Pop()
			a, _ := s.Pop()
			s.Push(a + b)
		case "-":
			b, _ := s.Pop()
			a, _ := s.Pop()
			s.Push(a - b)
		case "*":
			b, _ := s.Pop()
			a, _ := s.Pop()
			s.Push(a * b)
		case "/":
			b, _ := s.Pop()
			a, _ := s.Pop()
			s.Push(a / b)
		default:
			num, _ := strconv.Atoi(t)
			s.Push(num)
		}
	}

	res, _ := s.Pop()
	return res

}

type MinStack struct {
	stack    []int
	minStack []int
}

func NewMinStack() *MinStack {
	return &MinStack{
		stack:    []int{},
		minStack: []int{},
	}
}

func (ms *MinStack) Push(value int) {
	ms.stack = append(ms.stack, value)
	if len(ms.minStack) == 0 || value <= ms.minStack[len(ms.minStack)-1] {
		ms.minStack = append(ms.minStack, value)
	}
}

func (ms *MinStack) Pop() {
	popStack := ms.stack[len(ms.stack)-1]
	popMinStack := ms.minStack[len(ms.minStack)-1]
	ms.stack = ms.stack[:len(ms.stack)-1]
	if popStack == popMinStack {
		ms.minStack = ms.minStack[:len(ms.minStack)-1]
	}

}

func (ms *MinStack) Top() int {
	return ms.stack[len(ms.stack)-1]
}

func (ms *MinStack) GetMin() int {
	return ms.minStack[len(ms.minStack)-1]
}

func dailyTemperatures(temperatures []int) []int {
	result := make([]int, len(temperatures))
	stack := NewStack[int]()

	for i, t := range temperatures {
		idx, _ := stack.Peek()
		for !stack.IsEmpty() && temperatures[idx] > t {
			j, _ := stack.Pop()
			result[j] = i - j
		}
		stack.Push(i)
	}

	return result
}
