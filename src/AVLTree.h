
#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "ATMRecord.h"
#include <iostream>
#include <algorithm>
using namespace std;

class AVLTree
{
private:

    struct Node
    {
        ATMRecord data;
        Node* left;
        Node* right;
        int height;

        Node(const ATMRecord& atm)
        {
            data = atm;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    Node* root;

    int getHeight(Node* node)
    {
        return node ? node->height : 0;
    }

    int getBalance(Node* node)
    {
        return node ? getHeight(node->left)
                    - getHeight(node->right) : 0;
    }

    void updateHeight(Node* node)
    {
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));
    }

    Node* rotateRight(Node* y)
    {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* rotateLeft(Node* x)
    {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insertNode(Node* node, const ATMRecord& atm)
    {
        if (node == nullptr)
            return new Node(atm);

        if (atm.atm_id < node->data.atm_id)
            node->left = insertNode(node->left, atm);

        else if (atm.atm_id > node->data.atm_id)
            node->right = insertNode(node->right, atm);

        else
            return node;

        updateHeight(node);

        int balance = getBalance(node);

        // Left Left case
        if (balance > 1 &&
            atm.atm_id < node->left->data.atm_id)
            return rotateRight(node);

        // Right Right case
        if (balance < -1 &&
            atm.atm_id > node->right->data.atm_id)
            return rotateLeft(node);

        // Left Right case
        if (balance > 1 &&
            atm.atm_id > node->left->data.atm_id)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Right Left case
        if (balance < -1 &&
            atm.atm_id < node->right->data.atm_id)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* searchNode(Node* node, int id) const
    {
        if (node == nullptr || node->data.atm_id == id)
            return node;

        if (id < node->data.atm_id)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    void inorder(Node* node) const
    {
        if (node == nullptr)
            return;

        inorder(node->left);

        cout << "ATM ID: " << node->data.atm_id
             << " | Cash: " << node->data.cash_balance
             << " | Zone: " << node->data.branch_zone
             << " | Status: " << node->data.status
             << endl;

        inorder(node->right);
    }

    void destroy(Node* node)
    {
        if (node == nullptr)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:

    AVLTree()
    {
        root = nullptr;
    }

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const ATMRecord& atm)
    {
        root = insertNode(root, atm);
    }

    bool search(int id, ATMRecord& result) const
    {
        Node* found = searchNode(root, id);

        if (found == nullptr)
            return false;

        result = found->data;
        return true;
    }

    
bool updateCashBalance(int id, double newBalance)
{
    Node* found = searchNode(root, id);

    if (found == nullptr)
        return false;

    found->data.cash_balance = newBalance;

    if (newBalance < 5000)
        found->data.status = "Refill_Required";
    else if (newBalance < 15000)
        found->data.status = "Low_Cash";
    else
        found->data.status = "Active";

    return true;
}

    void displayInOrder() const
    {
        if (root == nullptr)
        {
            cout << "AVL Tree is empty." << endl;
            return;
        }

        cout << "\nATM RECORDS SORTED BY ID\n";
        inorder(root);
    }

    ~AVLTree()
    {
        destroy(root);
    }
};

#endif
