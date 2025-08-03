#ifndef _BINARYTREE_H
#define _BINARYTREE_H

#include <functional>

namespace btree {
    //二叉树抽象类
    template<typename T>
    class binaryTree {
    public:
        virtual ~binaryTree() {}
        virtual bool empty() const = 0;
        virtual int size() const = 0;
        virtual void preOrder(std::function<void(T *)>) = 0;
        //等价于
        //virtual void preOrder(void(*f)(T *)) = 0;
        virtual void inOrder(std::function<void(T *)>) = 0;
        virtual void postOrder(std::function<void(T *)>) = 0;
        virtual void levelOrder(std::function<void(T *)>) = 0;//层次遍历
    };
}

#endif // !_BINARYTREE_H
