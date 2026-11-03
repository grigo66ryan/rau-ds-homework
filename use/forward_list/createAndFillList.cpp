#include <iostream>
#include <forward_list>
#include <cassert>
std::forward_list<int> createAndFillList(int N) {
    std::forward_list<int> list;
    for (int i = 1; i <= N; i++) {
        list.push_front(i);
    }
    for (int value : list) {
        std::cout << value << " ";
    }
    std::cout << std::endl;
    return list;
}
int main()
{
    std::forward_list<int> list = createAndFillList(5);
    std::forward_list<int> expected = {5, 4, 3, 2, 1};
    assert(list == expected);
    std::forward_list<int> empty = createAndFillList(0);
    assert(empty.empty());
}
