#ifndef _VECTOR_H
#define _VECTOR_H

#include <algorithm>
#include <stdexcept>
#include <utility>

template<typename T>
class vector {
public:
    //迭代器类型定义（裸指针实现）
    using iterator = T *;
    using const_iterator = const T *;

    vector() = default;

    //销毁元素并释放内存
    ~vector() {
        clear();//析构所有元素
        deallocate();//释放底层数组内存
    }

    //拷贝构造函数
    vector(const vector &other) :_size(other._size), _capacity(other._capacity) {
        if (_size) {
            _data = allocate(_capacity);//分配内存
            for (size_t i = 0; i < other._size; i++) {//复制构造每个元素
                new (_data + i) T(other._data[i]);
            }
        }
    }

    //拷贝赋值运算符
    vector &operator=(const vector &other) {
        if (this != &other) {
            vector temp(other);// 拷贝构造临时对象
            swap(temp);
        }
        return *this;
    }

    //移动构造函数
    vector(vector &&other) noexcept :_data(other._data), _size(other._size), _capacity(other._capacity) {
        other._data = nullptr;
        other._size = other._capacity = 0;
    }

    //移动赋值运算符
    vector &operator=(vector &&other) noexcept {
        if (this != &other) {
            clear();
            deallocate();
            swap(other);
        }
    }

    void swap(vector &other) noexcept {
        std::swap(_data, other._data);
        std::swap(_size, other._size);
        std::swap(_capacity, other._capacity);
    }

    //迭代器接口
    iterator begin() noexcept { return _data; }
    iterator end() noexcept { return _data + _size; }
    const_iterator begin() const noexcept { return _data; }
    const_iterator end() const noexcept { return _data + _size; }

    //容量查询
    size_t size() const noexcept { return _size; }
    size_t capacity() const noexcept { return _capacity; }
    bool empty() const noexcept { return _size == 0; }

    //元素访问（无边界检查）
    T &operator[](size_t index) noexcept { return _data[index]; }
    const T &operator[](size_t index) const noexcept { return _data[index]; }

    //带边界检查的元素访问
    T &at(size_t index) {
        if (index >= _size) {
            throw std::out_of_range("vector::at");
        }
        return _data[index];
    }

    const T &at(size_t index) const {
        if (index >= _size) {
            throw std::out_of_range("vector::at");
        }

        return _data[index];
    }

    // 尾部元素访问
    T &back() noexcept { return _data[_size - 1]; }
    const T &back() const noexcept { return _data[_size - 1]; }

    //扩容
    void reserve(size_t new_capacity) {
        if (new_capacity <= _capacity) {
            return;
        }
        reallocate(new_capacity);//重新分配内存
    }

    //清空元素 保留内存
    void clear() noexcept {
        for (size_t i = 0; i < _size; i++) {
            _data[i].~T();
        }
        _size = 0;
    }

    //添加元素（左值版本)
    void push_back(const T &value) {
        emplace_back(value);
    }

    //添加元素（右值版本）
    void push_back(T &&value) {
        emplace_back(std::move(value));//移动转发
    }

    //Resource res1;
    // 使用std::move将res1转换为右值引用，调用移动构造函数，避免不必要的复制操作，提高性能
    //Resource res2 = std::move(res1);
    //Resource res2 = res1;等号左右都是对象(左值)，肯定调用拷贝构造

    //完美转发是指在模板函数中将参数的类型和值类别（左值或右值）完全保留地传递给另一个函数

    //原地构造元素（完美转发参数）
    template<typename...Args>
    T &emplace_back(Args&&... args) {
        if (_size == _capacity) {
            reserve(_capacity ? _capacity * 2 : 1);
        }

        new (_data + _size) T(std::forward<Args>(args)...);
        return _data[_size++];
    }

    void insert(int index, const T &value) {
        int i;
        if (_size == _capacity) {
            reserve(_capacity ? _capacity * 2 : 1);
        }

        for (i = _size - 1; i >= index; i--) {
            _data[i + 1] = _data[i];
        }

        _data[index] = value;
        _size++;
    }

    T remove(int index) {
        T v = _data[index];

        for (int i = index + 1; i < _size; i++) {
            _data[i - 1] = _data[i];
        }
        _size--;
        return v;
    }

    int search(const T &value) {
        int index = 0;
        while (index < _size && _data[index] < value) {
            index++;
        }
        if (index >= _size) {
            return index - 1;
        }
        if (_data[index] == value) {
            return index;
        }

        return index - 1;
    }

    void pop_back() {
        if (_size > 0) {
            _data[--_size].~T();//先减size再析构
        }
    }

    iterator erase(const_iterator pos) {
        if (pos < begin() || pos >= end()) {
            throw std::out_of_range("Iterator out of range");
        }

        size_t offset = pos - begin();

        //移动后续元素
        for (size_t i = offset + 1; i < _size; i++) {
            _data[i - 1] = std::move_if_noexcept(_data[i]);
        }

        _data[--_size].~T();
        return begin() + offset;
    }

private:
    T *_data = nullptr;//指向动态数组的指针
    size_t _size = 0;//当前元素数量
    size_t _capacity = 0;//当前分配的内存容量

    // 原始内存分配（不使用new[]）new分配内存的时候会调用默认构造函数来初始化每个元素
    //::operator new 不会调用对象的构造函数来初始化对象，它只负责分配内存（void*）
    // ::operator new 的作用域运算符 :: 表示调用全局的 operator new，而不是某个类的重载版本。
    // 这确保了即使在类的作用域内，也能调用标准的内存分配函数。
    //static_cast 是 C++ 中的一种类型转换运算符，用于在类型之间进行安全的转换
    T *allocate(size_t capacity) {
        return static_cast<T *>(::operator new(capacity * sizeof(T)));
    }

    void deallocate() {
        if (_data) {
            ::operator delete(_data);
            _data = nullptr;
        }
    }

    void reallocate(size_t new_capacity) {
        T *new_data = allocate(new_capacity);
        size_t new_size = 0;
        try
        {
            /*std::move_if_noexcept用于在移动构造可能抛出异常时选择安全的构造方式。
            它是一个条件移动操作，根据对象的类型和移动构造函数的异常安全性来决定是移动还是拷贝对象*/
            for (; new_size < _size; new_size++) {
                new (new_data + new_size) T(std::move_if_noexcept(_data[new_size]));
            }
        }
        catch (...)
        {
            //异常回滚 析构已构造元素
            for (size_t i = 0; i < new_size; i++) {
                new_data[i].~T();
            }
            ::operator delete(new_data);
            throw;//重新抛出
        }

        clear();
        deallocate();

        //扩容 size大小不变
        _data = new_data;
        _size = new_size;
        _capacity = new_capacity;
    }
};

// 非成员swap函数（ADL友好）
template <typename T>
void swap(vector<T> &lhs, vector<T> &rhs) noexcept {
    lhs.swap(rhs);  // 调用成员swap
}
#endif // !_VECTOR_H
