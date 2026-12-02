package dsa.stack;

import java.util.ArrayList;
import java.util.EmptyStackException;
import java.util.List;
import java.util.concurrent.locks.ReentrantLock;

class Stack<T> {
	private final List<T> items;
	private final ReentrantLock mu;

	public Stack() {
		this.items = new ArrayList<>();
		this.mu = new ReentrantLock();
	}


	public boolean isEmpty() {
		mu.lock();
		try {
			return items.isEmpty();

		} finally {
			mu.unlock();
		}
	}

	public int size() {
		mu.lock();
		try {
			return items.size();

		} finally {
			mu.unlock();
		}
	}

	public void push(T item) {
		if (item == null) {
			throw new IllegalArgumentException("Cannot push null onto stack");
		}

		mu.lock();
		try {
			items.add(item);

		} finally {
			mu.unlock();
		}
	}

	public T pop() {
		mu.lock();
		try {
			if (items.isEmpty()) {
				throw new EmptyStackException();
			}

			return items.removeLast();
		} finally {
			mu.unlock();
		}
	}

	public T peek() {
		mu.lock();
		try {
			if (items.isEmpty()) {
				throw new EmptyStackException();
			}
			return items.getLast();

		} finally {
			mu.unlock();
		}
	}
}
