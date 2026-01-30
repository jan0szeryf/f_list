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

    static f_list<Doctor> load(const std::string& filename) {
        f_list<Doctor> doctors;
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string name, specialization;
            if (std::getline(ss, name, ';') && std::getline(ss, specialization)) {
                doctors.add(Doctor(name, specialization));
            }
        }
        file.close();
        return doctors;
    }

    std::string get_name() const {
        return name;
    }

    std::string get_specialization() const {
        return specialization;
    }

    void serialize(std::ostream& os) const {
        os << name << ';' << specialization << '\n';
    }

    bool deserialize(std::istream& is) {
        std::string line;
        if (!std::getline(is, line)) return false;
        std::stringstream ss(line);
        std::string n, s;
        if (std::getline(ss, n, ';') && std::getline(ss, s)) {
            name = n;
            specialization = s;
            return true;
        }
        return false;
    }

    

    bool operator == (const Doctor& other) const {
        return name == other.name && specialization == other.specialization;
    }

    friend std::ostream& operator<<(std::ostream& os, const Doctor& doctor) {
        os << "Imie i nazwisko: " << doctor.name << ", Specjalizacja: " << doctor.specialization;
        return os;
    }
private:
    std::string name;
    std::string specialization;
};

#endif