#include <vector>
#include <map>
#include <utility>
#include <algorithm>
#include <cstddef>
#include <cassert>

bool compareFrequency(const std::pair<int, int>& a, const std::pair<int, int>& b) {
    if (a.second != b.second) return a.second > b.second;
    return a.first < b.first;
}

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    if (k <= 0) return {};
    std::map<int, int> count;
    for (int x : nums) count[x]++;
    std::vector<std::pair<int, int>> frequencies;
    for (auto it = count.begin(); it != count.end(); ++it) {
        frequencies.push_back(*it);
    }
    std::sort(frequencies.begin(), frequencies.end(), compareFrequency);

    std::vector<int> result;
    for (std::size_t i = 0; i < frequencies.size() && i < static_cast<std::size_t>(k); i++) {
        result.push_back(frequencies[i].first);
    }
    return result;
}

int main() {
    assert((topKFrequent({1, 1, 1, 2, 2, 3}, 2) == std::vector<int>{1, 2}));
    assert((topKFrequent({4, 3, 4, 3, 2}, 2) == std::vector<int>{3, 4}));
    assert((topKFrequent({-1, 2, -1, 3}, 1) == std::vector<int>{-1}));
    assert((topKFrequent({5, 5}, 3) == std::vector<int>{5}));
    assert(topKFrequent({1, 2}, 0).empty());
    assert(topKFrequent({1, 2}, -1).empty());
    assert(topKFrequent({}, 2).empty());
    return 0;
}
