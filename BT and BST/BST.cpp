#include <iostream>
#include <queue>
using namespace std;

// ==================== Binary Search Tree: Node ====================
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

// ==================== Binary Search Tree: Creation, Insertion,
// Search, Deletion, and Traversal Helpers ====================
class BST {
private:
    Node* root;

    // Insert a new value into the BST.
    Node* insertNode(Node* node, int value) {
        if (node == NULL) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insertNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = insertNode(node->right, value);
        }

        return node;
    }

    bool searchNode(Node* node, int value) {
        if (node == NULL) {
            return false;
        }
        if (node->data == value) {
            return true;
        }
        if (value < node->data) {
            return searchNode(node->left, value);
        }
        return searchNode(node->right, value);
    }

    // Find the smallest value in a subtree.
    Node* findMin(Node* node) {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }
        return node;
    }

    // Delete a value while preserving the BST ordering.
    Node* deleteNode(Node* node, int value) {
        if (node == NULL) {
            return NULL;
        }

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            // No left child (including a leaf): replace with the right child.
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // No right child: replace with the left child.
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Two children: replace with the in-order successor.
            Node* successor = findMin(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data);
        }

        return node;
    }

    // Preorder: Root, Left, Right
    void preorder(Node* node) {
        if (node == NULL) {
            return;
        }
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    // Inorder: Left, Root, Right
    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    // Postorder: Left, Right, Root
    void postorder(Node* node) {
        if (node == NULL) {
            return;
        }
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Level order: visit each level from left to right.
    void levelOrder(Node* node) {
        if (node == NULL) {
            return;
        }

        queue<Node*> nodes;
        nodes.push(node);

        while (!nodes.empty()) {
            Node* current = nodes.front();
            nodes.pop();
            cout << current->data << " ";

            if (current->left != NULL) {
                nodes.push(current->left);
            }
            if (current->right != NULL) {
                nodes.push(current->right);
            }
        }
    }

public:
    // Creation: start with an empty root.
    BST() {
        root = NULL;
    }

    void insert(int value) {
        root = insertNode(root, value);
    }

    bool search(int value) {
        return searchNode(root, value);
    }

    void remove(int value) {
        root = deleteNode(root, value);
    }

    void preorder() {
        preorder(root);
    }

    void inorder() {
        inorder(root);
    }

    void postorder() {
        postorder(root);
    }

    void levelOrder() {
        levelOrder(root);
    }
};

// ==================== Binary Search Tree: Demonstration ====================
int main() {
    BST tree;

    int values[] = {16, 5, 7, 20, 3, 11, 4, 18, 48, 56, 36};
    int size = sizeof(values) / sizeof(values[0]);

    // Build the BST by inserting values; duplicates are ignored.
    for (int i = 0; i < size; i++) {
        tree.insert(values[i]);
    }

    cout << "Preorder traversal: ";
    tree.preorder();
    cout << "\nInorder traversal: ";
    tree.inorder();
    cout << "\nPostorder traversal: ";
    tree.postorder();
    cout << "\nLevel-order traversal: ";
    tree.levelOrder();

    cout << "\n\nSearching for 11: "
         << (tree.search(11) ? "found" : "not found") << endl;

    tree.insert(13);
    cout << "After inserting 13 (inorder): ";
    tree.inorder();

    tree.remove(20);
    cout << "\nAfter deleting 20 (inorder): ";
    tree.inorder();
    cout << endl;

    return 0;
}
