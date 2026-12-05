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
import time
from typing import Any, List


class MinStack:
    def __init__(self):
        self.stack: list[Any] = []
        self.min_stack: list[Any] = (
            []
        )  # store the index where the most reason minimum value is at

    def push(self, val: int) -> None:
        if len(self.stack) < 1:
            self.stack.append(val)
            self.min_stack.append(val)  # first value will be min
            return None
        if val <= self.min_stack[-1]:
            self.min_stack.append(val)

        self.stack.append(val)
        return None

    def pop(self) -> None:
        if len(self.stack) == 0:
            return None
        popped = self.stack[-1]

        if popped == self.min_stack[-1]:
            del self.min_stack[-1]
        del self.stack[-1]

    def top(self) -> int:
        return self.stack[-1]

    def getMin(self) -> int:
        return self.min_stack[-1]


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

    def evalRPN(self, tokens: List[str]) -> int:
        s = Stack()

        for t in tokens:
            if t == "+":
                s.push(s.pop() + s.pop())
            elif t == "-":
                b = s.pop()
                a = s.pop()
                s.push(a - b)
            elif t == "*":
                s.push(s.pop() * s.pop())
            elif t == "/":
                b = s.pop()
                a = s.pop()
                s.push(b / a)
            else:
                s.push(int(t))
        return s.pop()

    def dailyTemperatures(self, temparatures: List[int]) -> List[int]:
        result = [0] * len(temparatures)
        stack = []

        for i, t in enumerate(temparatures):
            while stack and temparatures[stack[-1]] < t:
                j = stack.pop()
                result[j] = i - j
            stack.append(i)
        return result

    def carFleet(self, target: int, position: List[int], speed: List[int]) -> int:
        pairs = [[p, s] for p, s in zip(position, speed)]
        stack = []

        for p, s in sorted(pairs)[::-1]:
            stack.append((target - p) / s)
            if len(stack) > 1 and stack[-1] <= stack[-2]:
                stack.pop()

        return len(stack)
