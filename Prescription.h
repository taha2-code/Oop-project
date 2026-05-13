#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include "StringUtils.h"

class Prescription {
private:
    int id;
    int appointmentId;
    int patientId;
    int doctorId;
    char date[15];
    char medicines[500];
    char notes[300];

public:
    Prescription();
    Prescription(int id, int appointmentId, int patientId, int doctorId, const char* date, const char* medicines, const char* notes);

    int getId() const;
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    const char* getDate() const;
    const char* getMedicines() const;
    const char* getNotes() const;

    void setId(int newId);
    void setAppointmentId(int newAppointmentId);
    void setPatientId(int newPatientId);
    void setDoctorId(int newDoctorId);
    void setDate(const char* newDate);
    void setMedicines(const char* newMedicines);
    void setNotes(const char* newNotes);
};

#endif
