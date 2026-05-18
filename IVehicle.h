#pragma once
#include <string>
class IVehicle {
public:
    virtual void display() const = 0;
    virtual double getPrice() const = 0;
    virtual int getID() const = 0;
    virtual ~IVehicle() {}
};
