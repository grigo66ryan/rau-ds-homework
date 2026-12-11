#include <vector>
#include <set>
#include <cassert>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int N) {
    std::set<int> numbers(nums.begin(), nums.end());
    std::vector<int> result;
    for (long long i = 1; i <= N; i++) {
        int number = static_cast<int>(i);
        if (numbers.find(number) == numbers.end()) result.push_back(number);
    }
    return result;
}

int main() {
    assert((findMissingNumbers({1, 3, 5, 6}, 6) == std::vector<int>{2, 4}));
    assert((findMissingNumbers({3, 1, 3}, 4) == std::vector<int>{2, 4}));
    assert((findMissingNumbers({}, 3) == std::vector<int>{1, 2, 3}));
    assert(findMissingNumbers({1, 2, 3}, 3).empty());
    assert(findMissingNumbers({1}, 1).empty());
    assert(findMissingNumbers({}, 0).empty());
    return 0;
}
