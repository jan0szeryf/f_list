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

    static f_list<Patient> load(const std::string& filename) {
        f_list<Patient> patients;
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string name;
            int age;
            if (std::getline(ss, name, ';') && ss >> age) {
                patients.add(Patient(name, age));
            }
        }
        file.close();
        return patients;
    }

    std::string get_name() const {
        return name;
    }

    int get_age() const {
        return age;
    }

    void serialize(std::ostream& os) const {
        os << name << ';' << age << '\n';
    }

    bool deserialize(std::istream& is) {
        std::string line;
        if (!std::getline(is, line)) return false;
        std::stringstream ss(line);
        std::string n;
        int a;
        if (std::getline(ss, n, ';') && ss >> a) {
            name = n;
            age = a;
            return true;
        }
        return false;
    }



    bool operator == (const Patient& other) const {
        return name == other.name && age == other.age;
    }

    friend std::ostream& operator<<(std::ostream& os, const Patient& patient) {
        os << "Imie i nazwisko: " << patient.name << ", Wiek: " << patient.age;
        return os;
    }
private:
    std::string name;
    int age;
};

#endif