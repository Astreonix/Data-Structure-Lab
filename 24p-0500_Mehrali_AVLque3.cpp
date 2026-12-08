// File: 24p-0500_Mehrali_AVLque3.cpp
// Task C: Level order (breadth-first) traversal of an AVL tree using a queue

#include <iostream>
#include <algorithm>
#include <queue>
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

    void levelOrder()
    {
        if (root == NULL)
        {
            cout << "Tree is empty.\n";
            return;
        }

        queue<Node*> q;
        q.push(root);

        cout << "Level order: ";

        while (!q.empty())
        {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }

        cout << endl;
    }
};

int main()
{
    AVL tree;

    // Worked example: insert these values in this exact order
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    tree.levelOrder();

    cout << "\nExpected output: 30 20 40 10 25 50\n";
    cout << "\nExplanation:\n";
    cout << "Level order visits the tree one level at a time, from left to right.\n";
    cout << "It shows the root and the nodes on each level, so we can see how\n";
    cout << "evenly the tree is arranged. Inorder only prints sorted values and\n";
    cout << "does not show the shape or balance of the tree.\n";

    return 0;
}
