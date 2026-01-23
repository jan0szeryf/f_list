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
        std::unique_ptr<node> next;
    };

    std::unique_ptr<node> first;

public:
    void add(T val);
    void out();
};

#include "f_list.tpp"
#endif