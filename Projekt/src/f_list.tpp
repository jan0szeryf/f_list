#include "f_list.hpp"

template <typename T>
void f_list<T>::add(T val){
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

template <typename T>
void f_list<T>::out() {
        node* cur = first.get();
        while(cur) {
            std::cout << cur->val << std::endl;
            cur = cur->next.get();
        }
};