#include <cassert>

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

void mirrorTree(TreeNode* root) {
    if (root == nullptr) return;

    TreeNode* temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirrorTree(root->left);
    mirrorTree(root->right);
}

void deleteTree(TreeNode* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    mirrorTree(nullptr);

    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);

    mirrorTree(root);

    assert(root->data == 1);
    assert(root->left != nullptr && root->left->data == 3);
    assert(root->right != nullptr && root->right->data == 2);
    assert(root->left->left == nullptr);
    assert(root->left->right == nullptr);
    assert(root->right->left == nullptr);
    assert(root->right->right != nullptr && root->right->right->data == 4);

    mirrorTree(root);
    assert(root->left != nullptr && root->left->data == 2);
    assert(root->right != nullptr && root->right->data == 3);
    assert(root->left->left != nullptr && root->left->left->data == 4);

    deleteTree(root);
}
