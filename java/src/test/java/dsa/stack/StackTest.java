package dsa.stack;

import static org.junit.jupiter.api.Assertions.*;

import java.util.concurrent.CountDownLatch;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicReference;

import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.RepeatedTest;
import org.junit.jupiter.api.Test;

public class StackTest {
	/**
	 * InnerStackTest
	 */
	record User(String name, int id) {
	}

	@Test
	@DisplayName("test stack accepts generics")
	void testBasicPushAndPop() {
		Stack<Integer> intStack = new Stack<>();
		intStack.push(10);
		intStack.push(20);

		assertEquals(20, intStack.pop());
		assertEquals(10, intStack.pop());
		assertEquals(0, intStack.size());
		assertTrue(intStack.isEmpty());

		Stack<User> userStack = new Stack<>();

		User saul = new User("Saul", 1);
		userStack.push(saul);
		assertEquals(saul, userStack.pop());
		assertEquals(0, userStack.size());
		assertTrue(userStack.isEmpty());
	}

	private static final int THREADS = 8;
	private static final int PUSHES_PER_THREAD = 10000;

	@Test
	@RepeatedTest(50)
	void concurrentPushesAreNotLost() {
		Stack<Integer> stack = new Stack<>();

		CountDownLatch startGate = new CountDownLatch(1);
		CountDownLatch doneGate = new CountDownLatch(THREADS);
		AtomicReference<Throwable> firstError = new AtomicReference<>();

		ExecutorService pool = Executors.newFixedThreadPool(THREADS);

		for (int t = 0; t < THREADS; ++t) {
			final int threadID = t;
			pool.submit(() -> {
				try {
					startGate.await();

					for (int i = 0; i < PUSHES_PER_THREAD; ++i) {
						stack.push(threadID * PUSHES_PER_THREAD + i);
					}

				} catch (Throwable e) {
					firstError.compareAndSet(null, e);

				} finally {
					doneGate.countDown();
				}
			});
		}

		try {
			startGate.countDown();
			assertTrue(doneGate.await(30, TimeUnit.SECONDS), "workers did not finish, possible deadlock");

		} catch (InterruptedException e) {
			Thread.currentThread().interrupt();
			fail("Test interrupted while waiting for workers", e);
		} finally {
			pool.shutdown();
		}

		Throwable err = firstError.get();
		if (err != null) {
			err.printStackTrace();
			fail("worker thread threw: " + err);
		}

		int expected = THREADS * PUSHES_PER_THREAD;
		assertEquals(expected, stack.size(), "lost updates - push isn't atomic");
	}
}
