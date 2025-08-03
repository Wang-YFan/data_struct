#ifndef _CHAINLIST_H
#define _CHAINLIST_H

#include "linerList.h"
#include <iostream>

template<typename T>
class chainNode {
public:
    T _elem;
    chainNode<T> *_next;

    chainNode() {}
    chainNode(const T &elem) {
        _elem = elem;
        _next = NULL;
    }
    chainNode(const T &elem, chainNode<T> *next) {
        _elem = elem;
        _next = next;
    }
};

template<typename T>
class chainList : public linearList<T> {
public:
    chainList() {
        _head = NULL;
        _size = 0;
    }

    chainList(const chainList<T> &other) {//复制构造函数
        _size = other._size;

        if (_size == 0) {
            _head = NULL;
            return;
        }

        chainNode<T> *othead = other._head;
        _head = new chainNode<T>(othead->_elem);
        chainNode<T> *ptr = _head;
        othead = othead->_next;

        while (othead != NULL) {
            ptr->_next = new chainNode<T>(othead->_elem);
            ptr = ptr->_next;
            othead = othead->_next;
        }

        ptr->_next = NULL;
    }

    ~chainList() {
        while (_head != NULL) {
            chainNode<T> *nextnode = _head->_next;
            delete _head;
            _head = nextnode;
        }
    }

    bool empty() const override {
        return _size == 0;
    }

    int size() const override {
        return _size;
    }

    T &get(int index) const override {
        if (index <= 0 || index > _size) {
            throw std::out_of_range("index error");
        }

        chainNode<T> *ptr = _head;

        for (int i = 1; i < index; i++) {
            ptr = ptr->_next;
        }

        return ptr->_elem;
    }

    int indexOf(const T &elem) const override {
        chainNode<T> *ptr = _head;
        int index = 1;

        while (ptr != nullptr && ptr->_elem != elem) {
            ptr = ptr->_next;
            index++;
        }

        return (ptr != nullptr) ? index : -1;
    }

    bool erase(int index) override {
        if (index <= 0 || index > _size) {
            throw std::out_of_range("index error");
        }

        chainNode<T> *ptr = _head;
        chainNode<T> *delnode;

        if (index == 1) {
            delnode = _head;
            _head = _head->_next;
        }
        else {
            for (int i = 1; i < index + 1; i++) {
                ptr = ptr->_next;
            }

            delnode = ptr->_next;
            ptr->_next = ptr->_next->_next;
        }

        delete delnode;
        _size--;

        return true;
    }

    bool insert(int index, const T &elem) {
        if (index <= 0 || index > _size + 1) {
            throw std::out_of_range("index error");
        }

        chainNode<T> *ptr = _head;
        chainNode<T> *newnode = new chainNode<T>(elem);

        if (index == 1) {
            _head = new chainNode<T>();
            newnode->_next = _head;
            _head = newnode;
        }
        else {
            for (int i = 1; i < index - 1; i++) {
                ptr = ptr->_next;
            }

            newnode->_next = ptr->_next;
            ptr->_next = newnode;
        }

        _size++;
        return true;
    }

    T &front() {
        if (!_head) {
            throw std::invalid_argument("NULL Ptr Exception");
        }

        return _head->_elem;
    }

    void push_front(const T &elem) {
        chainNode<T> node(elem);

        if (!_head) {
            _head = &node;
        }
        else {
            node._next = _head;
            _head = &node;
        }
        _size++;
    }

    void pop_front() {
        if (!_head) {
            throw std::invalid_argument("NULL Ptr Exception");
        }

        chainNode<T> *ptr = _head;

        _head = ptr->_next;

        delete ptr;

        _size--;
    }

    void output(std::ostream &out) const {
        for (chainNode<T> *curnode = _head; curnode != NULL; curnode = curnode->_next) {
            out << curnode->_elem << " ";
        }
    }

    friend std::ostream &operator<<(std::ostream &out, const chainList<T> &x) {
        x.output(out);
        return out;
    }

public:
    class iterator {
    public:
        iterator(chainNode<T> *node = NULL) {
            _node = node;
        }

        /*T &operator *()const {
            return _node->elem;
        }

        T *operator->() {
            return &_node->_elem;
        }*/

        iterator &operator++() {//前置++
            _node = _node->_next;
            return *this;
        }

        iterator &operator++(int) {//后置++
            iterator old = *this;
            _node = _node->_next;
            return old;
        }

        bool operator!=(const iterator right) const {
            return _node != right._node;
        }

        bool operator==(const iterator right) const {
            return _node == right._node;
        }

    protected:
        chainNode<T> *_node;
    };

    iterator begin() {
        return iterator(_head);
    }

    iterator end() {
        return iterator(NULL);
    }

protected:
    chainNode<T> *_head;
    int _size;
};

#endif // !_CHAINLIST_H
