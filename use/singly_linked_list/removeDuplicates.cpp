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
bool listEquals(ListNode* head, const int values[], int size) {
    for (int i = 0; i < size; i++) {
        if (head == nullptr || head->data != values[i]) return false;
        head = head->next;
    }
    return head == nullptr;
}
void removeDuplicates(ListNode* head) {
    ListNode* current = head;
    while (current != nullptr && current->next != nullptr) {
        if (current->data == current->next->data) {
            ListNode* duplicate = current->next;
            current->next = duplicate->next;
            delete duplicate;
        }
        else {
            current = current->next;
        }
    }
}
int main()
{
    int values1[] = {1, 1, 2, 3, 3};
    int expected1[] = {1, 2, 3};
    ListNode* list1 = createList(values1, 5);
    removeDuplicates(list1);
    assert(listEquals(list1, expected1, 3));
    deleteList(list1);
    int values2[] = {4, 4, 4, 4};
    int expected2[] = {4};
    ListNode* list2 = createList(values2, 4);
    removeDuplicates(list2);
    assert(listEquals(list2, expected2, 1));
    deleteList(list2);
    int values3[] = {1, 2, 3};
    ListNode* list3 = createList(values3, 3);
    removeDuplicates(list3);
    assert(listEquals(list3, values3, 3));
    deleteList(list3);
    removeDuplicates(nullptr);
}
