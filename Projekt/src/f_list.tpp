#include "f_list.hpp"
#include <algorithm>

template <typename T>
f_list<T>::f_list() {first = nullptr;};

template <typename T>
f_list<T>::f_list(const f_list<T>& other) : size(0), first(nullptr) {
    if(!other.first) {
        return;
    }

    first = std::make_unique<node>(other.first->val);
    size = 1;

    node* curNew = first.get();
    node* curOld = other.first->next.get();

    while(curOld) {
        curNew->next = std::make_unique<node>(curOld->val);

        curNew = curNew->next.get();
        curOld = curOld->next.get();
        ++size;
    }
};

template <typename T>
f_list<T>::f_list(f_list<T>&& other) : first(std::move(other.first)), size(other.size) {
    other.size = 0;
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



template <typename T>
f_list<T>& f_list<T>::operator = (const f_list<T>& right) {
    if(this != &right) {
        f_list<T> f_list(right);
        std::swap(this->first, f_list.first);
        std::swap(this->size, f_list.size);
    }
    return *this;
};

template <typename T>
f_list<T>& f_list<T>::operator = (f_list<T>&& right) {
    if(this != &right) {
        first = std::move(right.first);
        size = right.size;
        right.size = 0;
    }
    return *this;
}