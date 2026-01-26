#include "f_list.hpp"

int main(int cargs, char** vargs) {
    f_list<int> list1;
    list1.deserialize("lista.bin");
    list1.out();

    return 0;
}