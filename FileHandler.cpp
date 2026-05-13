#define _CRT_SECURE_NO_WARNINGS
#include "FileHandler.h"
#include "HospitalException.h"
#include "StringUtils.h"
#include <fstream>
#include <ctime>

int FileHandler::parseLine(char* line, char** tokens, int maxTokens) {
    int count = 0;
    char* context = nullptr;
    char* token = StringUtils::stringTokenize(line, ',', &context);
    while (token != nullptr && count < maxTokens) {
        tokens[count++] = token;
        token = StringUtils::stringTokenize(nullptr, ',', &context);
    }
    return count;
}

void FileHandler::loadPatients(Storage<Patient*>& storage) {
    std::ifstream file("patients.txt");
    if (!file.is_open()) return; // File might not exist yet, that's okay

    char line[500];
    char** tokens = new char*[10];
    
    while (file.getline(line, sizeof(line))) {
        if (StringUtils::stringLength(line) == 0) continue;
        int count = parseLine(line, tokens, 10);
        if (count >= 7) {
            int id = StringUtils::stringToInt(tokens[0]);
            int age = StringUtils::stringToInt(tokens[2]);
            char gender = tokens[3][0];
            float balance = StringUtils::stringToFloat(tokens[6]);
            
            Patient* p = new Patient(id, tokens[1], age, gender, tokens[4], tokens[5], balance);
            storage.add(p);
        }
    }
    delete[] tokens;
    file.close();
}

void FileHandler::loadDoctors(Storage<Doctor*>& storage) {
    std::ifstream file("doctors.txt");
    if (!file.is_open()) return;

    char line[500];
    char** tokens = new char*[10];
    
    while (file.getline(line, sizeof(line))) {
        if (StringUtils::stringLength(line) == 0) continue;
        int count = parseLine(line, tokens, 10);
        if (count >= 6) {
            int id = StringUtils::stringToInt(tokens[0]);
            float fee = StringUtils::stringToFloat(tokens[5]);
            
            Doctor* d = new Doctor(id, tokens[1], tokens[2], tokens[3], tokens[4], fee);
            storage.add(d);
        }
    }
    delete[] tokens;
    file.close();
}

void FileHandler::loadAdmins(Storage<Admin*>& storage) {
    std::ifstream file("admin.txt");
    if (!file.is_open()) {
        // According to instructions, throw FileNotFoundException if required file is missing
        throw FileNotFoundException("admin.txt not found.");
    }

    char line[500];
    char** tokens = new char*[5];
    
    while (file.getline(line, sizeof(line))) {
        if (StringUtils::stringLength(line) == 0) continue;
        int count = parseLine(line, tokens, 5);
        if (count >= 3) {
            int id = StringUtils::stringToInt(tokens[0]);
            Admin* a = new Admin(id, tokens[1], tokens[2]);
            storage.add(a);
        }
    }
    delete[] tokens;
    file.close();
}

void FileHandler::loadAppointments(Storage<Appointment*>& storage) {
    std::ifstream file("appointments.txt");
    if (!file.is_open()) return;

    char line[500];
    char** tokens = new char*[10];
    
    while (file.getline(line, sizeof(line))) {
        if (StringUtils::stringLength(line) == 0) continue;
        int count = parseLine(line, tokens, 10);
        if (count >= 6) {
            int id = StringUtils::stringToInt(tokens[0]);
            int patientId = StringUtils::stringToInt(tokens[1]);
            int doctorId = StringUtils::stringToInt(tokens[2]);
            
            Appointment* a = new Appointment(id, patientId, doctorId, tokens[3], tokens[4], tokens[5]);
            storage.add(a);
        }
    }
    delete[] tokens;
    file.close();
}

void FileHandler::loadBills(Storage<Bill*>& storage) {
    std::ifstream file("bills.txt");
    if (!file.is_open()) return;

    char line[500];
    char** tokens = new char*[10];
    
    while (file.getline(line, sizeof(line))) {
        if (StringUtils::stringLength(line) == 0) continue;
        int count = parseLine(line, tokens, 10);
        if (count >= 6) {
            int id = StringUtils::stringToInt(tokens[0]);
            int patientId = StringUtils::stringToInt(tokens[1]);
            int appointmentId = StringUtils::stringToInt(tokens[2]);
            float amount = StringUtils::stringToFloat(tokens[3]);
            
            Bill* b = new Bill(id, patientId, appointmentId, amount, tokens[4], tokens[5]);
            storage.add(b);
        }
    }
    delete[] tokens;
    file.close();
}

