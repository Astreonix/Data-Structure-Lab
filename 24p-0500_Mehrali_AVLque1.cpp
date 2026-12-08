// File: 24p-0500_Mehrali_AVLque1.cpp
// Task A: AVL-based student roll number index

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Node
{
    int roll;
    string name;
    int height;
    Node* left;
    Node* right;

    Node(int r, string n)
    {
        roll = r;
        name = n;
        height = 1;
        left = right = NULL;
    }
};

class AVL
{
private:
    Node* root;

    int getHeight(Node* node)
    {
        if (node == NULL)
            return 0;
        return node->height;
    }

    int getBalance(Node* node)
    {
        if (node == NULL)
            return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(Node* node)
    {
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));
    }

    Node* rightRotate(Node* y)
    {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* leftRotate(Node* x)
    {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insertNode(Node* node, int roll, string name)
    {
        if (node == NULL)
            return new Node(roll, name);

        if (roll < node->roll)
            node->left = insertNode(node->left, roll, name);
        else if (roll > node->roll)
            node->right = insertNode(node->right, roll, name);
        else
        {
            cout << "Roll number already exists: " << roll << endl;
            return node;
        }

        updateHeight(node);
        int balance = getBalance(node);

        // Left-Left case
        if (balance > 1 && roll < node->left->roll)
            return rightRotate(node);

        // Right-Right case
        if (balance < -1 && roll > node->right->roll)
            return leftRotate(node);

        // Left-Right case
        if (balance > 1 && roll > node->left->roll)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right-Left case
        if (balance < -1 && roll < node->right->roll)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* minimumNode(Node* node)
    {
        Node* current = node;
        while (current != NULL && current->left != NULL)
            current = current->left;
        return current;
    }

    Node* deleteNode(Node* node, int roll)
    {
        if (node == NULL)
            return NULL;

        if (roll < node->roll)
            node->left = deleteNode(node->left, roll);
        else if (roll > node->roll)
            node->right = deleteNode(node->right, roll);
        else
        {
            // Node has zero or one child
            if (node->left == NULL || node->right == NULL)
            {
                Node* child;

                if (node->left != NULL)
                    child = node->left;
                else
                    child = node->right;

                delete node;
                return child;
            }
            // Node has two children
            else
            {
                Node* successor = minimumNode(node->right);
                node->roll = successor->roll;
                node->name = successor->name;
                node->right = deleteNode(node->right, successor->roll);
            }
        }

        if (node == NULL)
            return NULL;

        updateHeight(node);
        int balance = getBalance(node);

        // Left-Left case
        if (balance > 1 && getBalance(node->left) >= 0)
            return rightRotate(node);

        // Left-Right case
        if (balance > 1 && getBalance(node->left) < 0)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right-Right case
        if (balance < -1 && getBalance(node->right) <= 0)
            return leftRotate(node);

        // Right-Left case
        if (balance < -1 && getBalance(node->right) > 0)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* searchNode(Node* node, int roll)
    {
        if (node == NULL || node->roll == roll)
            return node;

        if (roll < node->roll)
            return searchNode(node->left, roll);

        return searchNode(node->right, roll);
    }

    void inorder(Node* node)
    {
        if (node == NULL)
            return;

        inorder(node->left);
        cout << node->roll << " - " << node->name << endl;
        inorder(node->right);
    }

    void preorder(Node* node)
    {
        if (node == NULL)
            return;

        cout << node->roll << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void destroyTree(Node* node)
    {
        if (node == NULL)
            return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    AVL()
    {
        root = NULL;
    }

    ~AVL()
    {
        destroyTree(root);
    }

    void insert(int roll, string name)
    {
        root = insertNode(root, roll, name);
    }

    void search(int roll)
    {
        Node* result = searchNode(root, roll);

        if (result == NULL)
            cout << "Record not found.\n";
        else
            cout << "Found: " << result->roll << " - " << result->name << endl;
    }

    void remove(int roll)
    {
        if (searchNode(root, roll) == NULL)
        {
            cout << "Roll number not found. Nothing deleted.\n";
            return;
        }

        root = deleteNode(root, roll);
        cout << "Record deleted: " << roll << endl;
    }

    void printInorder()
    {
        cout << "\nRecords in sorted order:\n";
        inorder(root);
    }

    void printReport()
    {
        cout << "\nAVL report after sorted insertions:\n";

        if (root == NULL)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "Root roll number: " << root->roll << endl;
        cout << "Tree height (leaf = 1): " << getHeight(root) << endl;
        cout << "Preorder: ";
        preorder(root);
        cout << endl;
    }
};

int main()
{
    AVL students;

    // 12 records inserted in sorted order (BST killer case)
    students.insert(101, "Ali");
    students.insert(102, "Sara");
    students.insert(103, "Ahmed");
    students.insert(104, "Ayesha");
    students.insert(105, "Hamza");
    students.insert(106, "Zain");
    students.insert(107, "Hira");
    students.insert(108, "Usman");
    students.insert(109, "Fatima");
    students.insert(110, "Bilal");
    students.insert(111, "Maryam");
    students.insert(112, "Omar");

    students.printReport();
    students.printInorder();

    cout << "\nSearching for roll number 106:\n";
    students.search(106);

    cout << "\nDeleting roll number 106:\n";
    students.remove(106);
    students.printInorder();

    return 0;
}
