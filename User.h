#pragma once
#include <string>
#include <iostream>
#include "Vehicle.h"
using namespace std;

const int TYPE_BUYER = 0;
const int TYPE_SELLER = 1;
const int TYPE_ADMIN = 2;

class Seller;
class User {
protected:
    const int userID;
    string userName;
    string email;
    string contactNo;
    int userType;
    static int totalUsers;

public:
    User();
    User(string name, string em, string contact, int type);

    virtual void displayInfo() const;
    bool verifyCredentials(string inputEmail) const;
    void updateProfile(string newName, string newContact);

    int getUserID() const { return userID; }
    int getUserType() const { return userType; }
    string getUserName() const { return userName; }
    string getEmail() const { return email; }

    static int getTotalUsers() { return totalUsers; }
    virtual ~User() {}
};

class Seller : public User {
private:
    double sellerRating;
    int totalListings;
    bool verifiedBadge;
    bool showPhoneNumber;
    Vehicle* listings[50];

public:
    Seller();
    Seller(string name, string em, string contact);

    void displayInfo() const override;
    void listVehicle(Vehicle* v);
    void updateListing(int index, Vehicle* newVehicle);
    void removeListing(int index);
    void featureListing(int index);
    void viewStats() const;
    void updateRating(double newRating);
    void togglePhoneVisibility();

    bool isPhoneVisible() const { return showPhoneNumber; }
    string getContactNo() const { return (showPhoneNumber ? contactNo : "Hidden"); }
};

class Buyer : public User {
private:
    Vehicle* savedVehicles[50];
    int savedCount;
    double budget;
    string preferredBrand;
    string preferredCity;

public:
    Buyer();
    Buyer(string name, string em, string contact, double bud, string city);

    void displayInfo() const override;
    void saveFavorite(Vehicle* v);
    void removeFavorite(int index);
    void viewFavorites() const;
    void sendMessage(Seller* seller, string msg);
    void compareVehicles(const Vehicle* v1, const Vehicle* v2) const;

    void setBudget(double b) { budget = b; }
    void setPreferredBrand(string b) { preferredBrand = b; }
    void setPreferredCity(string c) { preferredCity = c; }
    bool isWithinBudget(const Vehicle* v) const { return v->getPrice() <= budget; }
    string getPreferredCity() const { return preferredCity; }
};

class Admin : public User {
private:
    const int adminID;
    int permissionsLevel;

public:
    Admin(string name, string em, string contact, int level);

    void approveListing(Vehicle* v);
    void removeListing(Vehicle* v);
    void certifyVehicle(Vehicle* v, class InspectionReport* r);
    void manageUsers(User* users[], int count);
    void generateReport(Vehicle* vehicles[], int count);
    void displayInfo() const override;
};
