#include "Stack.h"
#include <cassert>
#include <string>
int main() {
    Stack<int> s;
    assert(s.size() == 0);
    assert(s.capacity() == 0);
    assert(s.is_empty());
    s.push(5);
    assert(s.size() == 1);
    assert(s.top() == 5);
    assert(s.peek() == 5);
    s.push(10);
    s.push(15);
    assert(s.size() == 3);
    assert(s.top() == 15);
    assert(s.capacity() >= 3);
    s.pop();
    assert(s.size() == 2);
    assert(s.top() == 10);
    Stack<int> copy(s);
    assert(copy.size() == 2);
    assert(copy.top() == 10);
    copy.push(20);
    assert(copy.top() == 20);
    assert(s.top() == 10);
    Stack<int> assigned;
    assigned = s;
    assert(assigned.size() == 2);
    assert(assigned.top() == 10);
    assigned.push(30);
    assert(assigned.top() == 30);
    assert(s.top() == 10);
    s.clear();
    assert(s.size() == 0);
    assert(s.is_empty());
    s.pop();
    assert(s.is_empty());
    Stack<std::string> words;
    words.push("hello");
    words.push("world");
    assert(words.top() == "world");
    return 0;
}