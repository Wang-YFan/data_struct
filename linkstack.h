#ifndef _LINKSTACK_H
#define _LINKSTACK_H

#include "stack.h"
#include <iostream>

template<typename T>
class linkNode {
public:
    T _elem;
    linkNode<T> *_next;

    linkNode() {}
    linkNode(const T &elem) {
        _elem = elem;
        _next = NULL;
    }
    linkNode(const T &elem, linkNode<T> *next) {
        _elem = elem;
        _next = next;
    }
};

template<typename T>
class linkStack :public Stack<T> {
public:
    linkStack() {
        _head = new linkNode<T>();//会调用构造函数 导致栈里面多一个0 push的时候new比较好
        _head->_next = NULL;
        _size = 0;
    }

    ~linkStack() {
        while (_head) {
            linkNode<T> *ptr = _head->_next;
            delete _head;
            _head = ptr;
        }
    }

    bool empty() const override {
        return _size == 0;
    }

    int size() const override {
        return _size;
    }

    T &top() override {
        if (_size == 0) {
            throw std::runtime_error("null point error");
        }

        return _head->_elem;
    }

    void pop() override {
        if (_size == 0) {
            throw std::runtime_error("null point error");
        }
        linkNode<T> *ptr = _head->_next;
        delete _head;
        _head = ptr;
        _size--;
    }

    void push(const T &elem) {
        linkNode<T> *p = new linkNode<T>(elem);
        p->_next = _head;
        _head = p;
        _size++;
    }

    void output(std::ostream &out) const {
        for (linkNode<T> *ptr = _head; ptr != NULL; ptr = ptr->_next) {
            out << ptr->_elem << " ";
        }
    }

    friend std::ostream &operator<<(std::ostream &out, const linkStack<T> &x) {
        x.output(out);
        return out;
    }

private:
    linkNode<T> *_head;
    int _size;
};

#endif // !_LINKSTACK_H
