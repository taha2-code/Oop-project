#define _CRT_SECURE_NO_WARNINGS
#include "Validator.h"
#include "StringUtils.h"
#include <ctime>

bool Validator::isValidId(int id) {
    return id > 0;
}

bool Validator::isValidDate(const char* date) {
    if (date == nullptr || StringUtils::stringLength(date) != 10) return false;
    
    // Check format DD-MM-YYYY
    if (date[2] != '-' || date[5] != '-') return false;
    
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

    if (day < 1 || day > 31) return false;
    if (month < 1 || month > 12) return false;

    time_t t = time(0);
    struct tm* now = localtime(&t);
    int currentYear = now->tm_year + 1900;

    if (year < currentYear) return false;

    return true;
}

bool Validator::isValidTimeSlot(const char* timeSlot) {
    if (timeSlot == nullptr) return false;
    const char* validSlots[] = {
        "09:00", "10:00", "11:00", "12:00", 
        "13:00", "14:00", "15:00", "16:00"
    };
    for (int i = 0; i < 8; ++i) {
        if (StringUtils::stringCompare(timeSlot, validSlots[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool Validator::isValidContact(const char* contact) {
    if (contact == nullptr || StringUtils::stringLength(contact) != 11) return false;
    for (int i = 0; i < 11; ++i) {
        if (contact[i] < '0' || contact[i] > '9') return false;
    }
    return true;
}

bool Validator::isValidPassword(const char* password) {
    if (password == nullptr) return false;
    return StringUtils::stringLength(password) >= 6;
}

bool Validator::isValidPositiveFloat(float val) {
    return val > 0.0f;
}

bool Validator::isValidMenuChoice(int choice, int min, int max) {
    return choice >= min && choice <= max;
}
