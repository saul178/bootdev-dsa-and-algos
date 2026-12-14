package queue

import "testing"

func TestPing(t *testing.T) {
	testCases := []struct {
		name     string
		requests []int
		expected int
	}{
		{
			name:     "test case 1",
			requests: []int{1, 100, 3001, 3002},
			expected: 3,
		},
		{
			name:     "test case 2",
			requests: []int{642, 1849, 4921, 5936, 5957},
			expected: 3,
		},
	}

	for _, tt := range testCases {
		t.Run(tt.name, func(t *testing.T) {
			rc := Constructor()
			got := 0
			for i := range tt.requests {
				got = rc.Ping(tt.requests[i])
			}
			if got != tt.expected {
				t.Errorf("%s: failed got %v, wanted %v", tt.name, got, tt.expected)
			}
		})
	}
}
