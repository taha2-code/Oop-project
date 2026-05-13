#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"

class FileHandler {
public:
    static void loadPatients(Storage<Patient*>& storage);
    static void loadDoctors(Storage<Doctor*>& storage);
    static void loadAdmins(Storage<Admin*>& storage);
    static void loadAppointments(Storage<Appointment*>& storage);
    static void loadBills(Storage<Bill*>& storage);
    static void loadPrescriptions(Storage<Prescription*>& storage);

    static void saveAllPatients(Storage<Patient*>& storage);
    static void saveAllDoctors(Storage<Doctor*>& storage);
    static void saveAllAppointments(Storage<Appointment*>& storage);
    static void saveAllBills(Storage<Bill*>& storage);
    static void saveAllPrescriptions(Storage<Prescription*>& storage);

    static void logSecurityEvent(const char* role, int enteredId, const char* result);
    static void dischargePatientRecords(int patientId, Storage<Patient*>& patients, Storage<Appointment*>& appointments, Storage<Prescription*>& prescriptions, Storage<Bill*>& bills);

private:
    // Helper function to extract tokens from a comma-separated line
    static int parseLine(char* line, char* tokens[], int maxTokens);
};

#endif
