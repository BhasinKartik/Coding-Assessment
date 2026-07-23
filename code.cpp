#include <iostream>
#include <string>
#include <stack>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> st;
        st.push(-1); // base index
        int maxLen = 0;

        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') {
                st.push(i);
            } else { // s[i] == ')'
                st.pop();
                if (st.empty()) {
                    // no matching base, reset base to current index
                    st.push(i);
                } else {
                    maxLen = max(maxLen, i - st.top());
                }
            }
        }
        return maxLen;
    }
};

int main() {
    Solution sol;

    cout << sol.longestValidParentheses("(()") << endl;      // 2
    cout << sol.longestValidParentheses(")()())") << endl;    // 4
    cout << sol.longestValidParentheses("") << endl;          // 0
    cout << sol.longestValidParentheses("()(())") << endl;    // 6
    cout << sol.longestValidParentheses(")(") << endl;        // 0

    return 0;
}