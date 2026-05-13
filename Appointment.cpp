#include "Appointment.h"

Appointment::Appointment() : id(0), patientId(0), doctorId(0) {
    date[0] = '\0';
    timeSlot[0] = '\0';
    status[0] = '\0';
}

Appointment::Appointment(int id, int patientId, int doctorId, const char* date, const char* timeSlot, const char* status)
    : id(id), patientId(patientId), doctorId(doctorId) {
    StringUtils::stringCopy(this->date, date);
    StringUtils::stringCopy(this->timeSlot, timeSlot);
    StringUtils::stringCopy(this->status, status);
}

int Appointment::getId() const { return id; }
int Appointment::getPatientId() const { return patientId; }
int Appointment::getDoctorId() const { return doctorId; }
const char* Appointment::getDate() const { return date; }
const char* Appointment::getTimeSlot() const { return timeSlot; }
const char* Appointment::getStatus() const { return status; }

void Appointment::setId(int newId) { id = newId; }
void Appointment::setPatientId(int newPatientId) { patientId = newPatientId; }
void Appointment::setDoctorId(int newDoctorId) { doctorId = newDoctorId; }
void Appointment::setDate(const char* newDate) { StringUtils::stringCopy(date, newDate); }
void Appointment::setTimeSlot(const char* newTimeSlot) { StringUtils::stringCopy(timeSlot, newTimeSlot); }
void Appointment::setStatus(const char* newStatus) { StringUtils::stringCopy(status, newStatus); }

bool Appointment::operator==(const Appointment& other) const {
    return id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Appointment& appointment) {
    os << "Appointment ID: " << appointment.id
       << " | Patient ID: " << appointment.patientId
       << " | Doctor ID: " << appointment.doctorId
       << " | Date: " << appointment.date
       << " | Time: " << appointment.timeSlot
       << " | Status: " << appointment.status;
    return os;
}
