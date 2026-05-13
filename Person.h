#ifndef PERSON_H
#define PERSON_H

#include "StringUtils.h"

class Person {
protected:
    int id;
    char name[50];
    char password[50];

public:
    Person();
    Person(int id, const char* name, const char* password);
    virtual ~Person() {}

    int getId() const;
    const char* getName() const;
    const char* getPassword() const;

    void setId(int newId);
    void setName(const char* newName);
    void setPassword(const char* newPassword);

    // Pure virtual methods
    virtual void displayProfile() const = 0;
    virtual const char* getRole() const = 0;
};

#endif
