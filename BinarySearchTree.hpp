#ifndef BinarySearchTree_hpp
#define BinarySearchTree_hpp

#include <iostream>
using namespace std;

template <typename K, typename V>
class BinarySearchTree
{
private:
    struct Node
    {
        K key;
        V value;
        Node* left;
        Node* right;
        Node(K k, V v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    
    Node* insert(Node* node, K key, V value)
    {
        if(node == nullptr)
        {
            return new Node(key, value);
        }

        if(key < node->key)
        {
            node->left = insert(node->left, key, value);
        }
        else if(key > node->key)
        {
            node->right = insert(node->right, key, value);
        }
        else
        {
            node->value = value;
        }
        return node;
    }
    
    Node* search(Node* node, K key)
    {
        if(node == nullptr || node->key == key)
        {
            return node;
        }

        if(key < node->key)
        {
            return search(node->left, key);
        }
        else
        {
            return search(node->right, key);
        }
    }
    
    void deleteTree(Node* node)
    {
        if(node != nullptr)
        {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree()
    {
        deleteTree(root);
    }

    void insert(K key, V value)
    {
        root = insert(root, key, value);
    }

    V find(K key)
    {
        Node* result = search(root, key);
        if(result != nullptr)
        {
            return result->value;
        }
        return V();
    }
};

#endif