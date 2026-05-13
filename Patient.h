#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"
#include "HospitalException.h"
#include <iostream>

class Patient : public Person {
private:
    int age;
    char gender;
    char contact[15];
    float balance;

public:
    Patient();
    Patient(int id, const char* name, int age, char gender, const char* contact, const char* password, float balance);

    int getAge() const;
    char getGender() const;
    const char* getContact() const;
    float getBalance() const;

    void setAge(int newAge);
    void setGender(char newGender);
    void setContact(const char* newContact);
    void setBalance(float newBalance);

    void displayProfile() const override;
    const char* getRole() const override;

    // Operator Overloads
    Patient& operator+=(float amount);
    Patient& operator-=(float amount);
    bool operator==(const Patient& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const Patient& patient);
};

#endif
