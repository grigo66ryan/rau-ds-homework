#include <set>
#include <cassert>
#include <climits>

int findClosest(const std::set<int>& s, int target) {
    if (s.empty()) return -1;
    auto right = s.lower_bound(target);
    if (right == s.begin()) return *right;
    auto left = right;
    --left;
    if (right == s.end()) return *left;

    long long leftDiff = static_cast<long long>(target) - *left;
    long long rightDiff = static_cast<long long>(*right) - target;
    if (leftDiff <= rightDiff) return *left;
    return *right;
}

int main() {
    std::set<int> s = {1, 5, 10, 15, 20};
    assert(findClosest(s, 12) == 10);
    assert(findClosest(s, 13) == 15);
    assert(findClosest(s, 3) == 1);
    assert(findClosest(s, 10) == 10);
    assert(findClosest(s, 0) == 1);
    assert(findClosest(s, 30) == 20);
    assert(findClosest({}, 5) == -1);
    assert(findClosest({7}, 5) == 7);
    assert(findClosest({INT_MIN, INT_MAX}, 0) == INT_MAX);
    return 0;
}
