package dsa.stack;

class MinStack {
	private final int stack[];
	private final int minStack[];
	private int top;

	public MinStack() {
		this.stack = new int[30005];
		this.minStack = new int[30005];
		this.top = -1;
	}

	public void push(int value) {
		top++;
		stack[top] = value;
		if (top == 0 || value < minStack[top - 1]) {
			minStack[top] = value;
		} else {
			minStack[top] = minStack[top - 1];
		}
	}

	public void pop() {
		top--;
	}

	public int top() {
		return stack[top];
	}

	public int getMin() {
		return minStack[top];
	}

}