void FileHandler::loadPrescriptions(Storage<Prescription*>& storage) {
    std::ifstream file("prescriptions.txt");
    if (!file.is_open()) return;

    char line[1000];
    char** tokens = new char*[10];
    
    while (file.getline(line, sizeof(line))) {
        if (StringUtils::stringLength(line) == 0) continue;
        int count = parseLine(line, tokens, 10);
        if (count >= 7) {
            int id = StringUtils::stringToInt(tokens[0]);
            int appId = StringUtils::stringToInt(tokens[1]);
            int patId = StringUtils::stringToInt(tokens[2]);
            int docId = StringUtils::stringToInt(tokens[3]);
            
            Prescription* p = new Prescription(id, appId, patId, docId, tokens[4], tokens[5], tokens[6]);
            storage.add(p);
        }
    }
    delete[] tokens;
    file.close();
}

void FileHandler::saveAllPatients(Storage<Patient*>& storage) {
    std::ofstream file("patients.txt", std::ios::trunc);
    if (!file.is_open()) return;
    
    Patient** data = storage.getAll();
    int size = storage.size();
    
    for (int i = 0; i < size; ++i) {
        if (data[i] != nullptr) {
            char balanceStr[20];
            StringUtils::floatToString(data[i]->getBalance(), balanceStr);
            
            file << data[i]->getId() << ","
                 << data[i]->getName() << ","
                 << data[i]->getAge() << ","
                 << data[i]->getGender() << ","
                 << data[i]->getContact() << ","
                 << data[i]->getPassword() << ","
                 << balanceStr << "\n";
        }
    }
    file.close();
}

void FileHandler::saveAllDoctors(Storage<Doctor*>& storage) {
    std::ofstream file("doctors.txt", std::ios::trunc);
    if (!file.is_open()) return;
    
    Doctor** data = storage.getAll();
    int size = storage.size();
    
    for (int i = 0; i < size; ++i) {
        if (data[i] != nullptr) {
            char feeStr[20];
            StringUtils::floatToString(data[i]->getFee(), feeStr);
            
            file << data[i]->getId() << ","
                 << data[i]->getName() << ","
                 << data[i]->getSpecialization() << ","
                 << data[i]->getContact() << ","
                 << data[i]->getPassword() << ","
                 << feeStr << "\n";
        }
    }
    file.close();
}

void FileHandler::saveAllAppointments(Storage<Appointment*>& storage) {
    std::ofstream file("appointments.txt", std::ios::trunc);
    if (!file.is_open()) return;
    
    Appointment** data = storage.getAll();
    int size = storage.size();
    
    for (int i = 0; i < size; ++i) {
        if (data[i] != nullptr) {
            file << data[i]->getId() << ","
                 << data[i]->getPatientId() << ","
                 << data[i]->getDoctorId() << ","
                 << data[i]->getDate() << ","
                 << data[i]->getTimeSlot() << ","
                 << data[i]->getStatus() << "\n";
        }
    }
    file.close();
}

void FileHandler::saveAllBills(Storage<Bill*>& storage) {
    std::ofstream file("bills.txt", std::ios::trunc);
    if (!file.is_open()) return;
    
    Bill** data = storage.getAll();
    int size = storage.size();
    
    for (int i = 0; i < size; ++i) {
        if (data[i] != nullptr) {
            char amtStr[20];
            StringUtils::floatToString(data[i]->getAmount(), amtStr);
            
            file << data[i]->getId() << ","
                 << data[i]->getPatientId() << ","
                 << data[i]->getAppointmentId() << ","
                 << amtStr << ","
                 << data[i]->getStatus() << ","
                 << data[i]->getDate() << "\n";
        }
    }
    file.close();
}

