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
ListNode* reverse(ListNode* head) {
    ListNode* current = head;
    ListNode* newHead = nullptr;
    while (current != nullptr) {
        ListNode* next = current->next;
        current->next = current->prev;
        current->prev = next;
        newHead = current;
        current = next;
    }
    return newHead;
}
int main()
{
    int values1[] = {1, 2, 3, 4};
    int expected1[] = {4, 3, 2, 1};
    ListNode* list1 = createList(values1, 4);
    list1 = reverse(list1);
    assert(listEquals(list1, expected1, 4));
    deleteList(list1);
    int values2[] = {5};
    ListNode* list2 = createList(values2, 1);
    list2 = reverse(list2);
    assert(listEquals(list2, values2, 1));
    deleteList(list2);
    assert(reverse(nullptr) == nullptr);
}
