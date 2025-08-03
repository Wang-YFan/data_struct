#ifndef _SHAREDPTR_H
#define _SHAREDPTR_H

struct ControlBlock {
    int ref_count;

    ControlBlock() :ref_count(1) {}
};

template<typename T>
class SharedPtr {
public:
    SharedPtr() :ptr(nullptr), count(nullptr) {}
    explicit SharedPtr(T *p) :ptr(p) {
        if (p) {
            count = new ControlBlock();
        }
        else {
            count = nullptr;
        }
    }

    SharedPtr(const SharedPtr &s_ptr) {
        ptr = s_ptr.ptr;
        count = s_ptr.count;
        if (count) {
            count->ref_count++;
        }
    }

    SharedPtr(SharedPtr &&s_ptr) {
        ptr = s_ptr.ptr;
        count = s_ptr.count;
        s_ptr.ptr = nullptr;
        s_ptr.count = nullptr;
    }

    SharedPtr &operator=(const SharedPtr &s_ptr) {
        if (&s_ptr != this) {
            release();
            ptr = s_ptr.ptr;
            count = s_ptr.count;
            if (count) {
                count->ref_count++;
            }
        }

        return *this;
    }

    SharedPtr &operator=(SharedPtr &&s_ptr) {
        if (this != &s_ptr) {
            release();
            ptr = s_ptr.ptr;
            count = s_ptr.count;
            s_ptr.ptr = nullptr;
            s_ptr.count = nullptr;
        }

        return *this;
    }

    T *operator->() const { //s->name => s.ptr->name
        return ptr;
    }

    T &operator*() const {
        return *ptr;
    }

    T *get()const {
        return ptr;
    }

    int get_count() const {
        return count ? count->ref_count : 0;
    }

    void reset(T *p = nullptr) {//释放当前指向的空间 并与p指向的空间绑定
        release();
        ptr = p;
        if (p) {
            count = new ControlBlock();
        }
        else {
            count = nullptr;
        }
    }
private:
    T *ptr;
    ControlBlock *count;

    void release() {
        if (count) {
            --count->ref_count;
            if (!count->ref_count) {
                delete ptr;
                ptr = nullptr;
                delete count;
                count = nullptr;
            }
        }
    }
};

#endif // !_SHAREDPTR_H
