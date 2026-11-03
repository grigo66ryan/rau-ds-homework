#include <cassert>
struct ListNode {
    int data;
    ListNode* next;
    explicit ListNode(int val) : data(val), next(nullptr) {}
};
ListNode* createList(const int values[], int size) {
    if (size == 0) return nullptr;
    ListNode* head = new ListNode(values[0]);
    ListNode* current = head;
    for (int i = 1; i < size; i++) {
        current->next = new ListNode(values[i]);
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
ListNode* findMiddle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
int main()
{
    int values1[] = {1, 2, 3, 4, 5};
    ListNode* list1 = createList(values1, 5);
    assert(findMiddle(list1)->data == 3);
    deleteList(list1);
    int values2[] = {1, 2, 3, 4, 5, 6};
    ListNode* list2 = createList(values2, 6);
    assert(findMiddle(list2)->data == 4);
    deleteList(list2);
    int values3[] = {7};
    ListNode* list3 = createList(values3, 1);
    assert(findMiddle(list3)->data == 7);
    deleteList(list3);
    assert(findMiddle(nullptr) == nullptr);
}
