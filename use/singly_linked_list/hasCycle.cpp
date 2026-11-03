#include <cassert>
struct ListNode {
    int data;
    ListNode* next;
    explicit ListNode(int val) : data(val), next(nullptr) {}
};
void deleteList(ListNode* head) {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}
int main()
{
    ListNode* first = new ListNode(1);
    ListNode* second = new ListNode(2);
    ListNode* third = new ListNode(3);
    ListNode* fourth = new ListNode(4);
    first->next = second;
    second->next = third;
    third->next = fourth;
    assert(!hasCycle(first));
    fourth->next = second;
    assert(hasCycle(first));
    fourth->next = nullptr;
    deleteList(first);
    ListNode* single = new ListNode(5);
    assert(!hasCycle(single));
    single->next = single;
    assert(hasCycle(single));
    single->next = nullptr;
    delete single;
    assert(!hasCycle(nullptr));
}
