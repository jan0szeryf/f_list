#include <iostream>
#include <memory>

#ifndef F_LIST_H
#define F_LIST_H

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
    void add(T val) {
        auto obj = std::make_unique<node>(node{val, nullptr});
        if(!first) {
            first = std::move(obj);
        } else {
            node* cur = first.get();
            while(cur->next) {
                cur = cur->next.get();
            }
            cur->next = std::move(obj);
        }
        ++size;
    };
    void out() {
        node* cur = first.get();
        while(cur) {
            std::cout << cur->val << std::endl;
            cur = cur->next.get();
        }
    };
};

#endif