#include <iostream>
#include <climits>
using namespace std;

// ============================================================
// TASK 1: CORE BST
// ============================================================
void clearTree(struct Node* root);
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

Node* insertNode(Node* root, int value) {
    if (root == NULL) return new Node(value);

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);
    else
        cout << "Duplicate value " << value << " ignored.\n";

    return root;
}

bool searchNode(Node* root, int value) {
    Node* current = root;

    while (current != NULL) {
        if (current->data == value) return true;
        if (value < current->data)
            current = current->left;
        else
            current = current->right;
    }
    return false;
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// ============================================================
// TASK 2: DELETION - LEAF, ONE CHILD, TWO CHILDREN
// ============================================================
Node* minimumNode(Node* root) {
    while (root != NULL && root->left != NULL)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int value, bool& deleted) {
    if (root == NULL) return NULL;

    if (value < root->data) {
        root->left = deleteNode(root->left, value, deleted);
    } else if (value > root->data) {
        root->right = deleteNode(root->right, value, deleted);
    } else {
        deleted = true;

        // Case 1: leaf node
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }

        // Case 2: exactly one child
        if (root->left == NULL) {
            Node* child = root->right;
            delete root;
            return child;
        }
        if (root->right == NULL) {
            Node* child = root->left;
            delete root;
            return child;
        }

        // Case 3: two children; replace with inorder successor
        Node* successor = minimumNode(root->right);
        root->data = successor->data;
        bool successorDeleted = false;
        root->right = deleteNode(root->right, successor->data, successorDeleted);
    }
    return root;
}

void showInorder(Node* root) {
    cout << "Inorder: ";
    inorder(root);
    cout << "\n";
}

Node* buildTree(const int values[], int size) {
    Node* root = NULL;
    for (int i = 0; i < size; ++i)
        root = insertNode(root, values[i]);
    return root;
}

void deletionDemonstrations() {
    cout << "\n--- Leaf deletion: delete 20 ---\n";
    int a[] = {50, 30, 70, 20, 40, 60, 80};
    Node* root = buildTree(a, 7);
    cout << "Before: "; inorder(root); cout << "\n";
    bool deleted = false;
    root = deleteNode(root, 20, deleted);
    cout << "After:  "; inorder(root); cout << "\n";
    clearTree(root);

    cout << "\n--- One-child deletion: delete 70 (child 60) ---\n";
    int b[] = {50, 30, 70, 20, 40, 60};
    root = buildTree(b, 6);
    cout << "Before: "; inorder(root); cout << "\n";
    deleted = false;
    root = deleteNode(root, 70, deleted);
    cout << "After:  "; inorder(root); cout << "\n";
    clearTree(root);

    cout << "\n--- Two-child deletion: delete 50 ---\n";
    int c[] = {50, 30, 70, 20, 40, 60, 80};
    root = buildTree(c, 7);
    cout << "Before: "; inorder(root); cout << "\n";
    deleted = false;
    root = deleteNode(root, 50, deleted);
    cout << "After:  "; inorder(root); cout << "\n";
    clearTree(root);
}

