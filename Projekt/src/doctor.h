#ifndef DOCTOR_H
#define DOCTOR_H
#include <string>
#include <fstream>
#include <sstream>
#include "f_list.hpp"

class Doctor {
public:
    Doctor() : name(""), specialization("") {};
    Doctor(const std::string& n, const std::string& s) : name(n), specialization(s) {};
    ~Doctor() = default;

private:
    std::string name;
    std::string specialization;
};

#endif