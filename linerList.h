#ifndef _LINERLIST_H
#define _LINERLIST_H

#include <iostream>

//线性表抽象类
template<typename T>
class linearList {//拥有纯虚函数的类也叫抽象类 不能实例化 可以声明指针
public:
    virtual ~linearList() {};

    virtual bool empty() const = 0;//=0表示是纯虚函数 派生类必须实现纯虚函数

    virtual int size() const = 0;

    virtual T &get(int index) const = 0;//获取指定位置的元素

    virtual int indexOf(const T &value) const = 0;//查找元素首次出现的索引

    virtual bool erase(int index) = 0;

    virtual bool insert(int index, const T &value) = 0;//指定位置插入

    virtual void output(std::ostream &out) const = 0;
};

#endif // !_LINERLIST_H
