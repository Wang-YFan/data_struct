#ifndef  _BSTREE_H
#define  _BSTREE_H

#include <iostream>

namespace bstree {
    template<typename K, typename V>
    class bsTree {
    public:
        virtual ~bsTree() {}
        virtual bool empty() const = 0;
        virtual int size() const = 0;
        virtual std::pair<const K, V> *find(const K &) const = 0;
        virtual void erase(const K &) = 0;
        virtual void insert(const std::pair<const K, V> &) = 0;
        virtual void ascend() = 0;
    };
}

#endif // ! _BSTREE_H
