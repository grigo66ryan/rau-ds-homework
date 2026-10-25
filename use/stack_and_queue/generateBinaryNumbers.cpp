#include <iostream>
#include <queue>
#include <string>
#include <cassert>
#include <vector>
std::vector<std::string> generateBinaryNumbers(int N) {
    std::queue<std::string> q;
    std::vector<std::string> result;
    q.push("1");
    for (int i = 0; i < N; i++) {
        std::string current = q.front();
        q.pop();
        result.push_back(current);
        q.push(current + "0");
        q.push(current + "1");
    }
    return result;
}
int main()
{
    std::vector<std::string> result = generateBinaryNumbers(5);
    assert(result[0] == "1");
    assert(result[1] == "10");
    assert(result[2] == "11");
    assert(result[3] == "100");
    assert(result[4] == "101");
}