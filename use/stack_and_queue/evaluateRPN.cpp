#include <iostream>
#include <stack>
#include <cstring>
#include <string>
#include <cassert>
#include <vector>
int evaluateRPN(const std::vector<std::string>& line) {
    std::stack<int> s;
    for (int i = 0; i < line.size(); i++) {
        if (line[i] == "+" || line[i] == "-" ||
            line[i] == "*" || line[i] == "/") {
            int b = s.top();
            s.pop();
            int a = s.top();
            s.pop();
            if (line[i] == "+") s.push(a + b);
            if (line[i] == "-") s.push(a - b);
            if (line[i] == "*") s.push(a * b);
            if (line[i] == "/") s.push(a / b);
        }
        else {
            s.push(std::stoi(line[i]));
        }
    }
    return s.top();
}
int main()
{
    std::vector<std::string> expr = { "2", "1", "+", "3", "*" };
    std::cout << evaluateRPN(expr) << std::endl;

    std::vector<std::string> a = { "2", "1", "+", "3", "*" };
    assert(evaluateRPN(a) == 9);
    std::vector<std::string> b = { "4", "2", "/" };
    assert(evaluateRPN(b) == 2);
    std::vector<std::string> c = { "10", "3", "-" };
    assert(evaluateRPN(c) == 7);
}