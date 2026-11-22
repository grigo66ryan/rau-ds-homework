#include <cassert>

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

bool areIdentical(const TreeNode* root1, const TreeNode* root2) {
    if (root1 == nullptr && root2 == nullptr) return true;
    if (root1 == nullptr || root2 == nullptr) return false;

    return root1->data == root2->data
        && areIdentical(root1->left, root2->left)
        && areIdentical(root1->right, root2->right);
}

void deleteTree(TreeNode* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    assert(areIdentical(nullptr, nullptr));

    TreeNode* tree1 = new TreeNode(1);
    tree1->left = new TreeNode(2);
    tree1->right = new TreeNode(3);

    TreeNode* tree2 = new TreeNode(1);
    tree2->left = new TreeNode(2);
    tree2->right = new TreeNode(3);

    assert(areIdentical(tree1, tree2));

    tree2->right->data = 4;
    assert(!areIdentical(tree1, tree2));

    tree2->right->data = 3;
    tree2->left->left = new TreeNode(5);
    assert(!areIdentical(tree1, tree2));
    assert(!areIdentical(tree1, nullptr));

    deleteTree(tree1);
    deleteTree(tree2);
}