// ============================================================
// TASK 3: TREE MEASUREMENTS
// Height is measured in EDGES: empty tree = -1, leaf = 0.
// ============================================================
int countNodes(Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeaves(Node* root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int minimumValue(Node* root) {
    if (root == NULL) return INT_MIN;
    while (root->left != NULL) root = root->left;
    return root->data;
}

int maximumValue(Node* root) {
    if (root == NULL) return INT_MAX;
    while (root->right != NULL) root = root->right;
    return root->data;
}

int heightEdges(Node* root) {
    if (root == NULL) return -1;
    int leftHeight = heightEdges(root->left);
    int rightHeight = heightEdges(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void printMeasurements(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty.\n";
        return;
    }
    cout << "Node count: " << countNodes(root) << "\n";
    cout << "Leaf count: " << countLeaves(root) << "\n";
    cout << "Minimum: " << minimumValue(root) << "\n";
    cout << "Maximum: " << maximumValue(root) << "\n";
    cout << "Height: " << heightEdges(root) << " edges\n";
}

// ============================================================
// TASK 4: INCLUSIVE RANGE QUERY WITH SUBTREE PRUNING
// ============================================================
void rangeQuery(Node* root, int low, int high) {
    if (root == NULL) return;

    // Left subtree only can contain in-range values below root->data.
    if (root->data > low)
        rangeQuery(root->left, low, high);

    if (root->data >= low && root->data <= high)
        cout << root->data << " ";

    // Right subtree only can contain in-range values above root->data.
    if (root->data < high)
        rangeQuery(root->right, low, high);
}

// ============================================================
// TASK 5: VALIDATE AN ARBITRARY BINARY TREE
// Every node must respect bounds inherited from all ancestors.
// Duplicate values are not allowed.
// ============================================================
bool isBSTHelper(Node* root, long long low, long long high) {
    if (root == NULL) return true;
    if (root->data <= low || root->data >= high) return false;

    return isBSTHelper(root->left, low, root->data) &&
           isBSTHelper(root->right, root->data, high);
}

bool isBST(Node* root) {
    return isBSTHelper(root, LLONG_MIN, LLONG_MAX);
}

void validatorDemonstration() {
    // This is deliberately NOT a BST:
    //       10
    //      /  \
    //     5    15
    //      \
    //       12  <-- 12 is in the left subtree of 10, so invalid.
    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(15);
    root->left->right = new Node(12);

    cout << "Test tree: root 10, left 5, right 15, and 12 as right child of 5.\n";
    cout << "Validator result: ";
    if (isBST(root))
        cout << "Valid BST\n";
    else
        cout << "NOT a BST (12 violates ancestor limit 10)\n";

    clearTree(root);
}

// Free all dynamically allocated nodes.
void clearTree(Node* root) {
    if (root == NULL) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
}

int main() {
    Node* root = NULL;
    int choice, value, low, high;

    do {
        cout << "\n========== BST MENU ==========\n";
        cout << "1. Insert a value\n";
        cout << "2. Iterative search\n";
        cout << "3. Inorder traversal\n";
        cout << "4. Preorder traversal\n";
        cout << "5. Postorder traversal\n";
        cout << "6. Delete a value\n";
        cout << "7. Tree measurements\n";
        cout << "8. Inclusive range query\n";
        cout << "9. Validate current tree as BST\n";
        cout << "10. Demonstrate all three deletion cases\n";
        cout << "11. Clear the current tree\n";
        cout << "12. Demonstrate arbitrary-tree validator\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insertNode(root, value);
                break;
            case 2:
                cout << "Enter value to search: ";
                cin >> value;
                cout << (searchNode(root, value) ? "Value found.\n" : "Value not found.\n");
                break;
            case 3:
                cout << "Inorder: "; inorder(root); cout << "\n";
                break;
            case 4:
                cout << "Preorder: "; preorder(root); cout << "\n";
                break;
            case 5:
                cout << "Postorder: "; postorder(root); cout << "\n";
                break;
            case 6: {
                cout << "Inorder before deletion: "; inorder(root); cout << "\n";
                cout << "Enter value to delete: ";
                cin >> value;
                bool deleted = false;
                root = deleteNode(root, value, deleted);
                if (deleted) cout << "Value deleted.\n";
                else cout << "Value not found; tree unchanged.\n";
                cout << "Inorder after deletion: "; inorder(root); cout << "\n";
                break;
            }
            case 7:
                printMeasurements(root);
                break;
            case 8:
                cout << "Enter low value: "; cin >> low;
                cout << "Enter high value: "; cin >> high;
                if (low > high) {
                    cout << "Invalid range: low must be <= high.\n";
                } else {
                    cout << "Values in [" << low << ", " << high << "]: ";
                    rangeQuery(root, low, high);
                    cout << "\n";
                }
                break;
            case 9:
                cout << (isBST(root) ? "The current tree is a BST.\n"
                                     : "The current tree is NOT a BST.\n");
                break;
            case 10:
                deletionDemonstrations();
                break;
            case 11:
                clearTree(root);
                root = NULL;
                cout << "Tree cleared.\n";
                break;
            case 12:
                validatorDemonstration();
                break;
            case 0:
                clearTree(root);
                root = NULL;
                cout << "Program ended.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
