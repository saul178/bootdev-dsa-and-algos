// i dont know how to make stuff generic in C lol
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
bool is_valid(char *s) {
  size_t s_len = strlen(s);
  char *char_stack = malloc(sizeof(s_len));
  if (!char_stack) {
    return false;
  }

  int top = -1;
  bool ok = true;
  for (size_t i = 0; i < s_len; ++i) {
    char c = s[i];
    if (c == '(' || c == '{' || c == '[') {
      char_stack[++top] = c;
    }

    if (top < 0) {
      return false;
    }

    if ((c == ')' && char_stack[top] == '(') ||
        (c == '}' && char_stack[top] == '{') ||
        (c == ']' && char_stack[top] == '[')) {
      top--;
    }
  }

  free(char_stack);
  return top < 0;
}
