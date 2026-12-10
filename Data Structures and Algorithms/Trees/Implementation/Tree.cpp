#include "Tree.hpp"

Tree::Tree()
    : count(0), root(nullptr)
{
}

Tree::Tree(const Tree &other)
    : root(copy(other.root)), count(other.count)
{
}

Tree &Tree::operator=(const Tree &other)
{
    if (this != &other)
    {
        Node *newRoot = copy(other.root);
        clear(root);
        root = newRoot;
        count = other.count;
    }

    return *this;
}

Tree::~Tree()
{
    clear(root);
}

void Tree::insert(int val)
{
    insert(root, val);
}

bool Tree::contains(int val)
{
    return contains(root, val);
}

void Tree::remove(int val)
{
    remove(root, val);
}

int Tree::findMin() const
{
    if (root == nullptr)
        return -1;

    const Node *minNode = findMin(root);

    return minNode->data;
}

int Tree::findMax() const
{
    if (root == nullptr)
        return -1;

    const Node *maxNode = findMax(root);

    return maxNode->data;
}

int Tree::height() const
{
    return height(root);
}

void Tree::clear()
{
    clear(root);
    this->count = 0;
}

void Tree::printInOrder() const
{
    printInOrder(root);
}

void Tree::clear(Node *&node)
{
    if (node == nullptr)
        return;

    // we need to clear it postfix, because we wont be able to do so otherwise, because we will lose conection to the "Father"
    clear(node->left);
    clear(node->right);
    delete node;
    node = nullptr;
}

Tree::Node *Tree::copy(const Node *node)
{
    if (node == nullptr)
        return nullptr;

    Node *copyNode = new (std::nothrow) Node(node->data);
    if (!copyNode)
    {
        delete copyNode;
        copyNode = nullptr;
        throw std::bad_alloc();
    }

    copyNode->left = copy(node->left);
    copyNode->right = copy(node->right);

    return copyNode;
}

void Tree::insert(Node *&node, int val)
{
    if (node == nullptr)
    {
        node = new Node(val);
        count++;
        return;
    }

    if (val > node->data)
    {
        insert(node->right, val);
    }
    else if (val < node->data)
    {
        insert(node->left, val);
    }
}

void Tree::remove(Node *&node, int val)
{
    if (node == nullptr)
        return;

    if (val > node->data)
        remove(node->right, val);
    else if (val < node->data)
        remove(node->left, val);
    else
    {
        if (node->left == nullptr)
        {
            Node *temp = node->right;
            delete node;
            node = temp;
            count--;
        }
        else if (node->right == nullptr)
        {
            Node *temp = node->left;
            delete node;
            node = temp;
            count--;
        }
        else
        {
            const Node *successor = findMin(node->right);
            node->data = successor->data;
            remove(node->right, successor->data);
        }
    }
}

bool Tree::contains(const Node *node, int val) const
{
    if (node == nullptr)
        return false;

    if (val > node->data)
    {
        contains(node->right, val);
    }
    else if (val < node->data)
    {
        contains(node->left, val);
    }

    return true;
}

const Tree::Node *Tree::findMin(const Node *node) const
{
    if (node == nullptr)
        return nullptr;
    if (node->left == nullptr)
        return node;

    return findMin(node->left);
}

const Tree::Node *Tree::findMax(const Node *node) const
{
    if (node == nullptr)
        return nullptr;
    if (node->right == nullptr)
        return node;

    return findMax(node->right);
}

int Tree::height(const Node *node) const
{
    if (node == nullptr)
        return 0;

    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    return 1 + std::max(leftHeight, rightHeight);
}

void Tree::printInOrder(const Node *node) const
{
    if (node == nullptr)
        return;

    printInOrder(node->left);
    std::cout << node->data << " ";
    printInOrder(node->right);
}
