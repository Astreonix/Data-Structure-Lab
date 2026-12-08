// File: 24p-0500_Mehrali_AVLque2.cpp
// Task B: Compare a normal BST with an AVL tree using 1,000 sorted values

#include <iostream>
#include <algorithm>
using namespace std;

struct Node
{
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int value)
    {
        data = value;
        height = 1;
        left = right = NULL;
    }
};

// -------------------- Plain Binary Search Tree --------------------

class BST
{
private:
    Node* root;

    Node* insertNode(Node* node, int value)
    {
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);

        return node;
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
    BST()
    {
        root = NULL;
    }

    ~BST()
    {
        destroyTree(root);
    }

    void insert(int value)
    {
        root = insertNode(root, value);
    }

    int searchAndCount(int value)
    {
        int visited = 0;
        Node* current = root;

        while (current != NULL)
        {
            visited++;

            if (current->data == value)
                return visited;
            else if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        return visited;
    }
};

// -------------------------- AVL Tree ------------------------------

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

    Node* insertNode(Node* node, int value)
    {
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);
        else
            return node;

        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1 && value < node->left->data)
            return rightRotate(node);                 // LL

        if (balance < -1 && value > node->right->data)
            return leftRotate(node);                  // RR

        if (balance > 1 && value > node->left->data)  // LR
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && value < node->right->data) // RL
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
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

    void insert(int value)
    {
        root = insertNode(root, value);
    }

    int searchAndCount(int value)
    {
        int visited = 0;
        Node* current = root;

        while (current != NULL)
        {
            visited++;

            if (current->data == value)
                return visited;
            else if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        return visited;
    }
};

int main()
{
    BST normalTree;
    AVL avlTree;

    // Insert the same 1,000 sorted values into both trees
    for (int i = 1; i <= 1000; i++)
    {
        normalTree.insert(i);
        avlTree.insert(i);
    }

    // Search for the largest value
    int bstVisited = normalTree.searchAndCount(1000);
    int avlVisited = avlTree.searchAndCount(1000);

    cout << "Search target: 1000\n";
    cout << "Number of values inserted: 1000\n\n";

    cout << "----------------------------------------\n";
    cout << "Tree Type          Nodes Visited\n";
    cout << "----------------------------------------\n";
    cout << "Plain BST          " << bstVisited << endl;
    cout << "AVL Tree           " << avlVisited << endl;
    cout << "----------------------------------------\n";

    cout << "\nExplanation:\n";
    cout << "The plain BST receives values in increasing order. Each new value\n";
    cout << "becomes the right child of the previous value, so the tree becomes\n";
    cout << "like a linked list. To find 1000, the search must visit all 1000 nodes.\n";
    cout << "The AVL tree checks its balance after each insertion and performs\n";
    cout << "rotations when needed. This keeps its height small, so the search\n";
    cout << "visits far fewer nodes than the plain BST.\n";

    return 0;
}
