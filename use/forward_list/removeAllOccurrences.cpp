#include <forward_list>
#include <cassert>
int removeAllOccurrences(std::forward_list<int>& list, int value) {
    int removed = 0;
    std::forward_list<int>::iterator previous = list.before_begin();
    std::forward_list<int>::iterator current = list.begin();
    while (current != list.end()) {
        if (*current == value) {
            current = list.erase_after(previous);
            removed++;
        }
        else {
            previous = current;
            current++;
        }
    }
    return removed;
}
int main()
{
    std::forward_list<int> list1 = {1, 2, 3, 2, 4, 2};
    assert(removeAllOccurrences(list1, 2) == 3);
    std::forward_list<int> expected1 = {1, 3, 4};
    assert(list1 == expected1);
    std::forward_list<int> list2 = {5, 5, 5};
    assert(removeAllOccurrences(list2, 5) == 3);
    assert(list2.empty());
    std::forward_list<int> list3 = {1, 2, 3};
    assert(removeAllOccurrences(list3, 4) == 0);
    std::forward_list<int> expected3 = {1, 2, 3};
    assert(list3 == expected3);
    std::forward_list<int> empty;
    assert(removeAllOccurrences(empty, 1) == 0);
}
