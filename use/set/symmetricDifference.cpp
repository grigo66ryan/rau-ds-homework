#include <vector>
#include <set>
#include <cassert>

std::vector<int> symmetricDifference(const std::vector<int>& arr1, const std::vector<int>& arr2) {
    std::set<int> s1(arr1.begin(), arr1.end());
    std::set<int> s2(arr2.begin(), arr2.end());
    std::set<int> result;
    for (int x : s1) {
        if (s2.find(x) == s2.end()) result.insert(x);
    }
    for (int x : s2) {
        if (s1.find(x) == s1.end()) result.insert(x);
    }
    return std::vector<int>(result.begin(), result.end());
}

int main() {
    assert((symmetricDifference({1, 2, 3, 4}, {3, 4, 5, 6}) == std::vector<int>{1, 2, 5, 6}));
    assert((symmetricDifference({4, 4, 1}, {2, 1, 2}) == std::vector<int>{2, 4}));
    assert((symmetricDifference({}, {3, 1, 1}) == std::vector<int>{1, 3}));
    assert((symmetricDifference({4}, {}) == std::vector<int>{4}));
    assert(symmetricDifference({1, 2}, {2, 1}).empty());
    assert(symmetricDifference({}, {}).empty());
    return 0;
}
