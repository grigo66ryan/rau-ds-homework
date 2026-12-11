#include <map>
#include <string>
#include <cstddef>
#include <cassert>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) return false;
    std::map<char, char> forward;
    std::map<char, char> backward;
    for (std::size_t i = 0; i < s.size(); i++) {
        char a = s[i];
        char b = t[i];
        if (forward.find(a) != forward.end() && forward[a] != b) return false;
        if (backward.find(b) != backward.end() && backward[b] != a) return false;
        forward[a] = b;
        backward[b] = a;
    }
    return true;
}

int main() {
    assert(isIsomorphic("egg", "add"));
    assert(!isIsomorphic("foo", "bar"));
    assert(isIsomorphic("paper", "title"));
    assert(!isIsomorphic("ab", "aa"));
    assert(!isIsomorphic("aa", "ab"));
    assert(!isIsomorphic("a", "ab"));
    assert(isIsomorphic("", ""));
    assert(isIsomorphic("a", "b"));
    assert(isIsomorphic("abc", "bca"));
    return 0;
}
