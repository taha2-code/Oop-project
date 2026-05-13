#include "Patient.h"

Patient::Patient() : Person(), age(0), gender('U'), balance(0.0f) {
    contact[0] = '\0';
}

Patient::Patient(int id, const char* name, int age, char gender, const char* contact, const char* password, float balance) 
    : Person(id, name, password), age(age), gender(gender), balance(balance) {
    if (contact != nullptr) {
        StringUtils::stringCopy(this->contact, contact);
    } else {
        this->contact[0] = '\0';
    }
}

int Patient::getAge() const { return age; }
char Patient::getGender() const { return gender; }
const char* Patient::getContact() const { return contact; }
float Patient::getBalance() const { return balance; }

void Patient::setAge(int newAge) { age = newAge; }
void Patient::setGender(char newGender) { gender = newGender; }
void Patient::setContact(const char* newContact) {
    if (newContact != nullptr) {
        StringUtils::stringCopy(contact, newContact);
    }
}
void Patient::setBalance(float newBalance) { balance = newBalance; }

void Patient::displayProfile() const {
    std::cout << "Patient ID: " << id << "\n"
              << "Name: " << name << "\n"
              << "Age: " << age << "\n"
              << "Gender: " << gender << "\n"
              << "Contact: " << contact << "\n"
              << "Balance: PKR " << balance << std::endl;
}

const char* Patient::getRole() const {
    return "Patient";
}

Patient& Patient::operator+=(float amount) {
    if (amount > 0) {
        balance += amount;
    }
    return *this;
}

Patient& Patient::operator-=(float amount) {
    if (balance >= amount) {
        balance -= amount;
    } else {
        throw InsufficientFundsException("Insufficient balance.");
    }
    return *this;
}

bool Patient::operator==(const Patient& other) const {
    return this->id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Patient& patient) {
    os << patient.id << " | " << patient.name << " | " << patient.age << " | " 
       << patient.gender << " | " << patient.contact << " | PKR " << patient.balance;
    return os;
}
