#ifndef _BINARYSEARCHTREE_H
#define _BINARYSEARCHTREE_H

#include <utility>
#include <iostream>
#include "bsTree.h"
#include "linkBinaryTree.h"

namespace bstree {
    template<typename K, typename V>
    class binarySearchTree :public bsTree<const K, V>, public btree::linkBinaryTree<std::pair<const K, V>> {
    public:
        bool empty() const override {
            return this->_size == 0;
        }

        int size() const override {
            return this->_size;
        }

        std::pair<const K, V> *find(const K &key) const override {
            btree::binaryTreeNode<std::pair<const K, V>> *p = this->_root;

            while (p != NULL) {
                if (key == p->_elem.first) {
                    return &(p->_elem);
                }
                else if (key < p->_elem.first) {
                    p = p->leftChild;
                }
                else {
                    p = p->rightChild;
                }
            }

            return NULL;
        }

        void insert(const std::pair<const K, V> &elem) override {
            btree::binaryTreeNode<std::pair<const K, V>> *p = this->_root, *pre = NULL;

            while (p) {
                pre = p;

                if (elem.first == p->_elem.first) {
                    p->_elem.second = elem.second;
                    return;
                }
                else if (elem.first < p->_elem.first) {
                    p = p->leftChild;
                }
                else {
                    p = p->rightChild;
                }
            }

            btree::binaryTreeNode<std::pair<const K, V>> *newNode = new btree::binaryTreeNode<std::pair<const K, V>>(elem);
            if (this->_root == NULL) {
                this->_root = newNode;
            }
            else {
                if (elem.first < pre->_elem.first) {
                    pre->leftChild = newNode;
                }
                else {
                    pre->rightChild = newNode;
                }
            }

            (this->_size)++;
        }

        void erase(const K &key) override {
            btree::binaryTreeNode<std::pair<const K, V>> *p = this->_root, *pre = NULL;

            while (p != NULL && key != p->_elem.first) {
                pre = p;

                if (key < p->_elem.first) {
                    p = p->leftChild;
                }
                else {
                    p = p->rightChild;
                }
            }

            if (p == NULL) {
                return;
            }

            //情况一：被删除节点有两个子节点
            if (p->leftChild && p->rightChild) {
                // 寻找p的直接前驱(左子树的最右节点)
                btree::binaryTreeNode<std::pair<const K, V>> *s = p->leftChild, *ps = p;
                // 找到左子树的最右节点
                while (s->rightChild != NULL) {
                    ps = s;
                    s = s->rightChild;
                }

                // 创建新节点替代p，继承p的子节点
                btree::binaryTreeNode<std::pair<const K, V>> *q = new btree::binaryTreeNode<std::pair<const K, V>>(s->_elem, p->leftChild, p->rightChild);

                // 将新节点连接到原父节点
                if (pre == NULL) {
                    this->_root = q;// p是根节点
                }
                else if (p == pre->leftChild) {
                    pre->leftChild = q;
                }
                else {
                    pre->rightChild = q;
                }

                // 更新父节点指针
                if (ps == p) {
                    pre = q;// s是p的直接左子节点
                }
                else {
                    pre = ps; // 使用s的父节点
                }

                delete p;// 删除原节点
                p = s;// 将p指向s，以便后续删除处理
            }

            //情况2：被删除节点最多有一个子节点
            //保存子节点指针
            btree::binaryTreeNode<std::pair<const K, V>> *c;
            if (p->leftChild) {
                c = p->leftChild;
            }
            else {
                c = p->rightChild;
            }

            if (p == this->_root) {
                this->_root = c;
            }
            else {
                //将子节点连接到原父节点
                if (p == pre->leftChild) {
                    pre->leftChild = c;
                }
                else {
                    pre->rightChild = c;
                }
            }

            delete p;
            (this->_size)--;
        }

        void ascend() override {
            this->inOrder([](btree::binaryTreeNode<std::pair<const K, V>> *e) {
                if (e) {
                    std::cout << e->_elem.first << " " << e->_elem.second << std::endl;
                }
            });
        }
    };
}

#endif // !_BINARYSEARCHTREE_H
