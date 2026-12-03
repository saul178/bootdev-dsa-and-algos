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
