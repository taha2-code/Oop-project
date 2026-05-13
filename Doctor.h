#ifndef DOCTOR_H
#define DOCTOR_H

#include "Person.h"
#include <iostream>

class Doctor : public Person {
private:
    char specialization[50];
    char contact[15];
    float fee;

public:
    Doctor();
    Doctor(int id, const char* name, const char* specialization, const char* contact, const char* password, float fee);

    const char* getSpecialization() const;
    const char* getContact() const;
    float getFee() const;

    void setSpecialization(const char* newSpecialization);
    void setContact(const char* newContact);
    void setFee(float newFee);

    void displayProfile() const override;
    const char* getRole() const override;

    // Operator Overloads
    bool operator==(const Doctor& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const Doctor& doctor);
};

#endif