void FileHandler::saveAllPrescriptions(Storage<Prescription*>& storage) {
    std::ofstream file("prescriptions.txt", std::ios::trunc);
    if (!file.is_open()) return;
    
    Prescription** data = storage.getAll();
    int size = storage.size();
    
    for (int i = 0; i < size; ++i) {
        if (data[i] != nullptr) {
            file << data[i]->getId() << ","
                 << data[i]->getAppointmentId() << ","
                 << data[i]->getPatientId() << ","
                 << data[i]->getDoctorId() << ","
                 << data[i]->getDate() << ","
                 << data[i]->getMedicines() << ","
                 << data[i]->getNotes() << "\n";
        }
    }
    file.close();
}

void FileHandler::logSecurityEvent(const char* role, int enteredId, const char* result) {
    std::ofstream file("security_log.txt", std::ios::app);
    if (!file.is_open()) return;

    time_t t = time(0);
    struct tm* now = localtime(&t);
    
    // Format: DD-MM-YYYY HH:MM:SS
    int day = now->tm_mday;
    int month = now->tm_mon + 1;
    int year = now->tm_year + 1900;
    int hour = now->tm_hour;
    int min = now->tm_min;
    int sec = now->tm_sec;
    
    char dStr[5], mStr[5], yStr[10], hrStr[5], mnStr[5], scStr[5];
    StringUtils::intToString(day, dStr);
    StringUtils::intToString(month, mStr);
    StringUtils::intToString(year, yStr);
    StringUtils::intToString(hour, hrStr);
    StringUtils::intToString(min, mnStr);
    StringUtils::intToString(sec, scStr);

    file << dStr << "-" << mStr << "-" << yStr << " " 
         << hrStr << ":" << mnStr << ":" << scStr << ","
         << role << "," << enteredId << "," << result << "\n";
    
    file.close();
}

void FileHandler::dischargePatientRecords(int patientId, Storage<Patient*>& patients, Storage<Appointment*>& appointments, Storage<Prescription*>& prescriptions, Storage<Bill*>& bills) {
    std::ofstream file("discharged.txt", std::ios::app);
    if (!file.is_open()) return;

    Patient* p = patients.findById(patientId);
    if (p != nullptr) {
        char balanceStr[20];
        StringUtils::floatToString(p->getBalance(), balanceStr);
        file << p->getId() << "," << p->getName() << "," << p->getAge() << "," 
             << p->getGender() << "," << p->getContact() << "," 
             << p->getPassword() << "," << balanceStr << "\n";
        patients.removeById(patientId);
        saveAllPatients(patients);
    }

    Appointment** appts = appointments.getAll();
    int aSize = appointments.size();
    for (int i = aSize - 1; i >= 0; --i) {
        if (appts[i] != nullptr && appts[i]->getPatientId() == patientId) {
            file << "APPT," << appts[i]->getId() << "," << appts[i]->getDoctorId() << "," << appts[i]->getDate() << "," << appts[i]->getTimeSlot() << "," << appts[i]->getStatus() << "\n";
            appointments.removeById(appts[i]->getId());
        }
    }
    saveAllAppointments(appointments);

    Prescription** prescs = prescriptions.getAll();
    int pSize = prescriptions.size();
    for (int i = pSize - 1; i >= 0; --i) {
        if (prescs[i] != nullptr && prescs[i]->getPatientId() == patientId) {
            file << "PRESC," << prescs[i]->getId() << "," << prescs[i]->getDoctorId() << "," << prescs[i]->getDate() << "," << prescs[i]->getMedicines() << "\n";
            prescriptions.removeById(prescs[i]->getId());
        }
    }
    saveAllPrescriptions(prescriptions);

    Bill** allBills = bills.getAll();
    int bSize = bills.size();
    for (int i = bSize - 1; i >= 0; --i) {
        if (allBills[i] != nullptr && allBills[i]->getPatientId() == patientId) {
            file << "BILL," << allBills[i]->getId() << "," << allBills[i]->getAmount() << "," << allBills[i]->getStatus() << "," << allBills[i]->getDate() << "\n";
            bills.removeById(allBills[i]->getId());
        }
    }
    saveAllBills(bills);

    file.close();
}
