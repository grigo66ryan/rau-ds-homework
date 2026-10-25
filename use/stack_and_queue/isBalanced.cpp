#include <iostream>
#include <stack>
#include <cstring>
#include <cassert>
bool isBalanced(const std::string& line) {
    std::stack<char> s;
    for (int i = 0; i < line.size(); i++) {
        if (line[i] == '{' || line[i] == '[' || line[i] == '(') {
            s.push(line[i]);
        }
        if (line[i] == '}' || line[i] == ']' || line[i] == ')') {
            if (s.empty()) return false;
            if (line[i] == '}' && s.top() == '{' ||
                line[i] == ']' && s.top() == '[' ||
                line[i] == ')' && s.top() == '(') {
                s.pop();
            }
            else return false;
        }
    }
    return s.empty();
}

int main()
{
    std::cout << isBalanced("({[]})") << std::endl;
    std::cout << isBalanced("([)]") << std::endl;
    std::cout << isBalanced("{[}]") << std::endl;
    assert(isBalanced("({[]})"));
    assert(!isBalanced("([)]"));
    assert(!isBalanced("{[}]"));
    assert(!isBalanced("((("));
    assert(!isBalanced(")"));
    assert(isBalanced(""));
}