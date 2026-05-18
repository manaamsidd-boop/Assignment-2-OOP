#pragma once
#include "Vehicle.h"
#include "User.h"
#include "Core.h"

const int MAX_VEHICLES = 100;
const int MAX_USERS = 50;
const int MAX_MESSAGES = 200;

class Marketplace {
private:
    Vehicle* vehicles[MAX_VEHICLES];
    User* users[MAX_USERS];
    Message* messages[MAX_MESSAGES];
    int vehicleCount;
    int userCount;
    int messageCount;

public:
    Marketplace();

    void addVehicle(Vehicle* v);
    void updateVehicle(int index, Vehicle* newVehicle);
    void removeVehicle(int index);

    void searchVehicles(string brand = "", string model = "", int minYear = 0, int maxYear = 9999,
                        double minPrice = 0, double maxPrice = 1e9, int maxMileage = 999999,
                        string city = "", string color = "", int condition = -1,
                        string province = "", string bodyType = "", bool sunroofOnly = false) const;

    void displayFeaturedFirst() const;
    void filterByPrice(double minPrice, double maxPrice) const;
    void filterByCity(string city) const;

    void addUser(User* u);
    void adminApproveListing(Admin* admin, int index);
    void displayAllVehicles() const;

    Vehicle* getVehicle(int index) const;
    int getVehicleCount() const { return vehicleCount; }

    ~Marketplace();
};
