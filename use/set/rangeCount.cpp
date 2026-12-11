#include <set>
#include <cassert>

int rangeCount(const std::set<int>& s, int low, int high) {
    if (low > high) return 0;
    auto first = s.lower_bound(low);
    auto last = s.upper_bound(high);
    int count = 0;
    for (auto it = first; it != last; ++it) {
        count++;
    }
    return count;
}

int main() {
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(rangeCount(s, 5, 11) == 4);
    assert(rangeCount(s, 4, 10) == 3);
    assert(rangeCount(s, 0, 20) == 8);
    assert(rangeCount(s, 7, 7) == 1);
    assert(rangeCount(s, 8, 8) == 0);
    assert(rangeCount(s, 16, 20) == 0);
    assert(rangeCount(s, 10, 5) == 0);
    assert(rangeCount({}, 1, 10) == 0);
    assert(rangeCount({5}, 5, 5) == 1);
    return 0;
}
