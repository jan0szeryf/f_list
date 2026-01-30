#include "f_list.hpp"
#include "patient.h"
#include "doctor.h"
#include <iostream>

int main(int cargs, char** vargs) {
    std::string patients_file = "pacjenci.txt";
    std::string doctors_file = "doktorzy.txt";
    for(int i = 0; i < cargs-1; ++i) {
        if(vargs[i] == std::string("-pi")) {
            patients_file = vargs[i+1];
        } else if (vargs[i] == std::string("-di")) {
            doctors_file = vargs[i+1];
        }
    }
    // ========== INICJALIZACJA KOLEJKI PRZYCHODNI ==========
    
    f_list<Patient> queue;                      // Poprzednia kolejka (wczytana z pliku binarnego)

    queue.deserialize("remaining_patients.bin", [](std::istream& is, Patient& p) {
        return p.deserialize(is);
    });

    f_list<Patient> today_queue = Patient::load(patients_file);          // Kolejka pacjentów

    f_list<Doctor> doctors = Doctor::load(doctors_file);         // Lista dostępnych lekarzy

    // ========== WYŚWIETLENIE STANU POCZĄTKOWEGO ==========
    std::cout << "========== PRZYCHODNIA MEDYCZNA ==========" << std::endl;
    std::cout << "\n>>> DOSTEPNI LEKARZE:\n";
    doctors.out();
    
    today_queue.sort([](const Patient& a, const Patient& b) {
        return a.get_age() > b.get_age();
    });

    int today_queue_size = today_queue.get_size();
    for(int i = 0; i < today_queue_size; ++i) {
        queue.add(today_queue.at(0));
        today_queue.remove_at(0);
    }
    std::cout << "\n>>> KOLEJKA PACJENTOW DO PRZYJECIA (" << queue.get_size() << " osob):\n";
    queue.out();
    
    // ========== SYMULACJA PRZYJMOWANIA PACJENTÓW ==========
    std::cout << "\n========== PRZYJMOWANIE PACJENTOW ==========" << std::endl;
    
    unsigned int doctor_index = 0;
    unsigned int patient_counter = 1;
    
    unsigned int work_start = 600;   // 10:00 AM

    while(queue.get_size() > 0) {
        if(patient_counter > doctors.get_size() * 5) {  // Każdy lekarz może przyjąć maksymalnie 5 pacjentów
            std::cout << "\nTego dnia obsluzono maksymalna ilosc pacjentow (" << doctors.get_size() * 5 << "). Koncze prace.\n";
            break;
        }
        // Wybranie lekarza (rotacyjnie)
        unsigned int doc_id = doctor_index % doctors.get_size();
        
        std::cout << "\n[Wizyta " << patient_counter << "]\n";
        std::string minutes;
        if(work_start % 60 == 0) {
            minutes = "00";
        } else {
            minutes = std::to_string(work_start % 60);
        }
        std::cout << "Godzina: " << (work_start / 60) << ":" << minutes << "\n";
        if(patient_counter % doctors.get_size() == 0 && patient_counter != 0) {
            work_start += 30; // Każda wizyta trwa 30 minut
        }
        std::cout << "  Lekarz przyjmujacy: " << doctors.at(doc_id) << "\n";
        
        std::cout << "  Pacjent: " << queue.at(0) << ", przyjety i obsluzony.\n";
        
        // Usunięcie pacjenta z kolejki
        queue.remove_at(0);
        
        ++doctor_index;
        ++patient_counter;    
    }
    
    // ========== PODSUMOWANIE ==========
    std::cout << "\n========== PODSUMOWANIE ==========" << std::endl;
    if(patient_counter > doctors.get_size() * 5) {
        std::cout << "Nie wszyscy pacjenci zostali obsluzeni.\n" << "Pozostalo w kolejce: " << queue.get_size() << " osob.\n";
    } else {
        std::cout << "Wszyscy pacjenci zostali obsluzeni.\n";
    }
    std::string minutes;
    if(work_start % 60 == 0) {
        minutes = "00";
    } else {
        minutes = std::to_string(work_start % 60);
    }
    std::cout << "Czas zakonczenia pracy przychodni: " << (work_start / 60) << ":" << minutes << "\n";
    
    queue.serialize("remaining_patients.bin", [](std::ostream& os, const Patient& p) {
        p.serialize(os);
    });
    
    return 0;
}