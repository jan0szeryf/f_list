#include "f_list.hpp"

template <typename T>
f_list<T>::f_list() {first = nullptr;};

template <typename T>
f_list<T>::f_list(const f_list<T>& other) : size(0), first(nullptr) {
    if(!other.first) {
        return;
    }

    first = std::make_unique<node>();
    first->val = other.first->val;
    size = 1;

    node* curNew = first.get();
    node* curOld = other.first->next.get();

    while(curOld) {
        curNew->next = std::make_unique<node>();
        curNew->next->val = curOld->val;

        curNew = curNew->next.get();
        curOld = curOld->next.get();
        ++size;
    }

    first = new node(other.first->val);
};

template <typename T>
f_list<T>::~f_list() {
    while(first) {
        first = std::move(first->next);
    }
};

template <typename T>
void f_list<T>::add(T val){
        auto obj = std::make_unique<node>(val);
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
void f_list<T>::out() const {
        node* cur = first.get();
        while(cur) {
            std::cout << cur->val << "\n";
            cur = cur->next.get();
        }
};