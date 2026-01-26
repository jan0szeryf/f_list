#ifndef PATIENT_H
#define PATIENT_H
#include <string>
#include <fstream>
#include <sstream>
#include "f_list.hpp"

class Patient {
public:
    Patient() : name(""), age(0) {};
    Patient(const std::string& n, int a) : name(n), age(a) {};
    ~Patient() = default;

private:
    std::string name;
    int age;
};

#endif