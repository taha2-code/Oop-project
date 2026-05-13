#ifndef VALIDATOR_H
#define VALIDATOR_H

class Validator {
public:
    static bool isValidId(int id);
    static bool isValidDate(const char* date);
    static bool isValidTimeSlot(const char* timeSlot);
    static bool isValidContact(const char* contact);
    static bool isValidPassword(const char* password);
    static bool isValidPositiveFloat(float val);
    static bool isValidMenuChoice(int choice, int min, int max);
};

#endif
