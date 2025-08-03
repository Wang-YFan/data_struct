#ifndef _BINARYTREENODE_H
#define _BINARYTREENODE_H

namespace btree {
    template<typename T>
    class binaryTreeNode {
    public:
        T _elem;
        binaryTreeNode<T> *leftChild, *rightChild;

        binaryTreeNode() {
            leftChild = rightChild = nullptr;
        }

        binaryTreeNode(const T &elem) :_elem(elem) {
            leftChild = rightChild = nullptr;
        }

        binaryTreeNode(const T &elem, binaryTreeNode<T> *otherLeftChild, binaryTreeNode<T> *otherRightChild) :_elem(elem) {
            leftChild = otherLeftChild;
            rightChild = otherRightChild;
        }
    };
}

#endif // !_BINARYTREENODE_H
