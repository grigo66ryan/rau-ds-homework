#include <cassert>
struct ListNode {
    int data;
    ListNode* next;
    ListNode* prev;
    explicit ListNode(int val) : data(val), next(nullptr), prev(nullptr) {}
};
ListNode* createList(const int values[], int size) {
    if (size == 0) return nullptr;
    ListNode* head = new ListNode(values[0]);
    ListNode* current = head;
    for (int i = 1; i < size; i++) {
        current->next = new ListNode(values[i]);
        current->next->prev = current;
        current = current->next;
    }
    return head;
}
void deleteList(ListNode* head) {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}
bool listEquals(ListNode* head, const int values[], int size) {
    ListNode* previous = nullptr;
    for (int i = 0; i < size; i++) {
        if (head == nullptr || head->data != values[i] || head->prev != previous) return false;
        previous = head;
        head = head->next;
    }
    return head == nullptr;
}
void sort(ListNode* head) {
    if (head == nullptr) return;
    bool swapped;
    do {
        swapped = false;
        ListNode* current = head;
        while (current->next != nullptr) {
            if (current->data > current->next->data) {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}
int main()
{
    int values1[] = {4, 1, 3, 2};
    int expected1[] = {1, 2, 3, 4};
    ListNode* list1 = createList(values1, 4);
    sort(list1);
    assert(listEquals(list1, expected1, 4));
    deleteList(list1);
    int values2[] = {3, 1, 3, 2, 1};
    int expected2[] = {1, 1, 2, 3, 3};
    ListNode* list2 = createList(values2, 5);
    sort(list2);
    assert(listEquals(list2, expected2, 5));
    deleteList(list2);
    int values3[] = {1, 2, 3};
    ListNode* list3 = createList(values3, 3);
    sort(list3);
    assert(listEquals(list3, values3, 3));
    deleteList(list3);
    sort(nullptr);
}
