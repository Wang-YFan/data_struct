#ifndef _VECTORLIST_H
#define _VECTORLIST_H

#include <vector>
#include <iostream>
#include <iterator>
#include <algorithm>
#include <iostream>
#include "linerList.h"

//利用vector实现基于数组的线性表(顺序表)

template<typename T>
class vectorList : public linearList<T> {
public:
    vectorList(int capacity = 10) {
        if (capacity < 1) {
            std::cout << "capacity error" << std::endl;
        }

        element = new std::vector<T>;

        element->reserve(capacity);
    }

    vectorList(const vectorList<T> &other) {
        element = new std::vector<T>(*other.element);
    }

    ~vectorList() {
        delete element;
    }

    bool empty() const override {
        return element->empty();
    }

    T &get(int index) const override {
        if (index < 0 || index >= element->size()) {
            throw std::out_of_range("index error");
        }

        return (*element)[index];
    }

    int indexOf(const T &value) const override {
        int index;

        index = find(element->begin(), element->end(), value) - element->begin();

        if (index >= element->size()) {
            return -1;
        }

        return index;
    }

    bool erase(int index) override {
        if (index < 0 || index >= element->size()) {
            throw std::out_of_range("index error");
        }

        element->erase(element->begin() + index);

        return true;
    }

    bool insert(int index, const T &value) override {
        if (index < 0 || index >= element->size()) {
            throw std::out_of_range("index error");
        }

        element->insert(element->begin() + index, value);

        return true;
    }

    void output(std::ostream &out) const override {
        std::copy(element->begin(), element->end(), std::ostream_iterator<T>(out, " "));
    }

    /*当编译器遇到 std::cout << myList 表达式时，它需要查找匹配的 operator<< 重载。
    原始问题中的错误表明编译器无法找到接受 vectorList<int> 的 operator<< 实现。*/
    //vectorList<int> nums1; 只实例化了 vectorList<int> 类及其成员函数 并没有实例化operator<<
    //左操作符 都是作为非成员函数形式
    //成员函数形式 obj << cout        非成员函数形式  cout << obj

    friend std::ostream &operator<<(std::ostream &out, const vectorList<T> &theList) {
        theList.output(out);
        return out;
    }

    int capacity() const {
        return (int)element->capacity;
    }

    typedef typename std::vector<T>::iterator iterator;

    iterator begin() {
        return element->begin();
    }

    iterator end() {
        return element->end();
    }

    void push_back(const T &value) {
        element->push_back(value);
    }

    void pop_back() {
        element->pop_back();
    }

    void reserve() {
        element->reserve();
    }

    void clear() {
        element->clear;
    }

    T &operator[](int index) {
        if (index < 0 || index >= element->size()) {
            throw std::out_of_range("index error");
        }

        return (*element)[index];
    }

    int size() const override {
        return element->size();
    }
protected:
    std::vector<T> *element;
};

#endif // !_VECTORLIST_H
