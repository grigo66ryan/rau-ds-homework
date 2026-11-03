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
void erase(ListNode* node) {
    if (node == nullptr) return;
    if (node->prev != nullptr) node->prev->next = node->next;
    if (node->next != nullptr) node->next->prev = node->prev;
    delete node;
}
int main()
{
    int values[] = {1, 2, 3, 4};
    ListNode* head = createList(values, 4);
    erase(head->next);
    int expected1[] = {1, 3, 4};
    assert(listEquals(head, expected1, 3));
    erase(head->next->next);
    int expected2[] = {1, 3};
    assert(listEquals(head, expected2, 2));
    erase(nullptr);
    deleteList(head);
}
