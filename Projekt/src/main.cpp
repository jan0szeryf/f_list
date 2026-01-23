#include "f_list.hpp"

int main() {
    f_list<int> list1;
    list1.add(5);
    list1.add(1);
    list1.add(7);
    list1.add(-3);
    list1.add(8);
    list1.add(-10);

    f_list<int> list2;
    list2 = std::move(list1);

    list1.add(2);

    list1.out();
    list2.out();

    return 0;
}