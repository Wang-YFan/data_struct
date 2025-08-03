#ifndef _STACK_H
#define _STACK_H

template<typename T>
class Stack {
public:
    virtual ~Stack() {}
    virtual bool empty() const = 0;
    virtual int size() const = 0;
    virtual T &top() = 0;
    virtual void push(const T &elem) = 0;
    virtual void pop() = 0;
};

#endif // !_STACK_H
