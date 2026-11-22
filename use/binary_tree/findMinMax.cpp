#include <algorithm>
#include <cassert>
#include <limits>

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

int findMax(const TreeNode* root) {
    if (root == nullptr) return std::numeric_limits<int>::min();
    return std::max({root->data, findMax(root->left), findMax(root->right)});
}

int findMin(const TreeNode* root) {
    if (root == nullptr) return std::numeric_limits<int>::max();
    return std::min({root->data, findMin(root->left), findMin(root->right)});
}

void deleteTree(TreeNode* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(1);

    assert(findMax(root) == 8);
    assert(findMin(root) == 1);

    TreeNode* negativeRoot = new TreeNode(-5);
    negativeRoot->left = new TreeNode(-10);
    negativeRoot->right = new TreeNode(-2);

    assert(findMax(negativeRoot) == -2);
    assert(findMin(negativeRoot) == -10);

    deleteTree(root);
    deleteTree(negativeRoot);
}
