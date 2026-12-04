package dsa.stack;

import org.junit.jupiter.api.Tag;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.MethodSource;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.stream.Stream;

import static org.junit.jupiter.api.Assertions.assertEquals;

class MinStackTest {

	/**
	 * One table row: ops, their args, and expected return values (null for void
	 * ops).
	 */
	record Case(String name, String[] ops, int[][] args, Integer[] expected) {
		@Override
		public String toString() {
			return name;
		}
	}

	// ---------- run cases ----------

	static Stream<Case> runCases() {
		return Stream.of(
				new Case("classic example",
						new String[] { "push", "push", "push", "getMin", "pop", "top", "getMin" },
						new int[][] { { -2 }, { 0 }, { -3 }, {}, {}, {}, {} },
						new Integer[] { null, null, null, -3, null, 0, -2 }),

				new Case("single element",
						new String[] { "push", "top", "getMin" },
						new int[][] { { 5 }, {}, {} },
						new Integer[] { null, 5, 5 }),

				new Case("push smaller updates min",
						new String[] { "push", "push", "getMin", "pop", "getMin" },
						new int[][] { { 1 }, { 0 }, {}, {}, {} },
						new Integer[] { null, null, 0, null, 1 }),

				new Case("push larger leaves min alone",
						new String[] { "push", "push", "top", "getMin" },
						new int[][] { { 0 }, { 1 }, {}, {} },
						new Integer[] { null, null, 1, 0 }));
	}

	// ---------- submit cases ----------

	static Stream<Case> submitCases() {
		return Stream.of(
				// Catches the strict-`<` bug: pushing duplicate mins must not collapse
				new Case("duplicate minimums",
						new String[] { "push", "push", "getMin", "pop", "getMin" },
						new int[][] { { 2 }, { 2 }, {}, {}, {} },
						new Integer[] { null, null, 2, null, 2 }),

				new Case("three duplicate mins, pop two",
						new String[] { "push", "push", "push", "getMin", "pop", "getMin", "pop", "getMin" },
						new int[][] { { 0 }, { 0 }, { 0 }, {}, {}, {}, {}, {} },
						new Integer[] { null, null, null, 0, null, 0, null, 0 }),

				new Case("empty out then reuse",
						new String[] { "push", "pop", "push", "top", "getMin" },
						new int[][] { { 1 }, {}, { 2 }, {}, {} },
						new Integer[] { null, null, null, 2, 2 }),

				new Case("interleaved push/pop with top checks",
						new String[] { "push", "push", "push", "pop", "top", "getMin", "pop", "getMin" },
						new int[][] { { 5 }, { 3 }, { 7 }, {}, {}, {}, {}, {} },
						new Integer[] { null, null, null, null, 3, 3, null, 5 }),

				new Case("negative values",
						new String[] { "push", "push", "getMin", "push", "getMin", "pop", "getMin" },
						new int[][] { { -2 }, { -1 }, {}, { -3 }, {}, {}, {} },
						new Integer[] { null, null, -2, null, -3, null, -2 }),

				new Case("two duplicate mins, pop one at a time",
						new String[] { "push", "push", "push", "push", "getMin", "pop", "getMin", "pop", "pop", "getMin" },
						new int[][] { { 4 }, { 2 }, { 4 }, { 2 }, {}, {}, {}, {}, {}, {} },
						new Integer[] { null, null, null, null, 2, null, 2, null, null, 4 }),

				new Case("monotonically increasing, min never changes",
						new String[] { "push", "push", "push", "getMin", "pop", "getMin", "pop", "getMin" },
						new int[][] { { 1 }, { 2 }, { 3 }, {}, {}, {}, {}, {} },
						new Integer[] { null, null, null, 1, null, 1, null, 1 }));
	}

	// ---------- runners ----------

	@ParameterizedTest(name = "{0}")
	@MethodSource("runCases")
	void testRunCases(Case c) {
		assertCase(c);
	}

	@ParameterizedTest(name = "{0}")
	@MethodSource("submitCases")
	@Tag("submit")
	void testSubmitCases(Case c) {
		assertCase(c);
	}

	private static void assertCase(Case c) {
		MinStack ms = new MinStack();
		List<Integer> results = new ArrayList<>(c.ops().length);

		for (int i = 0; i < c.ops().length; i++) {
			int[] arg = c.args()[i];
			switch (c.ops()[i]) {
				case "push" -> {
					ms.push(arg[0]);
					results.add(null);
				}
				case "pop" -> {
					ms.pop();
					results.add(null);
				}
				case "top" -> results.add(ms.top());
				case "getMin" -> results.add(ms.getMin());
				default -> throw new IllegalArgumentException("unknown op: " + c.ops()[i]);
			}
		}

		assertEquals(Arrays.asList(c.expected()), results, c.name());
	}
}
