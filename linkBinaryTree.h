#ifndef _LINKBINARYTREE_H
#define _LINKBINARYTREE_H

#include "binaryTree.h"
#include "binaryTreeNode.h"
#include "linkstack.h"
#include <queue>
#include <functional>

namespace btree {
    template<typename T>
    class linkBinaryTree : public binaryTree<binaryTreeNode<T>> {
    public:
        linkBinaryTree() {
            _root = nullptr;
            _size = 0;
        }

        ~linkBinaryTree() {
            erase();
        }

        void makeTree(const T &elem, linkBinaryTree<T> &left = nullptr, linkBinaryTree<T> &right = nullptr) {
            _root = new binaryTreeNode<T>(elem, left._root, right._root);
            _size = 1 + left._size + right._size;

            left._root = right._root = NULL;
            left._size = right._size = 0;
        }

        bool empty() const override {
            return _size == 0;
        }

        int size() const override {
            return _size;
        }

        void preOrder(std::function<void(binaryTreeNode<T> *)> visit) override {
            if (_root == NULL) {
                return;
            }

            _visit = visit;

            linkStack<binaryTreeNode<T> *> ls;
            binaryTreeNode<T> *ptr = NULL;

            ls.push(_root);

            while (!ls.empty()) {
                ptr = ls.top();
                ls.pop();
                visit(ptr);

                if (ptr->rightChild != NULL)
                    ls.push(ptr->rightChild);

                if (ptr->leftChild != NULL)
                    ls.push(ptr->leftChild);
            }
        }

        void inOrder(std::function<void(binaryTreeNode<T> *)> visit) override {
            if (_root == NULL) {
                return;
            }

            _visit = visit;

            linkStack<binaryTreeNode<T> *> ls;
            binaryTreeNode<T> *ptr = _root;

            while (ptr != NULL || !ls.empty()) {
                if (ptr) {
                    ls.push(ptr);
                    ptr = ptr->leftChild;
                }
                else {
                    ptr = ls.top();
                    ls.pop();
                    _visit(ptr);

                    ptr = ptr->rightChild;
                }
            }
        }

        void postOrder(std::function<void(binaryTreeNode<T> *)> visit) override {
            if (_root == NULL) {
                return;
            }

            _visit = visit;
            linkStack<binaryTreeNode<T> *> ls;

            ls.push(_root);

            binaryTreeNode<T> *pre = NULL;
            binaryTreeNode<T> *cur = NULL;

            while (!ls.empty()) {
                cur = ls.top();

                // 判断是否可以访问当前节点：
                // 1. 当前节点是叶子节点（左右子节点都为空）
                // 2. 前一个访问的节点是当前节点的子节点（子树已访问完毕）
                if ((cur->leftChild == NULL && cur->rightChild == NULL) ||
                    (pre != NULL && (pre == cur->leftChild || pre == cur->rightChild))) {
                    ls.pop();
                    _visit(cur);
                    pre = cur;
                }
                else {
                    // 将右左子节点入栈（顺序重要：先右后左）
                    if (cur->rightChild) {
                        ls.push(cur->rightChild);
                    }
                    if (cur->leftChild) {
                        ls.push(cur->leftChild);
                    }
                }
            }
        }

        void levelOrder(std::function<void(binaryTreeNode<T> *)> visit) override {
            if (_root == NULL) {
                return;
            }

            _visit = visit;
            binaryTreeNode<T> *ptr;
            std::queue<binaryTreeNode<T> *> q;

            q.push(_root);

            while (!q.empty()) {
                ptr = q.front();
                q.pop();
                _visit(ptr);

                if (ptr->leftChild) {
                    q.push(ptr->leftChild);
                }
                if (ptr->rightChild) {
                    q.push(ptr->rightChild);
                }
            }
        }

        int height() const {
            return height(_root);
        }

        void erase() {
            postOrder(dispose);
            _root = NULL;
            _size = 0;
        }

    protected:
        binaryTreeNode<T> *_root;
        int _size;
        static std::function<void(binaryTreeNode<T> *)> _visit;
        static void dispose(binaryTreeNode<T> *t) { delete t; }
        static int height(binaryTreeNode<T> *t);
    };

    //静态成员初始化
    template<typename T>
    std::function<void(binaryTreeNode<T> *)> linkBinaryTree<T>::_visit;

    template<typename T>
    int linkBinaryTree<T>::height(binaryTreeNode<T> *t) {
        if (t == NULL) {
            return 0;
        }

        int h1 = height(t->leftChild);
        int h2 = height(t->rightChild);

        return 1 + ((h1 > h2) ? h1 : h2);
    }
}

#endif // !_LINKBINARYTREE_H
