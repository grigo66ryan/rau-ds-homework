#include <forward_list>
#include <cassert>
bool insertAfterPosition(std::forward_list<int>& list, int position, int value) {
    if (position < 0) return false;
    std::forward_list<int>::iterator current = list.begin();
    for (int i = 0; i < position; i++) {
        if (current == list.end()) return false;
        current++;
    }
    if (current == list.end()) return false;
    list.insert_after(current, value);
    return true;
}
int main()
{
    std::forward_list<int> list = {1, 2, 3, 4};
    assert(insertAfterPosition(list, 1, 99));
    std::forward_list<int> expected1 = {1, 2, 99, 3, 4};
    assert(list == expected1);
    assert(insertAfterPosition(list, 4, 5));
    std::forward_list<int> expected2 = {1, 2, 99, 3, 4, 5};
    assert(list == expected2);
    assert(!insertAfterPosition(list, -1, 10));
    assert(!insertAfterPosition(list, 6, 10));
    std::forward_list<int> empty;
    assert(!insertAfterPosition(empty, 0, 10));
}
