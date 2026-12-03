package stack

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
