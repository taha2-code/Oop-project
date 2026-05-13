#include "Bill.h"

Bill::Bill() : id(0), patientId(0), appointmentId(0), amount(0.0f) {
    status[0] = '\0';
    date[0] = '\0';
}

Bill::Bill(int id, int patientId, int appointmentId, float amount, const char* status, const char* date) 
    : id(id), patientId(patientId), appointmentId(appointmentId), amount(amount) {
    
    if (status != nullptr) StringUtils::stringCopy(this->status, status);
    else this->status[0] = '\0';

    if (date != nullptr) StringUtils::stringCopy(this->date, date);
    else this->date[0] = '\0';
}

int Bill::getId() const { return id; }
int Bill::getPatientId() const { return patientId; }
int Bill::getAppointmentId() const { return appointmentId; }
float Bill::getAmount() const { return amount; }
const char* Bill::getStatus() const { return status; }
const char* Bill::getDate() const { return date; }

void Bill::setId(int newId) { id = newId; }
void Bill::setPatientId(int newPatientId) { patientId = newPatientId; }
void Bill::setAppointmentId(int newAppointmentId) { appointmentId = newAppointmentId; }
void Bill::setAmount(float newAmount) { amount = newAmount; }

void Bill::setStatus(const char* newStatus) {
    if (newStatus != nullptr) StringUtils::stringCopy(status, newStatus);
}

void Bill::setDate(const char* newDate) {
    if (newDate != nullptr) StringUtils::stringCopy(date, newDate);
}
