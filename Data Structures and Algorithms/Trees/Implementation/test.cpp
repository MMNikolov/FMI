#include "Tree.hpp"
#include <iostream>
#include <stdexcept>

int passed = 0;
int failed = 0;

void check(bool condition, const char *testName)
{
    if (condition)
    {
        std::cout << "[PASS] " << testName << '\n';
        passed++;
    }
    else
    {
        std::cout << "[FAIL] " << testName << '\n';
        failed++;
    }
}

int main()
{
    // 1. Empty tree checks
    Tree t;
    check(t.empty(), "New tree is empty");
    check(t.size() == 0, "New tree size is 0");
    check(!t.contains(10), "Empty tree does not contain 10");
    t.remove(10); // Should not crash
    t.clear();    // Should not crash

    bool threw = false;
    try
    {
        t.findMin();
    }
    catch (const std::runtime_error &)
    {
        threw = true;
    }
    check(threw, "findMin throws on empty tree");

    threw = false;
    try
    {
        t.findMax();
    }
    catch (const std::runtime_error &)
    {
        threw = true;
    }
    check(threw, "findMax throws on empty tree");

    // 2. Insert, duplicates, contains, min, max, height
    int vals[] = {50, 30, 70, 20, 40, 60, 80, 65};
    for (int v : vals)
    {
        t.insert(v);
    }
    check(!t.empty(), "Tree is not empty after inserts");
    check(t.size() == 8, "Tree size is 8 after inserts");

    t.insert(50);
    t.insert(30);
    check(t.size() == 8, "Duplicates are ignored");

    bool allFound = true;
    for (int v : vals)
    {
        if (!t.contains(v))
            allFound = false;
    }
    check(allFound, "All inserted values are found");
    check(!t.contains(99), "Missing value 99 is not found");
    check(t.findMin() == 20, "findMin returns 20");
    check(t.findMax() == 80, "findMax returns 80");
    check(t.height() == 4, "height returns 4 (change to 3 if counting edges)");

    std::cout << "\nIn-order (expect 20 30 40 50 60 65 70 80): ";
    t.printInOrder();
    std::cout << '\n';

    // 3. Remove cases
    t.remove(999);
    check(t.size() == 8, "Removing non-existent value keeps size 8");

    t.remove(20); // Leaf
    check(!t.contains(20) && t.size() == 7 && t.findMin() == 30, "Remove leaf (20)");

    t.remove(60); // One child (65)
    check(!t.contains(60) && t.contains(65) && t.size() == 6, "Remove node with 1 child (60)");

    t.remove(50); // Two children (root)
    check(!t.contains(50) && t.size() == 5, "Remove root with 2 children (50)");
    check(t.contains(30) && t.contains(40) && t.contains(65) && t.contains(70) && t.contains(80),
          "Remaining nodes intact after root removal");

    // 4. Rule of 3: Copy constructor (deep copy)
    Tree copyTree(t);
    check(copyTree.size() == t.size(), "Copy constructor copies size");
    copyTree.insert(100);
    copyTree.remove(30);
    check(!t.contains(100) && t.contains(30), "Deep copy: modifying copy does not affect original");

    // 5. Rule of 3: Assignment operator & self-assignment
    Tree assignedTree;
    assignedTree.insert(1);
    assignedTree.insert(2);
    assignedTree = t;
    check(assignedTree.size() == t.size() && !assignedTree.contains(1) && assignedTree.contains(70),
          "Assignment operator replaces old data");

    assignedTree = assignedTree;
    check(assignedTree.size() == t.size() && assignedTree.contains(70),
          "Self-assignment keeps tree intact");

    // 6. Clear and reuse
    t.clear();
    check(t.empty() && t.size() == 0 && !t.contains(70), "Clear empties the tree");

    t.insert(42);
    check(t.size() == 1 && t.findMin() == 42 && t.findMax() == 42, "Tree works after clear");

    std::cout << "\nResults: " << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}