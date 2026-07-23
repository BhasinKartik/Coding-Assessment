# Coding-Assessment
longestValidParentheses

# Longest Valid Parentheses — Stack-Based Approach

## Problem

Given a string containing only `'('` and `')'`, find the length of the longest
substring that forms valid (well-formed) parentheses.

```
Input:  "(()"       Output: 2      // "()"
Input:  ")()())"    Output: 4      // "()()"
Input:  ""          Output: 0
```

## Core Idea

Use a stack to store **indices**, not characters. The stack always keeps
track of the index of the last unmatched `'('`, or the index of the last
character that "broke" a valid sequence (an unmatched `')'`).

Whenever a `')'` successfully matches an `'('`, the top of the stack (after
popping) tells us the index just *before* the current valid substring
started — so the length is simply `i - stack.top()`.

## Step-by-Step Intuition

1. **Push a base marker `-1` onto the stack first.**
   This acts as a "wall" so that if the very first characters form a valid
   sequence (like `"()"`), we still have something to subtract from.

2. **Scan the string left to right, one character at a time.**

3. **If the character is `'('`:**
   Push its **index** onto the stack. We don't know yet if it will be
   matched, so we just remember where it is.

4. **If the character is `')'`:**
   - **Pop** the stack. This attempts to match the current `')'` with
     whatever is on top (either an unmatched `'('` or the base marker).
   - **Check if the stack is now empty:**
     - **Empty →** This `')'` had nothing valid to match against. It breaks
       any potential sequence. Push the **current index** as the new base
       marker (a fresh "wall" for future substrings).
     - **Not empty →** We found a valid match! The top of the stack now
       points to the index right before the current valid run began.
       Compute `length = i - stack.top()` and update the maximum if it's
       larger.

5. **Repeat until the string is exhausted.**

6. **Return the maximum length found.**

## Why This Works

- The stack always holds the indices that **cannot** be part of the current
  valid sequence — either unmatched `'('`s waiting to be closed, or
  unmatched `')'`s that reset the "starting point."
- Popping and checking `i - stack.top()` effectively measures the distance
  from the last "broken point" to the current position, which is exactly
  the length of the longest valid run ending at `i`.

## Dry Run: `")()())"`

| i | char | stack before | action                          | stack after | maxLen |
|---|------|--------------|----------------------------------|-------------|--------|
| 0 | `)`  | [-1]         | pop → empty → push 0             | [0]         | 0      |
| 1 | `(`  | [0]          | push 1                           | [0, 1]      | 0      |
| 2 | `)`  | [0, 1]       | pop → [0] → len = 2 - 0 = 2       | [0]         | 2      |
| 3 | `(`  | [0]          | push 3                           | [0, 3]      | 2      |
| 4 | `)`  | [0, 3]       | pop → [0] → len = 4 - 0 = 4       | [0]         | 4      |
| 5 | `)`  | [0]          | pop → empty → push 5             | [5]         | 4      |

**Result: 4** (the substring `"()()"` at indices 1–4)

## Complexity

- **Time:** O(n) — each index is pushed and popped at most once.
- **Space:** O(n) — worst case, the stack holds every index (e.g., `"((((("`).

## C++ Code

```cpp
#include <string>
#include <stack>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> st;
        st.push(-1); // base marker
        int maxLen = 0;

        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') {
                st.push(i);
            } else {
                st.pop();
                if (st.empty()) {
                    st.push(i); // new base marker
                } else {
                    maxLen = max(maxLen, i - st.top());
                }
            }
        }
        return maxLen;
    }
};
```
