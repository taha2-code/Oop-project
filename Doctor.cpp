#include "Doctor.h"

Doctor::Doctor() : Person(), fee(0.0f) {
    specialization[0] = '\0';
    contact[0] = '\0';
}

Doctor::Doctor(int id, const char* name, const char* specialization, const char* contact, const char* password, float fee) 
    : Person(id, name, password), fee(fee) {
    if (specialization != nullptr) {
        StringUtils::stringCopy(this->specialization, specialization);
    } else {
        this->specialization[0] = '\0';
    }

    if (contact != nullptr) {
        StringUtils::stringCopy(this->contact, contact);
    } else {
        this->contact[0] = '\0';
    }
}

const char* Doctor::getSpecialization() const { return specialization; }
const char* Doctor::getContact() const { return contact; }
float Doctor::getFee() const { return fee; }

void Doctor::setSpecialization(const char* newSpecialization) {
    if (newSpecialization != nullptr) {
        StringUtils::stringCopy(specialization, newSpecialization);
    }
}

void Doctor::setContact(const char* newContact) {
    if (newContact != nullptr) {
        StringUtils::stringCopy(contact, newContact);
    }
}

void Doctor::setFee(float newFee) { fee = newFee; }

void Doctor::displayProfile() const {
    std::cout << "Doctor ID: " << id << "\n"
              << "Name: " << name << "\n"
              << "Specialization: " << specialization << "\n"
              << "Contact: " << contact << "\n"
              << "Consultation Fee: PKR " << fee << std::endl;
}

const char* Doctor::getRole() const {
    return "Doctor";
}

bool Doctor::operator==(const Doctor& other) const {
    return this->id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Doctor& doctor) {
    os << doctor.id << " | " << doctor.name << " | " << doctor.specialization 
       << " | " << doctor.contact << " | PKR " << doctor.fee;
    return os;
}
