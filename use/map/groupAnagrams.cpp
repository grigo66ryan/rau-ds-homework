#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cassert>

std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string>& words) {
    std::map<std::string, std::vector<std::string>> groups;
    std::vector<std::string> keys;
    for (const std::string& word : words) {
        std::string key = word;
        std::sort(key.begin(), key.end());
        if (groups.find(key) == groups.end()) keys.push_back(key);
        groups[key].push_back(word);
    }

    std::vector<std::vector<std::string>> result;
    for (const std::string& key : keys) {
        result.push_back(groups[key]);
    }
    return result;
}

int main() {
    std::vector<std::string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
    std::vector<std::vector<std::string>> expected = {{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}};
    assert(groupAnagrams(words) == expected);

    assert(groupAnagrams({}).empty());
    expected = {{"a"}};
    assert(groupAnagrams({"a"}) == expected);
    expected = {{"", ""}, {"ab", "ba", "ab"}, {"c"}};
    assert(groupAnagrams({"", "ab", "ba", "", "ab", "c"}) == expected);
    return 0;
}
