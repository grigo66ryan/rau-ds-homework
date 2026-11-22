#include "BinarySearchTree.h"

#include <cassert>
#include <iostream>
#include <string>

void test_empty_tree() {
    BinarySearchTree<int> bst;

    assert(bst.is_empty());
    assert(bst.size() == 0);
    assert(bst.height() == 0);
    assert(!bst.find(10));

    bst.remove(10);
    assert(bst.is_empty());
}

void test_insert_and_find() {
    BinarySearchTree<int> bst;

    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    assert(bst.size() == 7);
    assert(bst.height() == 3);
    assert(bst.find(20));
    assert(bst.find(50));
    assert(bst.find(80));
    assert(!bst.find(10));
    assert(!bst.find(90));

    bst.insert(30);
    assert(bst.size() == 7);
}

void test_traversals() {
    BinarySearchTree<int> bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    std::cout << "inorder: ";
    bst.inorder();
    std::cout << std::endl;  // 20 30 40 50 60 70 80

    std::cout << "preorder: ";
    bst.preorder();
    std::cout << std::endl;  // 50 30 20 40 70 60 80

    std::cout << "postorder: ";
    bst.postorder();
    std::cout << std::endl;  // 20 40 30 60 80 70 50
}

void test_remove() {
    BinarySearchTree<int> bst;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);
    bst.insert(65);

    bst.remove(20);
    assert(!bst.find(20));
    assert(bst.size() == 7);

    bst.remove(60);
    assert(!bst.find(60));
    assert(bst.find(65));
    assert(bst.size() == 6);

    bst.remove(70);
    assert(!bst.find(70));
    assert(bst.find(65));
    assert(bst.find(80));
    assert(bst.size() == 5);

    bst.remove(50);
    assert(!bst.find(50));
    assert(bst.size() == 4);

    bst.remove(999);
    assert(bst.size() == 4);
}

void test_copy_constructor() {
    BinarySearchTree<int> original;
    original.insert(10);
    original.insert(5);
    original.insert(15);

    BinarySearchTree<int> copy(original);

    assert(copy.size() == 3);
    assert(copy.find(5));
    assert(copy.find(10));
    assert(copy.find(15));

    original.remove(5);
    original.insert(20);

    assert(!original.find(5));
    assert(copy.find(5));
    assert(!copy.find(20));
}

void test_assignment() {
    BinarySearchTree<int> first;
    first.insert(8);
    first.insert(4);
    first.insert(12);

    BinarySearchTree<int> second;
    second.insert(100);
    second = first;

    assert(second.size() == 3);
    assert(second.find(4));
    assert(second.find(8));
    assert(second.find(12));
    assert(!second.find(100));

    first.clear();
    assert(first.is_empty());
    assert(second.size() == 3);

    second = second;
    assert(second.size() == 3);
    assert(second.find(8));
}

void test_clear_and_reuse() {
    BinarySearchTree<int> bst;
    bst.insert(3);
    bst.insert(1);
    bst.insert(5);

    bst.clear();
    assert(bst.is_empty());
    assert(bst.size() == 0);
    assert(bst.height() == 0);

    bst.clear();
    assert(bst.is_empty());

    bst.insert(7);
    assert(!bst.is_empty());
    assert(bst.size() == 1);
    assert(bst.find(7));
}

void test_template_type() {
    BinarySearchTree<std::string> bst;
    bst.insert("pear");
    bst.insert("apple");
    bst.insert("plum");

    assert(bst.size() == 3);
    assert(bst.find("apple"));
    assert(!bst.find("orange"));
}

int main() {
    test_empty_tree();
    test_insert_and_find();
    test_traversals();
    test_remove();
    test_copy_constructor();
    test_assignment();
    test_clear_and_reuse();
    test_template_type();

    std::cout << "All BinarySearchTree tests passed\n";
    return 0;
}
