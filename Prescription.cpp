#include "Prescription.h"

Prescription::Prescription() : id(0), appointmentId(0), patientId(0), doctorId(0) {
    date[0] = '\0';
    medicines[0] = '\0';
    notes[0] = '\0';
}

Prescription::Prescription(int id, int appointmentId, int patientId, int doctorId, const char* date, const char* medicines, const char* notes) 
    : id(id), appointmentId(appointmentId), patientId(patientId), doctorId(doctorId) {
    
    if (date != nullptr) StringUtils::stringCopy(this->date, date);
    else this->date[0] = '\0';

    if (medicines != nullptr) {
        // truncate to 499 chars safely
        int i = 0;
        while (medicines[i] != '\0' && i < 499) {
            this->medicines[i] = medicines[i];
            i++;
        }
        this->medicines[i] = '\0';
    } else {
        this->medicines[0] = '\0';
    }

    if (notes != nullptr) {
        int i = 0;
        while (notes[i] != '\0' && i < 299) {
            this->notes[i] = notes[i];
            i++;
        }
        this->notes[i] = '\0';
    } else {
        this->notes[0] = '\0';
    }
}

int Prescription::getId() const { return id; }
int Prescription::getAppointmentId() const { return appointmentId; }
int Prescription::getPatientId() const { return patientId; }
int Prescription::getDoctorId() const { return doctorId; }
const char* Prescription::getDate() const { return date; }
const char* Prescription::getMedicines() const { return medicines; }
const char* Prescription::getNotes() const { return notes; }

void Prescription::setId(int newId) { id = newId; }
void Prescription::setAppointmentId(int newAppointmentId) { appointmentId = newAppointmentId; }
void Prescription::setPatientId(int newPatientId) { patientId = newPatientId; }
void Prescription::setDoctorId(int newDoctorId) { doctorId = newDoctorId; }

void Prescription::setDate(const char* newDate) {
    if (newDate != nullptr) StringUtils::stringCopy(date, newDate);
}

void Prescription::setMedicines(const char* newMedicines) {
    if (newMedicines != nullptr) {
        int i = 0;
        while (newMedicines[i] != '\0' && i < 499) {
            medicines[i] = newMedicines[i];
            i++;
        }
        medicines[i] = '\0';
    }
}

void Prescription::setNotes(const char* newNotes) {
    if (newNotes != nullptr) {
        int i = 0;
        while (newNotes[i] != '\0' && i < 299) {
            notes[i] = newNotes[i];
            i++;
        }
        notes[i] = '\0';
    }
}
