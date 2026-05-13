#ifndef BILL_H
#define BILL_H

#include "StringUtils.h"

class Bill {
private:
    int id;
    int patientId;
    int appointmentId;
    float amount;
    char status[15];
    char date[15];

public:
    Bill();
    Bill(int id, int patientId, int appointmentId, float amount, const char* status, const char* date);

    int getId() const;
    int getPatientId() const;
    int getAppointmentId() const;
    float getAmount() const;
    const char* getStatus() const;
    const char* getDate() const;

    void setId(int newId);
    void setPatientId(int newPatientId);
    void setAppointmentId(int newAppointmentId);
    void setAmount(float newAmount);
    void setStatus(const char* newStatus);
    void setDate(const char* newDate);
};

#endif
