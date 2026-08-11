#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *left, *right;

    Node(int value)
    {
        data = value;
        left = right = NULL;
    }
};

class BST
{
    Node *root;

    // Insert
    Node* insert(Node *root, int value)
    {
        if (root == NULL)
            return new Node(value);

        if (value < root->data)
            root->left = insert(root->left, value);
        else
            root->right = insert(root->right, value);

        return root;
    }

    // Search
    bool search(Node *root, int value)
    {
        if (root == NULL)
            return false;

        if (root->data == value)
            return true;

        if (value < root->data)
            return search(root->left, value);
        else
            return search(root->right, value);
    }

    // In-order
    void inOrder(Node *root)
    {
        if (root == NULL)
            return;

        inOrder(root->left);
        cout << root->data << " ";
        inOrder(root->right);
    }

    // Pre-order
    void preOrder(Node *root)
    {
        if (root == NULL)
            return;

        cout << root->data << " ";
        preOrder(root->left);
        preOrder(root->right);
    }

    // Post-order
    void postOrder(Node *root)
    {
        if (root == NULL)
            return;

        postOrder(root->left);
        postOrder(root->right);
        cout << root->data << " ";
    }

    // Find smallest node
    Node* minimum(Node *root)
    {
        while (root->left != NULL)
            root = root->left;

        return root;
    }

    // Delete
    Node* deleteNode(Node *root, int value)
    {
        if (root == NULL)
            return NULL;

        if (value < root->data)
            root->left = deleteNode(root->left, value);

        else if (value > root->data)
            root->right = deleteNode(root->right, value);

        else
        {
            if (root->left == NULL)
            {
                Node *temp = root->right;
                delete root;
                return temp;
            }

            if (root->right == NULL)
            {
                Node *temp = root->left;
                delete root;
                return temp;
            }

            Node *temp = minimum(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }

        return root;
    }

    // Memory cleanup
    void destroy(Node *root)
    {
        if (root == NULL)
            return;

        destroy(root->left);
        destroy(root->right);
        delete root;
    }

public:

    BST()
    {
        root = NULL;
    }

    void insert(int value)
    {
        root = insert(root, value);
    }

    void searchValue(int value)
    {
        if (search(root, value))
            cout << value << " is found";
        else
            cout << value << " is not found";
    }

    void deleteValue(int value)
    {
        root = deleteNode(root, value);
    }

    void display()
    {
        cout << "In-order: ";
        inOrder(root);

        cout << "\nPre-order: ";
        preOrder(root);

        cout << "\nPost-order: ";
        postOrder(root);
    }

    ~BST()
    {
        destroy(root);
    }
};

int main()
{
    BST tree;

    // Insert
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    // Traversals
    tree.display();

    // Search
    cout << "\n\nSearch: ";
    tree.searchValue(40);

    // Delete
    tree.deleteValue(30);

    cout << "\n\nAfter deleting 30:\n";
    tree.display();

    return 0;
}