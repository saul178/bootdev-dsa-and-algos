import pytest
import practice as p


@pytest.fixture
def problems() -> p.PracticeProblems:
    return p.PracticeProblems()


class TestPractice:
    is_balanced_cases = [
        ("(", False),
        ("(()))", False),
        ("()()", True),
        ("((())())", True),
        ("(()(()", False),
        (")(", False),
        (")()(()", False),
        ("())(()", False),
    ]

    @pytest.mark.parametrize(("input1", "expected_output"), is_balanced_cases)
    def test_is_balanced(self, problems, input1, expected_output):
        assert problems.is_balanced(input1) == expected_output

    is_valid_cases = [
        ("[(])", False),
    ]

    @pytest.mark.parametrize(("input1", "expected"), is_valid_cases)
    def test_is_valid(self, problems, input1, expected):
        assert problems.is_valid(input1) == expected

    min_stack_run_cases = [
        # Classic example
        (
            ["push", "push", "push", "getMin", "pop", "top", "getMin"],
            [[-2], [0], [-3], [], [], [], []],
            [None, None, None, -3, None, 0, -2],
        ),
        # Single element
        (
            ["push", "top", "getMin"],
            [[5], [], []],
            [None, 5, 5],
        ),
        # Push smaller value updates min
        (
            ["push", "push", "getMin", "pop", "getMin"],
            [[1], [0], [], [], []],
            [None, None, 0, None, 1],
        ),
        # Push larger value leaves min alone
        (
            ["push", "push", "top", "getMin"],
            [[0], [1], [], []],
            [None, None, 1, 0],
        ),
    ]

    min_stack_submit_cases = [
        # Duplicate minimums — classic bug: only pushing to mins on strict `<`
        (
            ["push", "push", "getMin", "pop", "getMin"],
            [[2], [2], [], [], []],
            [None, None, 2, None, 2],
        ),
        # Three duplicate mins, pop two, min still 0
        (
            ["push", "push", "push", "getMin", "pop", "getMin", "pop", "getMin"],
            [[0], [0], [0], [], [], [], [], []],
            [None, None, None, 0, None, 0, None, 0],
        ),
        # Empty out, then reuse — tests state reset
        (
            ["push", "pop", "push", "top", "getMin"],
            [[1], [], [2], [], []],
            [None, None, None, 2, 2],
        ),
        # Interleaved push/pop with top checks
        (
            ["push", "push", "push", "pop", "top", "getMin", "pop", "getMin"],
            [[5], [3], [7], [], [], [], [], []],
            [None, None, None, None, 3, 3, None, 5],
        ),
        # Negative values
        (
            ["push", "push", "getMin", "push", "getMin", "pop", "getMin"],
            [[-2], [-1], [], [-3], [], [], []],
            [None, None, -2, None, -3, None, -2],
        ),
        # Two duplicate mins, pop one, min unchanged; pop the other, min becomes 4
        (
            [
                "push",
                "push",
                "push",
                "push",
                "getMin",
                "pop",
                "getMin",
                "pop",
                "pop",
                "getMin",
            ],
            [[4], [2], [4], [2], [], [], [], [], [], []],
            [None, None, None, None, 2, None, 2, None, None, 4],
        ),
        # Monotonically increasing, min never changes as we pop
        (
            ["push", "push", "push", "getMin", "pop", "getMin", "pop", "getMin"],
            [[1], [2], [3], [], [], [], [], []],
            [None, None, None, 1, None, 1, None, 1],
        ),
    ]

    @pytest.mark.parametrize(
        ("ops", "args", "expected"),
        min_stack_run_cases + min_stack_submit_cases,
    )
    def test_min_stack(self, ops, args, expected):
        ms = p.MinStack()
        results = []
        for op, arg in zip(ops, args):
            results.append(getattr(ms, op)(*arg))
        assert results == expected

    evalRPN_case = [
        (["1", "2", "+", "3", "*", "4", "-"], 5),
    ]

    @pytest.mark.parametrize(("input", "expected"), evalRPN_case)
    def test_evalRPN(self, problems, input, expected):
        assert problems.evalRPN(input) == expected

    daily_temps_test_case = [
        ([30, 38, 30, 36, 35, 40, 28], [1, 4, 1, 2, 1, 0, 0]),
        ([22, 21, 20], [0, 0, 0]),
    ]

    @pytest.mark.parametrize(("input", "expected"), daily_temps_test_case)
    def test_daily_temperatures(self, problems, input, expected):
        assert problems.dailyTemperatures(input) == expected
