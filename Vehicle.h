#pragma once
#include <string>
#include <iostream>
using namespace std;

const int FUEL_PETROL = 0;
const int FUEL_DIESEL = 1;
const int FUEL_CNG = 2;
const int FUEL_ELECTRIC = 3;
const int FUEL_HYBRID = 4;

const int TRANS_MANUAL = 0;
const int TRANS_AUTOMATIC = 1;

const int CONDITION_NEW = 0;
const int CONDITION_USED = 1;

class Vehicle {
protected:
    const int vehicleID;
    string brand;
    string model;
    int year;
    double price;
    int mileage;
    bool isApproved;
    string city;
    string color;
    int condition;
    string registeredCity;
    bool isFeatured;
    bool isPakWheelsCertified;
    string province;
    bool hasSunroof;
    string bodyType;
    static int totalVehicles;

public:
    Vehicle();
    Vehicle(string br, string md, int yr, double pr, int mil, string ct, string col, int cond, string regCity);
    Vehicle(const Vehicle& v);

    int getVehicleID() const { return vehicleID; }
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    int getYear() const { return year; }
    double getPrice() const { return price; }
    int getMileage() const { return mileage; }
    bool getApprovalStatus() const { return isApproved; }
    string getCity() const { return city; }
    string getColor() const { return color; }
    int getCondition() const { return condition; }
    string getRegisteredCity() const { return registeredCity; }
    bool getFeaturedStatus() const { return isFeatured; }
    bool getCertifiedStatus() const { return isPakWheelsCertified; }
    string getProvince() const { return province; }
    bool getSunroof() const { return hasSunroof; }
    string getBodyType() const { return bodyType; }

    void setBrand(string br) { brand = br; }
    void setModel(string md) { model = md; }
    void setYear(int yr) { year = yr; }
    void setPrice(double pr) { price = pr; }
    void setMileage(int mil) { mileage = mil; }
    void setApprovalStatus(bool s) { isApproved = s; }
    void setCity(string ct) { city = ct; }
    void setColor(string col) { color = col; }
    void setCondition(int cond) { condition = cond; }
    void setRegisteredCity(string rc) { registeredCity = rc; }
    void setFeatured(bool f) { isFeatured = f; }
    void setCertified(bool c) { isPakWheelsCertified = c; }
    void setProvince(string p) { province = p; }
    void setSunroof(bool s) { hasSunroof = s; }
    void setBodyType(string bt) { bodyType = bt; }

    string getConditionName() const;
    virtual void displayDetails() const;
    double calculatePriceWithTax() const;
    bool validateListing() const;
    int compareWith(const Vehicle& v) const;

    static int getTotalVehicles() { return totalVehicles; }
    virtual ~Vehicle() {}
};

class Car : public Vehicle {
private:
    int fuelType;
    int transmission;
    int engineCapacity;
    const int carCode;

public:
    Car();
    Car(string br, string md, int yr, double pr, int mil, int ft, int trans, int engine, string ct, string col, int cond, string regCity);
    Car(const Car& c);

    int getCarCode() const { return carCode; }
    int getFuelType() const { return fuelType; }
    int getTransmission() const { return transmission; }
    int getEngineCC() const { return engineCapacity; }

    void setFuelType(int ft) { fuelType = ft; }
    void setTransmission(int tr) { transmission = tr; }
    void setEngineCC(int cc) { engineCapacity = cc; }

    string getFuelName() const;
    string getTransmissionName() const;
    void displayCarDetails() const;
    double calculateTax() const;
    bool checkInsurance() const;
};
