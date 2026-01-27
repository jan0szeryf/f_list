#include "f_list.hpp"
#include "patient.h"
#include "doctor.h"

int main(int cargs, char** vargs) {
    f_list<Patient> patients;
    f_list<Doctor> doctors;
    for(int i = 0; i < cargs-1; ++i) {
        if(std::string(vargs[i]) == "-pi") {
            patients = Patient::load(vargs[i+1]);
            patients.out();
        } else if(std::string(vargs[i]) == "-di") {
            doctors = Doctor::load(vargs[i+1]);
            doctors.out();
        };
    }

    patients.serialize("patients.bin");
    doctors.serialize("doctors.bin");

    Patient patient("Joanna Grabowska", 30);
    std::cout << "Joanna Grabowska indeks: " << patients.find(patient) << "\n";

    patients.sort([](const Patient& a, const Patient& b) {
        return a.get_name() < b.get_name();
    });
    
    std::cout << "Posortowana lista pacjentow:\n";
    patients.out();

    return 0;
}