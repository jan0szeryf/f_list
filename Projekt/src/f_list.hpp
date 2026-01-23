#include <iostream>
#include <memory>

#ifndef F_LIST_HPP
#define F_LIST_HPP

template <typename T>
class f_list {
private:
    unsigned int size = 0;

    struct node {
        T val;
        std::unique_ptr<node> next = nullptr;
        node(T v) : val(v), next(nullptr) {}
    };

    std::unique_ptr<node> first;

public:
    f_list();
    f_list(const f_list<T>& other);
    f_list(f_list<T>&& other);
    ~f_list();
    void add(T val);
    void out() const;

    f_list<T>& operator = (const f_list<T>& right);
    f_list<T>& operator = (f_list<T>&& right);
};

#include "f_list.tpp"
#endif