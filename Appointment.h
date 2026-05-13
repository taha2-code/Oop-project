#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "StringUtils.h"
#include <iostream>

class Appointment {
private:
    int id;
    int patientId;
    int doctorId;
    char date[15];
    char timeSlot[10];
    char status[20];

public:
    Appointment();
    Appointment(int id, int patientId, int doctorId, const char* date, const char* timeSlot, const char* status);

    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    const char* getDate() const;
    const char* getTimeSlot() const;
    const char* getStatus() const;

    void setId(int newId);
    void setPatientId(int newPatientId);
    void setDoctorId(int newDoctorId);
    void setDate(const char* newDate);
    void setTimeSlot(const char* newTimeSlot);
    void setStatus(const char* newStatus);

    // Operator Overloads
    bool operator==(const Appointment& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const Appointment& appointment);
};

#endif
