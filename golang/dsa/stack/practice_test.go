package stack

import "testing"


func TestIsValid(t *testing.T) {
	testCases := []struct {
		name string
		input string
		expected bool
	} {
		{
			name: "in valid case should be false",
			input: "([)]",
			expected: false,
		},
		{
			name: "basic true case",
			input: "()[]{}",
			expected: true,
		},
		{
			name: "single incomplete char",
			input: "]",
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
