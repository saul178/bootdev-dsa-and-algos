"""
NOTE: more practice on stacks
https://neetcode.io/problems/validate-parentheses/question?list=neetcode150 -EASY
https://neetcode.io/problems/minimum-stack/question?list=neetcode150 -> MED
https://neetcode.io/problems/evaluate-reverse-polish-notation/question?list=neetcode150 -> MED
https://neetcode.io/problems/daily-temperatures/question?list=neetcode150 -> MED
https://neetcode.io/problems/car-fleet/question?list=neetcode150 -> MED
https://neetcode.io/problems/largest-rectangle-in-histogram/question?list=neetcode150 -> HARD
"""

from stack import Stack


class PracticeProblems:
    def is_balanced(self, input_str: str) -> bool:
        stack = Stack()

        for s in input_str:
            if s == "(":
                stack.push(s)
            elif s == ")":
                if stack.pop() is None:
                    return False
        return stack.peek() is None

    def is_valid(self, s: str) -> bool:
        stack = Stack()

        for ch in s:
            if ch == "(":
                stack.push(ch)
                continue
            elif ch == "[":
                stack.push(ch)
                continue
            elif ch == "{":
                stack.push(ch)
                continue
            if ch == ")" and stack.size() != 0 and stack.peek() == "(":
                stack.pop()
            elif ch == "}" and stack.size() != 0 and stack.peek() == "{":
                stack.pop()
            elif ch == "]" and stack.size() != 0 and stack.peek() == "[":
                stack.pop()
            else:
                return False
        return stack.size() == 0
