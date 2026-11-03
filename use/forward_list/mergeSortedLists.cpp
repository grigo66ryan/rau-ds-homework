#include <forward_list>
#include <cassert>
void mergeSortedLists(std::forward_list<int>& first, std::forward_list<int>& second) {
    first.merge(second);
    second.clear();
}
int main()
{
    std::forward_list<int> first1 = {1, 3, 5};
    std::forward_list<int> second1 = {2, 4, 6};
    mergeSortedLists(first1, second1);
    std::forward_list<int> expected1 = {1, 2, 3, 4, 5, 6};
    assert(first1 == expected1);
    assert(second1.empty());
    std::forward_list<int> first2 = {1, 2, 2, 5};
    std::forward_list<int> second2 = {2, 3, 4};
    mergeSortedLists(first2, second2);
    std::forward_list<int> expected2 = {1, 2, 2, 2, 3, 4, 5};
    assert(first2 == expected2);
    assert(second2.empty());
    std::forward_list<int> first3;
    std::forward_list<int> second3 = {1, 2};
    mergeSortedLists(first3, second3);
    std::forward_list<int> expected3 = {1, 2};
    assert(first3 == expected3);
    assert(second3.empty());
}
