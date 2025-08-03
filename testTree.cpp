#include "linkBinaryTree.h"
#include "binarySearchTree.h"
#include "btree.h"
#include <iostream>
#include <utility>

void printNode(btree::binaryTreeNode<int> *e) {
    std::cout << e->_elem << " ";
}

int main() {
    /*btree::linkBinaryTree<int> a, x, y, z;
    bstree::binarySearchTree<int, int> t;*/
    btree::BTree<int> b1;
    /*std::pair<int, int>p1(1, 1);
    std::pair<int, int>p2(2, 2);
    std::pair<int, int>p3(3, 3);
    std::pair<int, int>p4(4, 4);
    std::pair<int, int>p5(5, 5);*/
    /*y.makeTree(1, a, a);
    z.makeTree(2, a, a);
    x.makeTree(3, y, z);
    y.makeTree(4, x, a);
    std::cout << "Number of nodes = ";
    std::cout << y.size() << std::endl;
    std::cout << "height = ";
    std::cout << y.height() << std::endl;

    std::cout << "preOrder output: ";
    y.preOrder(printNode);

    std::cout << std::endl << "inOrder output: ";
    y.inOrder(printNode);

    std::cout << std::endl << "postOrder output: ";
    y.postOrder(printNode);*/

    /*t.insert(p1);
    t.insert(p3);
    t.insert(p5);
    t.insert(p4);
    t.insert(p2);
    t.erase(2);
    t.ascend();*/

    b1.insert(5);
    b1.insert(3);
    b1.insert(2);
    b1.insert(4);

    std::cout << b1.size() << std::endl;
    b1.inOrder();

    return 0;
}