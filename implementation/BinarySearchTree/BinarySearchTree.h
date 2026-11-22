#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include <iostream>

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;

        explicit Node(const T& value)
            : data(value), left(nullptr), right(nullptr) {}
    };

    Node* _root;
    int _size;

    Node* insert_recursive(Node* node, const T& value);
    Node* remove_recursive(Node* node, const T& value);
    Node* find_recursive(Node* node, const T& value) const;
    Node* copy_recursive(const Node* node);

    void clear_recursive(Node* node);
    void inorder_recursive(const Node* node) const;
    void preorder_recursive(const Node* node) const;
    void postorder_recursive(const Node* node) const;

    int height_recursive(const Node* node) const;

public:
    BinarySearchTree();
    ~BinarySearchTree();

    BinarySearchTree(const BinarySearchTree& other);
    BinarySearchTree& operator=(const BinarySearchTree& other);

    void insert(const T& value);
    void remove(const T& value);
    bool find(const T& value) const;

    void inorder() const;
    void preorder() const;
    void postorder() const;

    int size() const;
    int height() const;

    void clear();
    bool is_empty() const;
};

template <typename T>
BinarySearchTree<T>::BinarySearchTree()
    : _root(nullptr), _size(0) {}

template <typename T>
BinarySearchTree<T>::~BinarySearchTree() {
    clear();
}

template <typename T>
BinarySearchTree<T>::BinarySearchTree(const BinarySearchTree& other)
    : _root(copy_recursive(other._root)), _size(other._size) {}

template <typename T>
BinarySearchTree<T>& BinarySearchTree<T>::operator=(const BinarySearchTree& other) {
    if (this != &other) {
        Node* new_root = copy_recursive(other._root);
        clear();
        _root = new_root;
        _size = other._size;
    }

    return *this;
}

template <typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::insert_recursive(
    Node* node,
    const T& value
) {
    if (node == nullptr) {
        ++_size;
        return new Node(value);
    }

    if (value < node->data) {
        node->left = insert_recursive(node->left, value);
    } else if (node->data < value) {
        node->right = insert_recursive(node->right, value);
    }

    return node;
}

template <typename T>
void BinarySearchTree<T>::insert(const T& value) {
    _root = insert_recursive(_root, value);
}

template <typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::remove_recursive(
    Node* node,
    const T& value
) {
    if (node == nullptr) return nullptr;

    if (value < node->data) {
        node->left = remove_recursive(node->left, value);
    } else if (node->data < value) {
        node->right = remove_recursive(node->right, value);
    } else {
        if (node->left == nullptr) {
            Node* right_child = node->right;
            delete node;
            --_size;
            return right_child;
        }

        if (node->right == nullptr) {
            Node* left_child = node->left;
            delete node;
            --_size;
            return left_child;
        }

        Node* successor = node->right;
        while (successor->left != nullptr) {
            successor = successor->left;
        }

        node->data = successor->data;
        node->right = remove_recursive(node->right, successor->data);
    }

    return node;
}

template <typename T>
void BinarySearchTree<T>::remove(const T& value) {
    _root = remove_recursive(_root, value);
}

template <typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::find_recursive(
    Node* node,
    const T& value
) const {
    if (node == nullptr) return nullptr;

    if (value < node->data) {
        return find_recursive(node->left, value);
    }

    if (node->data < value) {
        return find_recursive(node->right, value);
    }

    return node;
}

template <typename T>
bool BinarySearchTree<T>::find(const T& value) const {
    return find_recursive(_root, value) != nullptr;
}

template <typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::copy_recursive(
    const Node* node
) {
    if (node == nullptr) return nullptr;

    Node* copy = new Node(node->data);
    copy->left = copy_recursive(node->left);
    copy->right = copy_recursive(node->right);
    return copy;
}

template <typename T>
void BinarySearchTree<T>::inorder_recursive(const Node* node) const {
    if (node == nullptr) return;

    inorder_recursive(node->left);
    std::cout << node->data << " ";
    inorder_recursive(node->right);
}

template <typename T>
void BinarySearchTree<T>::inorder() const {
    inorder_recursive(_root);
}

template <typename T>
void BinarySearchTree<T>::preorder_recursive(const Node* node) const {
    if (node == nullptr) return;

    std::cout << node->data << " ";
    preorder_recursive(node->left);
    preorder_recursive(node->right);
}

template <typename T>
void BinarySearchTree<T>::preorder() const {
    preorder_recursive(_root);
}

template <typename T>
void BinarySearchTree<T>::postorder_recursive(const Node* node) const {
    if (node == nullptr) return;

    postorder_recursive(node->left);
    postorder_recursive(node->right);
    std::cout << node->data << " ";
}

template <typename T>
void BinarySearchTree<T>::postorder() const {
    postorder_recursive(_root);
}

template <typename T>
int BinarySearchTree<T>::size() const {
    return _size;
}

template <typename T>
int BinarySearchTree<T>::height_recursive(const Node* node) const {
    if (node == nullptr) return 0;

    int left_height = height_recursive(node->left);
    int right_height = height_recursive(node->right);

    return 1 + (left_height > right_height ? left_height : right_height);
}

template <typename T>
int BinarySearchTree<T>::height() const {
    return height_recursive(_root);
}

template <typename T>
void BinarySearchTree<T>::clear_recursive(Node* node) {
    if (node == nullptr) return;

    clear_recursive(node->left);
    clear_recursive(node->right);
    delete node;
}

template <typename T>
void BinarySearchTree<T>::clear() {
    clear_recursive(_root);
    _root = nullptr;
    _size = 0;
}

template <typename T>
bool BinarySearchTree<T>::is_empty() const {
    return _size == 0;
}

#endif // BINARYSEARCHTREE_H
