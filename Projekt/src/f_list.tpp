#include "f_list.hpp"
#include <algorithm>
#include <vector>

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
unsigned int f_list<T>::get_size() const {
    return size;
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
void f_list<T>::remove_at(unsigned int index) {
    if (index >= size || index < 0) {
        return;
    }
    if (index == 0) {
        first = std::move(first->next);
    } else {
        node* cur = first.get();
        for (int i = 0; i < index-1; ++i) {
            cur = cur->next.get();
        }
        cur->next = std::move(cur->next->next);
    }
    --size;
};

template <typename T>
unsigned int f_list<T>::find(T val) const {
    node* cur = first.get();
    unsigned int index = 0;
    while(cur) {
        if(cur->val == val) {
            return index;
        }
        ++index;
        cur = cur->next.get();
    }
    return -1;
};

template <typename T>
void f_list<T>::sort() {
    if(size < 2) {
        return;
    }
    std::vector<T> values;
    node* cur = first.get();
    while(cur) {
        values.push_back(cur->val);
        cur = cur->next.get();
    }
    std::sort(values.begin(), values.end());
    
    cur = first.get();
    for(const auto& v : values) {
        cur->val = v;
        cur = cur->next.get();
    }
}

template <typename T>
void f_list<T>::sort(std::function<bool(const T&, const T&)> comparator) {
    if(size < 2) {
        return;
    }
    std::vector<T> values;
    node* cur = first.get();
    while(cur) {
        values.push_back(cur->val);
        cur = cur->next.get();
    }
    std::sort(values.begin(), values.end(), comparator);
    cur = first.get();
    for(const auto& v : values) {
        cur->val = v;
        cur = cur->next.get();
    }
}

template <typename T>
void f_list<T>::serialize(const std::string& filename) const {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Unable to open file for writing: " + filename);
    }

    file.write(reinterpret_cast<const char*>(&size), sizeof(size));

    node* cur = first.get();
    while (cur) {
        file.write(reinterpret_cast<const char*>(&cur->val), sizeof(T));
        cur = cur->next.get();
    }

    file.close();
}

template <typename T>
void f_list<T>::deserialize(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Unable to open file for reading: " + filename);
    }

    while (first) {
        first = std::move(first->next);
    }
    size = 0;

    unsigned int new_size;
    file.read(reinterpret_cast<char*>(&new_size), sizeof(new_size));

    for (unsigned int i = 0; i < new_size; ++i) {
        T val;
        file.read(reinterpret_cast<char*>(&val), sizeof(T));
        add(val);
    }

    file.close();
}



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