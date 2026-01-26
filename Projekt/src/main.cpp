#include "f_list.hpp"
#include "patient.h"
#include "doctor.h"

int main(int cargs, char** vargs) {
    for(int i = 0; i < cargs-1; ++i) {
        if(std::string(vargs[i]) == "-pi") {
            f_list<Patient> patients = Patient::load(vargs[i+1]);
            patients.out();
        } else if(std::string(vargs[i]) == "-di") {
            f_list<Doctor> doctors = Doctor::load(vargs[i+1]);
            doctors.out();
        };
    }

    return 0;
}