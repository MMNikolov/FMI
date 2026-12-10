#ifndef TREE_HPP
#define TREE_HPP

#include <iostream>
#include <exception>

class Tree
{
public:
    //ordinary constructor
    Tree();

    //copy constructor
    Tree(const Tree& other);
    Tree& operator=(const Tree& other);

    //destructor
    ~Tree();

    void insert(int val);
    bool contains(int val);
    void remove(int val);

    int findMin() const;
    int findMax() const;
    int height() const;

    size_t size() const { return count; }
    bool empty() const { return count == 0; }
    void clear();

    void printInOrder() const;

private:
    struct Node
    {
        int data;
        Node* left;
        Node* right;

        Node(int val) : data(val), left(nullptr), right(nullptr) {};
    };
    
    Node* root;
    size_t count;

private:
    void clear(Node*& node);
    Node* copy(const Node* node);
    void insert(Node*& node, int val);
    void remove(Node*& node, int val);
    bool contains(const Node* node, int val) const;
    const Node* findMin(const Node* node) const;
    const Node* findMax(const Node* node) const;
    int height(const Node* node) const;
    void printInOrder(const Node* node) const;
};

#endif // TREE_HPP