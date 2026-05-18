#pragma once
#include <string>
class IUser {
public:
    virtual void displayInfo() const = 0;
    virtual int getID() const = 0;
    virtual ~IUser() {}
};
