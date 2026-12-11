#include <string>
#include <map>
#include <cstddef>
#include <cassert>

int firstUniqueChar(const std::string& s) {
    std::map<char, int> count;
    for (char c : s) count[c]++;
    for (std::size_t i = 0; i < s.size(); i++) {
        if (count[s[i]] == 1) return static_cast<int>(i);
    }
    return -1;
}

int main() {
    assert(firstUniqueChar("leetcode") == 0);
    assert(firstUniqueChar("loveleetcode") == 2);
    assert(firstUniqueChar("aabb") == -1);
    assert(firstUniqueChar("a") == 0);
    assert(firstUniqueChar("aabbc") == 4);
    assert(firstUniqueChar("") == -1);
    assert(firstUniqueChar("a A") == 0);
    return 0;
}
