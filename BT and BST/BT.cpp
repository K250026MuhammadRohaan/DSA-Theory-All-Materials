#include <iostream>
using namespace std;

const int SIZE = 100;
const int EMPTY = -1;

int tree[SIZE];

// ==================== Binary Tree: Creation ====================
void initializeTree() {
    for (int i = 0; i < SIZE; i++) {
        tree[i] = EMPTY;
    }
}

// ==================== Binary Tree: Insertion ====================
// Insert at the first open array position (level-order position).
bool insertNode(int value) {
    if (value == EMPTY) {
        cout << EMPTY << " is reserved to mark an empty position.\n";
        return false;
    }

    for (int i = 0; i < SIZE; i++) {
        if (tree[i] == EMPTY) {
            tree[i] = value;
            return true;
        }
    }

    cout << "Tree is full!\n";
    return false;
}

// ==================== Binary Tree: Search ====================
bool searchNode(int value) {
    for (int i = 0; i < SIZE; i++) {
        if (tree[i] == value) {
            return true;
        }
    }
    return false;
}

// ==================== Binary Tree: Deletion ====================
// Replace the target with the last occupied array position, then clear it.
bool deleteNode(int value) {
    int target = -1;
    for (int i = 0; i < SIZE; i++) {
        if (tree[i] == value) {
            target = i;
            break;
        }
    }

    if (target == -1) {
        cout << "Value not found.\n";
        return false;
    }

    int last = SIZE - 1;
    while (last >= 0 && tree[last] == EMPTY) {
        last--;
    }

    tree[target] = tree[last];
    tree[last] = EMPTY;
    return true;
}

// ==================== Binary Tree: Traversals ====================
// Preorder: Root, Left, Right
void preorder(int index) {
    if (index >= SIZE || tree[index] == EMPTY) {
        return;
    }

    cout << tree[index] << " ";
    preorder(2 * index + 1);
    preorder(2 * index + 2);
}

// Inorder: Left, Root, Right
void inorder(int index) {
    if (index >= SIZE || tree[index] == EMPTY) {
        return;
    }

    inorder(2 * index + 1);
    cout << tree[index] << " ";
    inorder(2 * index + 2);
}

// Postorder: Left, Right, Root
void postorder(int index) {
    if (index >= SIZE || tree[index] == EMPTY) {
        return;
    }

    postorder(2 * index + 1);
    postorder(2 * index + 2);
    cout << tree[index] << " ";
}

// The array positions are stored in breadth-first order.
void levelOrder() {
    for (int i = 0; i < SIZE; i++) {
        if (tree[i] != EMPTY) {
            cout << tree[i] << " ";
        }
    }
}

int main() {
    initializeTree();

    // Build the binary tree by inserting values into open array positions.
    insertNode(10);
    insertNode(25);
    insertNode(5);
    insertNode(3);
    insertNode(12);
    insertNode(24);
    insertNode(30);

    cout << "Preorder traversal: ";
    preorder(0);
    cout << "\nInorder traversal: ";
    inorder(0);
    cout << "\nPostorder traversal: ";
    postorder(0);
    cout << "\nLevel-order traversal: ";
    levelOrder();

    cout << "\n\nSearching for 12: "
         << (searchNode(12) ? "found" : "not found") << endl;

    deleteNode(25);
    cout << "After deleting 25 (level order): ";
    levelOrder();
    cout << endl;

    return 0;
}
