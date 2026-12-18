#include <vector>
#include <list>
#include <functional>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <cassert>

template <typename T, typename Hash = std::hash<T>>
class HashSet {
private:
    using Element = T;
    using Bucket = std::list<Element>;

    std::vector<Bucket> table;
    Hash hasher;
    std::size_t num_buckets;

    std::size_t getBucketIndex(const T& element) const {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(std::size_t initial_buckets = 101)
        : table(initial_buckets), hasher(), num_buckets(initial_buckets) {
        if (num_buckets == 0) {
            throw std::invalid_argument("Number of buckets must be positive");
        }
    }

    bool contains(const T& element) const {
        const Bucket& bucket = table[getBucketIndex(element)];
        for (const T& current : bucket) {
            if (current == element) return true;
        }
        return false;
    }

    void insert(const T& element) {
        if (contains(element)) return;
        table[getBucketIndex(element)].push_back(element);
    }

    void remove(const T& element) {
        Bucket& bucket = table[getBucketIndex(element)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (*it == element) {
                bucket.erase(it);
                return;
            }
        }
    }
};

void testConstructor() {
    HashSet<int> defaultSet;
    assert(!defaultSet.contains(10));

    HashSet<int> oneBucket(1);
    oneBucket.insert(10);
    assert(oneBucket.contains(10));

    bool thrown = false;
    try {
        HashSet<int> invalidSet(0);
    }
    catch (const std::invalid_argument&) {
        thrown = true;
    }
    assert(thrown);
}

void testContains() {
    HashSet<int> set(5);
    assert(!set.contains(0));
    set.insert(0);
    set.insert(-5);
    assert(set.contains(0));
    assert(set.contains(-5));
    assert(!set.contains(10));
}

void testInsert() {
    HashSet<int> set;
    set.insert(10);
    set.insert(20);
    set.insert(10);
    assert(set.contains(10));
    assert(set.contains(20));

    set.remove(10);
    assert(!set.contains(10));
    assert(set.contains(20));
}

void testRemove() {
    // One bucket guarantees collisions.
    HashSet<int> set(1);
    set.remove(42);
    set.insert(1);
    set.insert(2);
    set.insert(3);

    set.remove(2);
    assert(set.contains(1));
    assert(!set.contains(2));
    assert(set.contains(3));

    set.remove(99);
    set.remove(1);
    set.remove(3);
    assert(!set.contains(1));
    assert(!set.contains(3));

    set.insert(2);
    assert(set.contains(2));
}

struct ConstantHash {
    std::size_t operator()(int) const { return 0; }
};

void testOtherTypesAndHash() {
    HashSet<std::string> words;
    words.insert("hello");
    words.insert("world");
    assert(words.contains("hello"));
    assert(!words.contains("missing"));
    words.remove("hello");
    assert(!words.contains("hello"));
    assert(words.contains("world"));

    HashSet<int, ConstantHash> set(5);
    set.insert(3);
    set.insert(7);
    assert(set.contains(3));
    assert(set.contains(7));
    set.remove(3);
    assert(!set.contains(3));
    assert(set.contains(7));
}

int main() {
    testConstructor();
    testContains();
    testInsert();
    testRemove();
    testOtherTypesAndHash();
    return 0;
}
