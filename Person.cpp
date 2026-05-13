#include "Person.h"

Person::Person() : id(0) {
    name[0] = '\0';
    password[0] = '\0';
}

Person::Person(int id, const char* name, const char* password) : id(id) {
    if (name != nullptr) {
        StringUtils::stringCopy(this->name, name);
    } else {
        this->name[0] = '\0';
    }

    if (password != nullptr) {
        StringUtils::stringCopy(this->password, password);
    } else {
        this->password[0] = '\0';
    }
}

int Person::getId() const {
    return id;
}

const char* Person::getName() const {
    return name;
}

const char* Person::getPassword() const {
    return password;
}

void Person::setId(int newId) {
    id = newId;
}

void Person::setName(const char* newName) {
    if (newName != nullptr) {
        StringUtils::stringCopy(name, newName);
    }
}

void Person::setPassword(const char* newPassword) {
    if (newPassword != nullptr) {
        StringUtils::stringCopy(password, newPassword);
    }
}
