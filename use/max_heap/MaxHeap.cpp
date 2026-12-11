#include <vector>
#include <cstddef>
#include <stdexcept>
#include <cassert>

template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;

    std::size_t parent(std::size_t i) const {
        return (i - 1) / 2;
    }
    std::size_t leftChild(std::size_t i) const {
        return 2 * i + 1;
    }
    std::size_t rightChild(std::size_t i) const {
        return 2 * i + 2;
    }

    void siftUp(std::size_t i) {
        while (i > 0 && heap[parent(i)] < heap[i]) {
            std::size_t p = parent(i);
            T temp = heap[i];
            heap[i] = heap[p];
            heap[p] = temp;
            i = p;
        }
    }

    void siftDown(std::size_t i) {
        while (leftChild(i) < heap.size()) {
            std::size_t largest = leftChild(i);
            std::size_t right = rightChild(i);
            if (right < heap.size() && heap[largest] < heap[right]) {
                largest = right;
            }
            if (!(heap[i] < heap[largest])) break;
            T temp = heap[i];
            heap[i] = heap[largest];
            heap[largest] = temp;
            i = largest;
        }
    }

public:
    MaxHeap() {}

    MaxHeap(const std::vector<T>& data) : heap(data) {
        for (std::size_t i = heap.size() / 2; i > 0; i--) {
            siftDown(i - 1);
        }
    }

    void push(const T& value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
    }

    typename std::vector<T>::const_reference top() const {
        if (heap.empty()) throw std::out_of_range("Heap is empty");
        return heap[0];
    }

    std::size_t size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }

    void clear() {
        heap.clear();
    }

    static bool isHeap(const std::vector<T>& data) {
        for (std::size_t i = 1; i < data.size(); i++) {
            if (data[(i - 1) / 2] < data[i]) return false;
        }
        return true;
    }
};

void testPush() {
    MaxHeap<int> heap;
    assert(heap.empty());
    heap.push(10);
    assert(heap.top() == 10 && heap.size() == 1);
    heap.push(30);
    heap.push(20);
    heap.push(30);
    heap.push(50);
    assert(heap.top() == 50 && heap.size() == 5);
}

void testPop() {
    MaxHeap<int> heap({5, 40, 20, 10, 30, 40, -1});
    std::vector<int> expected = {40, 40, 30, 20, 10, 5, -1};
    for (std::size_t i = 0; i < expected.size(); i++) {
        assert(heap.top() == expected[i]);
        heap.pop();
        assert(heap.size() == expected.size() - i - 1);
    }
    heap.pop();
    assert(heap.empty());

    bool thrown = false;
    try {
        heap.top();
    }
    catch (const std::out_of_range&) {
        thrown = true;
    }
    assert(thrown);
}

void testHeapify() {
    MaxHeap<int> heap({4, 10, 3, 5, 1});
    assert(heap.size() == 5 && heap.top() == 10);
    heap.pop();
    assert(heap.top() == 5);
    heap.clear();
    assert(heap.empty() && heap.size() == 0);
    heap.push(-5);
    assert(heap.top() == -5);

    MaxHeap<int> emptyHeap(std::vector<int>{});
    MaxHeap<int> one({7});
    assert(emptyHeap.empty());
    assert(one.size() == 1 && one.top() == 7);
}

void testIsHeap() {
    assert(MaxHeap<int>::isHeap({50, 30, 20, 10, 5}));
    assert(!MaxHeap<int>::isHeap({10, 30, 20, 50, 5}));
    assert(!MaxHeap<int>::isHeap({50, 20, 30, 10, 25}));
    assert(MaxHeap<int>::isHeap({}));
    assert(MaxHeap<int>::isHeap({1}));
    assert(MaxHeap<int>::isHeap({3, 3, 3}));
}

int main() {
    testPush();
    testPop();
    testHeapify();
    testIsHeap();

    MaxHeap<bool> flags;
    flags.push(false);
    flags.push(true);
    assert(flags.top());
    flags.pop();
    assert(!flags.top());
    return 0;
}
