#include "HospitalException.h"

HospitalException::HospitalException(const char* msg) {
    if (msg != nullptr) {
        StringUtils::stringCopy(message, msg);
    } else {
        message[0] = '\0';
    }
}

const char* HospitalException::what() const {
    return message;
}

FileNotFoundException::FileNotFoundException(const char* msg) : HospitalException(msg) {}

InsufficientFundsException::InsufficientFundsException(const char* msg) : HospitalException(msg) {}

InvalidInputException::InvalidInputException(const char* msg) : HospitalException(msg) {}

SlotUnavailableException::SlotUnavailableException(const char* msg) : HospitalException(msg) {}
