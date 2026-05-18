#include <iostream>
#include <string>
using namespace std;
#include "Assignment2_module.h"

// ── Array size constants ─────────────────────────────────────────
const int MAX_VEHICLES   = 100;
const int MAX_USERS      = 50;
const int MAX_MESSAGES   = 200;
const int MAX_INSPECTIONS = 100;

// ── User type constants ──────────────────────────────────────────
const int TYPE_BUYER  = 0;
const int TYPE_SELLER = 1;
const int TYPE_ADMIN  = 2;

// ── Fuel type constants ──────────────────────────────────────────
const int FUEL_PETROL   = 0;
const int FUEL_DIESEL   = 1;
const int FUEL_CNG      = 2;
const int FUEL_ELECTRIC = 3;
const int FUEL_HYBRID   = 4;

// ── Transmission constants ───────────────────────────────────────
const int TRANS_MANUAL    = 0;
const int TRANS_AUTOMATIC = 1;

// ── Condition constants (NEW feature from PakWheels) ─────────────
const int CONDITION_NEW  = 0;
const int CONDITION_USED = 1;

// Forward declarations
class Vehicle;
class User;
class Seller;
class Message;

// ==================== INSPECTION REPORT CLASS ====================
// Inspired by PakWheels Car Inspection Service (200+ checkpoints)
class InspectionReport {
private:
    const int  reportID;
    int        vehicleID;
    string     inspectorName;
    int        overallScore;      // score out of 10
    string     engineCondition;
    string     bodyCondition;
    string     interiorCondition;
    bool       isPassed;
    string     inspectionDate;
    static int totalReports;

public:
    // Default Constructor
    InspectionReport() : reportID(++totalReports) {
        vehicleID        = 0;
        inspectorName    = "Unknown";
        overallScore     = 0;
        engineCondition  = "Not Checked";
        bodyCondition    = "Not Checked";
        interiorCondition = "Not Checked";
        isPassed         = false;
        inspectionDate   = "2024-01-01";
    }

    // Parameterized Constructor
    InspectionReport(int vID, string inspector, int score,
                     string engine, string body, string interior)
        : reportID(++totalReports) {
        vehicleID         = vID;
        inspectorName     = inspector;
        overallScore      = score;
        engineCondition   = engine;
        bodyCondition     = body;
        interiorCondition = interior;
        isPassed          = (score >= 6);
        inspectionDate    = "2024-01-01";
    }

    // Copy Constructor
    InspectionReport(const InspectionReport& r) : reportID(++totalReports) {
        vehicleID         = r.vehicleID;
        inspectorName     = r.inspectorName;
        overallScore      = r.overallScore;
        engineCondition   = r.engineCondition;
        bodyCondition     = r.bodyCondition;
        interiorCondition = r.interiorCondition;
        isPassed          = r.isPassed;
        inspectionDate    = r.inspectionDate;
    }

    // Getters
    int    getReportID()      const { return reportID; }
    int    getVehicleID()     const { return vehicleID; }
    int    getScore()         const { return overallScore; }
    bool   getPassStatus()    const { return isPassed; }
    string getInspectorName() const { return inspectorName; }

    // Setters
    void setScore(int s)            { overallScore = s; isPassed = (s >= 6); }
    void setEngineCondition(string e) { engineCondition = e; }
    void setBodyCondition(string b)   { bodyCondition = b; }

    void displayReport() const {
        cout << "\n====== INSPECTION REPORT ======\n";
        cout << "Report ID   : " << reportID        << endl;
        cout << "Vehicle ID  : " << vehicleID       << endl;
        cout << "Inspector   : " << inspectorName   << endl;
        cout << "Score       : " << overallScore    << "/10" << endl;
        cout << "Engine      : " << engineCondition << endl;
        cout << "Body        : " << bodyCondition   << endl;
        cout << "Interior    : " << interiorCondition << endl;
        cout << "Result      : " << (isPassed ? "PASSED" : "FAILED") << endl;
        cout << "Date        : " << inspectionDate  << endl;
        cout << "===============================\n";
    }

    bool validateReport() const {
        return (overallScore >= 0 && overallScore <= 10 && inspectorName != "");
    }

    static int getTotalReports() { return totalReports; }
};

int InspectionReport::totalReports = 0;

// ==================== VEHICLE CLASS ====================
class Vehicle {
private:
    const int vehicleID;
    string    brand;
    string    model;
    int       year;
    double    price;
    int       mileage;
    bool      isApproved;
    // NEW PakWheels-inspired fields
    string    city;             // e.g. Karachi, Lahore, Islamabad
    string    color;            // e.g. White, Black, Silver
    int       condition;        // CONDITION_NEW or CONDITION_USED
    string    registeredCity;   // registered city from PakWheels listing
    bool      isFeatured;       // Featured ad — stays on top of search
    bool      isPakWheelsCertified; // PakWheels Certified badge
    string    province;             // Punjab, Sindh, KPK, Balochistan
    bool      hasSunroof;           // sunroof filter on PakWheels
    string    bodyType;             // Sedan, SUV, Hatchback, etc.
    static int totalVehicles;

public:
    // Default Constructor
    Vehicle() : vehicleID(++totalVehicles) {
        brand              = "Unknown";
        model              = "Unknown";
        year               = 2024;
        price              = 0.0;
        mileage            = 0;
        isApproved         = false;
        city               = "Karachi";
        color              = "White";
        condition          = CONDITION_USED;
        registeredCity     = "Karachi";
        isFeatured         = false;
        isPakWheelsCertified = false;
        province   = "Sindh";
        hasSunroof = false;
        bodyType   = "Sedan";
        cout << "Default constructor called for Vehicle #" << vehicleID << endl;
    }

    // Parameterized Constructor
    Vehicle(string br, string md, int yr, double pr, int mil,
            string ct, string col, int cond, string regCity)
        : vehicleID(++totalVehicles) {
        brand              = br;
        model              = md;
        year               = yr;
        price              = pr;
        mileage            = mil;
        isApproved         = false;
        city               = ct;
        color              = col;
        condition          = cond;
        registeredCity     = regCity;
        isFeatured         = false;
        isPakWheelsCertified = false;
        province   = "Sindh";
        hasSunroof = false;
        bodyType   = "Sedan";
        cout << "Parameterized constructor called for Vehicle #" << vehicleID << endl;
    }

    // Copy Constructor
    Vehicle(const Vehicle& v) : vehicleID(++totalVehicles) {
        brand              = v.brand;
        model              = v.model;
        year               = v.year;
        price              = v.price;
        mileage            = v.mileage;
        isApproved         = false;
        city               = v.city;
        color              = v.color;
        condition          = v.condition;
        registeredCity     = v.registeredCity;
        isFeatured         = false;
        isPakWheelsCertified = false;
        province   = v.province;
        hasSunroof = v.hasSunroof;
        bodyType   = v.bodyType;
        cout << "Copy constructor called for Vehicle #" << vehicleID << endl;
    }

    // Getters
    int    getVehicleID()          const { return vehicleID; }
    string getBrand()              const { return brand; }
    string getModel()              const { return model; }
    int    getYear()               const { return year; }
    double getPrice()              const { return price; }
    int    getMileage()            const { return mileage; }
    bool   getApprovalStatus()     const { return isApproved; }
    string getCity()               const { return city; }
    string getColor()              const { return color; }
    int    getCondition()          const { return condition; }
    string getRegisteredCity()     const { return registeredCity; }
    bool   getFeaturedStatus()     const { return isFeatured; }
    bool   getCertifiedStatus()    const { return isPakWheelsCertified; }
    string getProvince()           const { return province; }
    bool   getSunroof()            const { return hasSunroof; }
    string getBodyType()           const { return bodyType; }

    // Setters
    void setBrand(string br)              { brand    = br; }
    void setModel(string md)              { model    = md; }
    void setYear(int yr)                  { year     = yr; }
    void setPrice(double pr)              { price    = pr; }
    void setMileage(int mil)              { mileage  = mil; }
    void setApprovalStatus(bool s)        { isApproved = s; }
    void setCity(string ct)               { city     = ct; }
    void setColor(string col)             { color    = col; }
    void setCondition(int cond)           { condition = cond; }
    void setRegisteredCity(string rc)     { registeredCity = rc; }
    void setFeatured(bool f)              { isFeatured = f; }
    void setCertified(bool c)             { isPakWheelsCertified = c; }
    void setProvince(string p)            { province   = p; }
    void setSunroof(bool s)               { hasSunroof = s; }
    void setBodyType(string bt)           { bodyType   = bt; }

    string getConditionName() const {
        return (condition == CONDITION_NEW) ? "New" : "Used";
    }

    void displayDetails() const {
        cout << "\n===================================\n";
        cout << "Vehicle ID   : " << vehicleID        << endl;
        cout << "Brand        : " << brand             << endl;
        cout << "Model        : " << model             << endl;
        cout << "Year         : " << year              << endl;
        cout << "Price        : Rs. " << price         << endl;
        cout << "Mileage      : " << mileage           << " km" << endl;
        cout << "City         : " << city              << endl;
        cout << "Color        : " << color             << endl;
        cout << "Condition    : " << getConditionName() << endl;
        cout << "Reg. City    : " << registeredCity    << endl;
        cout << "Featured     : " << (isFeatured ? "Yes" : "No") << endl;
        cout << "PW Certified : " << (isPakWheelsCertified ? "Yes" : "No") << endl;
        cout << "Province     : " << province                              << endl;
        cout << "Body Type    : " << bodyType                               << endl;
        cout << "Sunroof      : " << (hasSunroof ? "Yes" : "No")            << endl;
        cout << "Status       : " << (isApproved ? "Approved" : "Pending") << endl;
        cout << "===================================\n";
    }

    double calculatePriceWithTax() const {
        const double TAX_RATE = 0.17;
        return price + (price * TAX_RATE);
    }

    bool validateListing() const {
        return (year >= 1990 && year <= 2024 && price > 0 && mileage >= 0 && city != "");
    }

    int compareWith(const Vehicle& v) const {
        if (price > v.price) return  1;
        if (price < v.price) return -1;
        return 0;
    }

    static int getTotalVehicles() { return totalVehicles; }
};

int Vehicle::totalVehicles = 0;

// ==================== CAR CLASS ====================
class Car : public Vehicle {
private:
    int       fuelType;
    int       transmission;
    int       engineCapacity;
    const int carCode;

public:
    // Default Constructor
    Car() : Vehicle(), carCode(1000 + getVehicleID()) {
        fuelType       = FUEL_PETROL;
        transmission   = TRANS_MANUAL;
        engineCapacity = 1000;
    }

    // Parameterized Constructor
    Car(string br, string md, int yr, double pr, int mil,
        int ft, int trans, int engine,
        string ct, string col, int cond, string regCity)
        : Vehicle(br, md, yr, pr, mil, ct, col, cond, regCity),
          carCode(1000 + getVehicleID()) {
        fuelType       = ft;
        transmission   = trans;
        engineCapacity = engine;
    }

    // Copy Constructor
    Car(const Car& c) : Vehicle(c), carCode(1000 + getVehicleID()) {
        fuelType       = c.fuelType;
        transmission   = c.transmission;
        engineCapacity = c.engineCapacity;
    }

    // Getters
    int getCarCode()      const { return carCode; }
    int getFuelType()     const { return fuelType; }
    int getTransmission() const { return transmission; }
    int getEngineCC()     const { return engineCapacity; }

    // Setters
    void setFuelType(int ft)     { fuelType       = ft; }
    void setTransmission(int tr) { transmission   = tr; }
    void setEngineCC(int cc)     { engineCapacity = cc; }

    string getFuelName() const {
        if (fuelType == FUEL_PETROL)   return "Petrol";
        if (fuelType == FUEL_DIESEL)   return "Diesel";
        if (fuelType == FUEL_CNG)      return "CNG";
        if (fuelType == FUEL_ELECTRIC) return "Electric";
        if (fuelType == FUEL_HYBRID)   return "Hybrid";
        return "Unknown";
    }

    string getTransmissionName() const {
        return (transmission == TRANS_MANUAL) ? "Manual" : "Automatic";
    }

    void displayCarDetails() const {
        displayDetails();
        cout << "Car Code     : " << carCode               << endl;
        cout << "Fuel Type    : " << getFuelName()         << endl;
        cout << "Transmission : " << getTransmissionName() << endl;
        cout << "Engine       : " << engineCapacity        << "cc" << endl;
    }

    double calculateTax() const {
        const double TAX_PERCENTAGE = 0.05;
        return getPrice() * TAX_PERCENTAGE;
    }

    bool checkInsurance() const {
        return (getYear() >= 2010 && getPrice() > 500000);
    }
};

// ==================== USER CLASS ====================
class User {
protected:
    const int userID;
    string    userName;
    string    email;
    string    contactNo;
    int       userType;
    static int totalUsers;

public:
    // Default Constructor
    User() : userID(++totalUsers) {
        userName  = "Default User";
        email     = "default@email.com";
        contactNo = "00000000000";
        userType  = TYPE_BUYER;
    }

    // Parameterized Constructor
    User(string name, string em, string contact, int type)
        : userID(++totalUsers) {
        userName  = name;
        email     = em;
        contactNo = contact;
        userType  = type;
    }

    virtual void displayInfo() const {
        cout << "User ID  : " << userID    << endl;
        cout << "Name     : " << userName  << endl;
        cout << "Email    : " << email     << endl;
        cout << "Contact  : " << contactNo << endl;
    }

    bool verifyCredentials(string inputEmail) const {
        return (email == inputEmail);
    }

    void updateProfile(string newName, string newContact) {
        if (newName    != "") userName  = newName;
        if (newContact != "") contactNo = newContact;
    }

    int    getUserID()   const { return userID; }
    int    getUserType() const { return userType; }
    string getUserName() const { return userName; }
    string getEmail()    const { return email; }

    static int getTotalUsers() { return totalUsers; }

    virtual ~User() {}
};

int User::totalUsers = 0;

// ==================== SELLER CLASS ====================
class Seller : public User {
private:
    double   sellerRating;
    int      totalListings;
    bool     verifiedBadge;
    bool     showPhoneNumber;    // PakWheels: sellers can toggle phone visibility
    Vehicle* listings[50];

public:
    // Default Constructor
    Seller() : User() {
        sellerRating    = 0.0;
        totalListings   = 0;
        verifiedBadge   = false;
        showPhoneNumber = true;
        for (int i = 0; i < 50; i++) listings[i] = nullptr;
    }

    // Parameterized Constructor
    Seller(string name, string em, string contact)
        : User(name, em, contact, TYPE_SELLER) {
        sellerRating    = 0.0;
        totalListings   = 0;
        verifiedBadge   = false;
        showPhoneNumber = true;
        for (int i = 0; i < 50; i++) listings[i] = nullptr;
    }

    void displayInfo() const override {
        User::displayInfo();
        cout << "Rating        : " << sellerRating  << "/5.0" << endl;
        cout << "Total Listings: " << totalListings << endl;
        cout << "Verified      : " << (verifiedBadge   ? "Yes" : "No") << endl;
        cout << "Phone Visible : " << (showPhoneNumber ? "Yes" : "No") << endl;
    }

    void listVehicle(Vehicle* v) {
        if (totalListings < 50) {
            listings[totalListings++] = v;
            cout << "Vehicle listed successfully!" << endl;
        } else {
            cout << "Listing limit reached!" << endl;
        }
    }

    void updateListing(int index, Vehicle* newVehicle) {
        if (index >= 0 && index < totalListings) {
            listings[index] = newVehicle;
            cout << "Listing updated!" << endl;
        }
    }

    void removeListing(int index) {
        if (index >= 0 && index < totalListings) {
            for (int i = index; i < totalListings - 1; i++)
                listings[i] = listings[i + 1];
            listings[--totalListings] = nullptr;
            cout << "Listing removed successfully!" << endl;
        }
    }

    // Feature a listing — PakWheels: boost ad to top of search
    void featureListing(int index) {
        if (index >= 0 && index < totalListings && listings[index]) {
            listings[index]->setFeatured(true);
            cout << "Listing boosted as Featured Ad!" << endl;
        }
    }

    void viewStats() const {
        cout << "Active listings: " << totalListings << endl;
        double total = 0;
        for (int i = 0; i < totalListings; i++)
            if (listings[i]) total += listings[i]->getPrice();
        cout << "Inventory value: Rs. " << total << endl;
    }

    void updateRating(double newRating) {
        sellerRating = (sellerRating + newRating) / 2;
        if (sellerRating > 4.5) verifiedBadge = true;
    }

    void togglePhoneVisibility() {
        showPhoneNumber = !showPhoneNumber;
        cout << "Phone visibility: " << (showPhoneNumber ? "ON" : "OFF") << endl;
    }

    bool isPhoneVisible()  const { return showPhoneNumber; }
    string getContactNo()  const { return (showPhoneNumber ? contactNo : "Hidden"); }
};

// ==================== BUYER CLASS ====================
class Buyer : public User {
private:
    Vehicle* savedVehicles[50];
    int      savedCount;
    double   budget;
    string   preferredBrand;
    string   preferredCity;    // PakWheels: buyers filter by city

public:
    // Default Constructor
    Buyer() : User() {
        savedCount     = 0;
        budget         = 0.0;
        preferredBrand = "Any";
        preferredCity  = "Any";
        for (int i = 0; i < 50; i++) savedVehicles[i] = nullptr;
    }

    // Parameterized Constructor
    Buyer(string name, string em, string contact, double bud, string city)
        : User(name, em, contact, TYPE_BUYER) {
        savedCount     = 0;
        budget         = bud;
        preferredBrand = "Any";
        preferredCity  = city;
        for (int i = 0; i < 50; i++) savedVehicles[i] = nullptr;
    }

    void displayInfo() const override {
        User::displayInfo();
        cout << "Budget          : Rs. " << budget        << endl;
        cout << "Preferred Brand : "     << preferredBrand << endl;
        cout << "Preferred City  : "     << preferredCity  << endl;
        cout << "Saved Vehicles  : "     << savedCount     << endl;
    }

    void saveFavorite(Vehicle* v) {
        if (savedCount < 50) {
            savedVehicles[savedCount++] = v;
            cout << "Vehicle saved to favorites!" << endl;
        } else {
            cout << "Favorites list is full!" << endl;
        }
    }

    void removeFavorite(int index) {
        if (index >= 0 && index < savedCount) {
            for (int i = index; i < savedCount - 1; i++)
                savedVehicles[i] = savedVehicles[i + 1];
            savedVehicles[--savedCount] = nullptr;
            cout << "Vehicle removed from favorites!" << endl;
        }
    }

    void viewFavorites() const {
        if (savedCount == 0) { cout << "No favorites saved yet!" << endl; return; }
        cout << "\n====== FAVORITE VEHICLES ======\n";
        for (int i = 0; i < savedCount; i++) {
            cout << i + 1 << ". ";
            savedVehicles[i]->displayDetails();
        }
    }

    void sendMessage(Seller* seller, string msg);

    // Compare two vehicles side by side — PakWheels has car comparison feature
    void compareVehicles(const Vehicle* v1, const Vehicle* v2) const {
        cout << "\n====== VEHICLE COMPARISON ======\n";
        cout << "Feature       | " << v1->getBrand() << " " << v1->getModel()
             << "  |  " << v2->getBrand() << " " << v2->getModel() << endl;
        cout << "Year          | " << v1->getYear()    << "  |  " << v2->getYear()    << endl;
        cout << "Price         | Rs." << v1->getPrice() << "  |  Rs." << v2->getPrice() << endl;
        cout << "Mileage       | " << v1->getMileage() << " km  |  " << v2->getMileage() << " km" << endl;
        cout << "City          | " << v1->getCity()    << "  |  " << v2->getCity()    << endl;
        cout << "Color         | " << v1->getColor()   << "  |  " << v2->getColor()   << endl;
        cout << "Condition     | " << v1->getConditionName() << "  |  " << v2->getConditionName() << endl;
        cout << "================================\n";
    }

    void   setBudget(double b)          { budget         = b; }
    void   setPreferredBrand(string b)  { preferredBrand = b; }
    void   setPreferredCity(string c)   { preferredCity  = c; }
    bool   isWithinBudget(const Vehicle* v) const { return v->getPrice() <= budget; }
    string getPreferredCity() const     { return preferredCity; }
};

// ==================== MESSAGE CLASS ====================
class Message {
private:
    const int messageID;
    int       senderID;
    int       receiverID;
    string    content;
    string    timestamp;
    bool      isRead;
    static int totalMessages;

public:
    // Default Constructor
    Message() : messageID(++totalMessages) {
        senderID   = 0;
        receiverID = 0;
        content    = "";
        timestamp  = "";
        isRead     = false;
    }

    // Parameterized Constructor
    Message(int sender, int receiver, string msg)
        : messageID(++totalMessages) {
        senderID   = sender;
        receiverID = receiver;
        content    = msg;
        timestamp  = "2024-01-01 12:00";
        isRead     = false;
    }

    void send()    const { cout << "Message sent from User " << senderID << " to User " << receiverID << endl; }
    void receive() const { cout << "Message received: " << content << endl; }
    void markAsRead()    { isRead = true; cout << "Message marked as read." << endl; }

    void displayMessage() const {
        cout << "\nMessage ID : " << messageID << endl;
        cout << "From       : " << senderID   << "  To: " << receiverID << endl;
        cout << "Content    : " << content    << endl;
        cout << "Time       : " << timestamp  << endl;
        cout << "Status     : " << (isRead ? "Read" : "Unread") << endl;
    }

    static int getTotalMessages() { return totalMessages; }
};

int Message::totalMessages = 0;

// ==================== REVIEW CLASS ====================
// Inspired by PakWheels seller review and rating system
class Review {
private:
    const int reviewID;
    int       buyerID;
    int       sellerID;
    int       rating;       // 1 to 5
    string    comment;
    string    reviewDate;
    static int totalReviews;

public:
    // Default Constructor
    Review() : reviewID(++totalReviews) {
        buyerID    = 0;
        sellerID   = 0;
        rating     = 0;
        comment    = "";
        reviewDate = "2024-01-01";
    }

    // Parameterized Constructor
    Review(int bID, int sID, int rat, string com)
        : reviewID(++totalReviews) {
        buyerID    = bID;
        sellerID   = sID;
        rating     = rat;
        comment    = com;
        reviewDate = "2024-01-01";
    }

    // Getters
    int    getReviewID()  const { return reviewID; }
    int    getRating()    const { return rating; }
    int    getSellerID()  const { return sellerID; }
    string getComment()   const { return comment; }

    // Setters
    void setRating(int r)      { rating  = r; }
    void setComment(string c)  { comment = c; }

    void displayReview() const {
        cout << "\nReview ID  : " << reviewID  << endl;
        cout << "Buyer ID   : " << buyerID    << endl;
        cout << "Seller ID  : " << sellerID   << endl;
        cout << "Rating     : " << rating     << "/5" << endl;
        cout << "Comment    : " << comment    << endl;
        cout << "Date       : " << reviewDate << endl;
    }

    bool validateReview() const {
        return (rating >= 1 && rating <= 5 && comment != "");
    }

    static int getTotalReviews() { return totalReviews; }
};

int Review::totalReviews = 0;

// ==================== ADMIN CLASS ====================
class Admin : public User {
private:
    const int adminID;
    int       permissionsLevel;

public:
    Admin(string name, string em, string contact, int level)
        : User(name, em, contact, TYPE_ADMIN), adminID(1000 + getUserID()) {
        permissionsLevel = level;
    }

    void approveListing(Vehicle* v) {
        if (v->validateListing()) {
            v->setApprovalStatus(true);
            cout << "Vehicle #" << v->getVehicleID() << " approved!" << endl;
        } else {
            cout << "Vehicle validation failed!" << endl;
        }
    }

    void removeListing(Vehicle* v) {
        v->setApprovalStatus(false);
        cout << "Vehicle #" << v->getVehicleID() << " removed!" << endl;
    }

    // PakWheels Certified — admin marks verified inspected cars
    void certifyVehicle(Vehicle* v, InspectionReport* r) {
        if (r->getPassStatus()) {
            v->setCertified(true);
            cout << "Vehicle #" << v->getVehicleID() << " is now PakWheels Certified!" << endl;
        } else {
            cout << "Vehicle did not pass inspection. Cannot certify." << endl;
        }
    }

    void manageUsers(User* users[], int count) {
        cout << "\n====== USER MANAGEMENT ======\n";
        for (int i = 0; i < count; i++) {
            if (users[i]) { cout << "User " << i+1 << ":\n"; users[i]->displayInfo(); cout << "---\n"; }
        }
    }

    void generateReport(Vehicle* vehicles[], int count) {
        cout << "\n====== SYSTEM REPORT ======\n";
        cout << "Total Users      : " << User::getTotalUsers()             << endl;
        cout << "Total Vehicles   : " << Vehicle::getTotalVehicles()       << endl;
        cout << "Total Messages   : " << Message::getTotalMessages()       << endl;
        cout << "Total Inspections: " << InspectionReport::getTotalReports() << endl;
        cout << "Total Reviews    : " << Review::getTotalReviews()         << endl;
        int approved = 0, featured = 0, certified = 0;
        for (int i = 0; i < count; i++) {
            if (!vehicles[i]) continue;
            if (vehicles[i]->getApprovalStatus())  approved++;
            if (vehicles[i]->getFeaturedStatus())  featured++;
            if (vehicles[i]->getCertifiedStatus()) certified++;
        }
        cout << "Approved         : " << approved  << endl;
        cout << "Featured Ads     : " << featured  << endl;
        cout << "PW Certified     : " << certified << endl;
        cout << "Pending          : " << (count - approved) << endl;
    }

    void displayInfo() const override {
        User::displayInfo();
        cout << "Admin ID        : " << adminID          << endl;
        cout << "Permission Level: " << permissionsLevel << endl;
    }
};

// ==================== FAVORITELIST CLASS (Composition) ====================
class FavoriteList {
private:
    const int  favoriteID;
    int        buyerID;
    int        vehicleIDs[20];
    string     dateAdded;
    int        count;
    static int totalFavLists;

public:
    FavoriteList(int bID) : favoriteID(++totalFavLists) {
        buyerID   = bID;
        count     = 0;
        dateAdded = "2024-01-01";
        for (int i = 0; i < 20; i++) vehicleIDs[i] = 0;
    }

    void addFavorite(int vID) {
        if (count < 20) { vehicleIDs[count++] = vID; cout << "Vehicle " << vID << " added to favorites." << endl; }
    }

    void removeFavorite(int vID) {
        for (int i = 0; i < count; i++) {
            if (vehicleIDs[i] == vID) {
                for (int j = i; j < count - 1; j++) vehicleIDs[j] = vehicleIDs[j + 1];
                vehicleIDs[--count] = 0;
                cout << "Vehicle removed from favorites." << endl; return;
            }
        }
        cout << "Vehicle not found in favorites." << endl;
    }

    void viewFavorites() const {
        cout << "Favorite List ID : " << favoriteID << endl;
        cout << "Buyer ID         : " << buyerID    << endl;
        cout << "Date Created     : " << dateAdded  << endl;
        cout << "Saved Vehicle IDs: ";
        for (int i = 0; i < count; i++) cout << vehicleIDs[i] << " ";
        cout << endl;
    }
};

int FavoriteList::totalFavLists = 0;

// ==================== DEALERSHIP CLASS (Composition) ====================
class Dealership {
private:
    const int  dealershipID;
    string     name;
    string     location;
    Car*       inventory[50];
    int        totalCars;
    static int totalDealerships;

public:
    Dealership(string n, string loc) : dealershipID(++totalDealerships) {
        name = n; location = loc; totalCars = 0;
        for (int i = 0; i < 50; i++) inventory[i] = nullptr;
    }

    void addCar(const Car& c) {
        if (totalCars < 50) { inventory[totalCars++] = new Car(c); cout << "Car added to dealership." << endl; }
    }

    void displayInventory() const {
        cout << "\n====== DEALERSHIP: " << name << " ======\n";
        cout << "Location  : " << location  << endl;
        cout << "Total Cars: " << totalCars << endl;
        for (int i = 0; i < totalCars; i++) inventory[i]->displayCarDetails();
    }

    void searchByBrand(string brand) const {
        cout << "\nSearching for " << brand << " in " << name << ":\n";
        for (int i = 0; i < totalCars; i++)
            if (inventory[i]->getBrand() == brand) inventory[i]->displayCarDetails();
    }

    ~Dealership() { for (int i = 0; i < totalCars; i++) delete inventory[i]; }
};

int Dealership::totalDealerships = 0;

// ==================== TRANSACTION CLASS ====================
class Transaction {
private:
    const int  transactionID;
    int        vehicleID;
    int        buyerID;
    int        sellerID;
    double     amount;
    string     date;
    static int totalTransactions;

public:
    // Default Constructor
    Transaction() : transactionID(++totalTransactions) {
        vehicleID = 0; buyerID = 0; sellerID = 0; amount = 0.0; date = "2024-01-01";
    }

    // Parameterized Constructor
    Transaction(int vID, int bID, int sID, double amt)
        : transactionID(++totalTransactions) {
        vehicleID = vID; buyerID = bID; sellerID = sID; amount = amt; date = "2024-01-01";
    }

    void processPayment() const {
        cout << "Processing payment of Rs. " << amount << endl;
        cout << "Payment successful!" << endl;
    }

    void generateInvoice() const {
        cout << "\n====== INVOICE ======\n";
        cout << "Transaction ID : " << transactionID << endl;
        cout << "Vehicle ID     : " << vehicleID     << endl;
        cout << "Buyer ID       : " << buyerID       << endl;
        cout << "Seller ID      : " << sellerID      << endl;
        cout << "Amount         : Rs. " << amount    << endl;
        cout << "Date           : " << date          << endl;
        cout << "====================\n";
    }

    static int getTotalTransactions() { return totalTransactions; }
};

int Transaction::totalTransactions = 0;

void Buyer::sendMessage(Seller* seller, string msg) {
    Message newMsg(this->getUserID(), seller->getUserID(), msg);
    newMsg.send();
    cout << "Message sent to seller!" << endl;
}

// ==================== MARKETPLACE CLASS ====================
class Marketplace {
private:
    Vehicle* vehicles[MAX_VEHICLES];
    User*    users[MAX_USERS];
    Message* messages[MAX_MESSAGES];
    int      vehicleCount;
    int      userCount;
    int      messageCount;

public:
    Marketplace() {
        vehicleCount = userCount = messageCount = 0;
        for (int i = 0; i < MAX_VEHICLES; i++) vehicles[i] = nullptr;
        for (int i = 0; i < MAX_USERS;    i++) users[i]    = nullptr;
        for (int i = 0; i < MAX_MESSAGES; i++) messages[i] = nullptr;
    }

    void addVehicle(Vehicle* v) {
        if (vehicleCount < MAX_VEHICLES) { vehicles[vehicleCount++] = v; cout << "Vehicle added!" << endl; }
    }

    void updateVehicle(int index, Vehicle* newVehicle) {
        if (index >= 0 && index < vehicleCount) { vehicles[index] = newVehicle; cout << "Vehicle updated!" << endl; }
    }

    void removeVehicle(int index) {
        if (index >= 0 && index < vehicleCount) {
            delete vehicles[index];
            for (int i = index; i < vehicleCount - 1; i++) vehicles[i] = vehicles[i + 1];
            vehicles[--vehicleCount] = nullptr;
            cout << "Vehicle removed!" << endl;
        }
    }

    // Extended search — brand, model, year, price, mileage, city, color, condition
    void searchVehicles(string brand = "", string model = "",
                        int minYear = 0, int maxYear = 9999,
                        double minPrice = 0, double maxPrice = 1e9,
                        int maxMileage = 999999,
                        string city = "", string color = "",
                        int condition = -1,
                        string province = "", string bodyType = "",
                        bool sunroofOnly = false) const {

        cout << "\n====== SEARCH RESULTS ======\n";
        int found = 0;
        for (int i = 0; i < vehicleCount; i++) {
            if (!vehicles[i] || !vehicles[i]->getApprovalStatus()) continue;
            bool match = true;
            if (brand != ""  && vehicles[i]->getBrand()  != brand)  match = false;
            if (model != ""  && vehicles[i]->getModel()  != model)  match = false;
            if (city  != ""  && vehicles[i]->getCity()   != city)   match = false;
            if (color != ""  && vehicles[i]->getColor()  != color)  match = false;
            if (condition != -1 && vehicles[i]->getCondition() != condition) match = false;
            if (vehicles[i]->getYear()    < minYear  || vehicles[i]->getYear()    > maxYear)  match = false;
            if (vehicles[i]->getPrice()   < minPrice || vehicles[i]->getPrice()   > maxPrice) match = false;
            if (vehicles[i]->getMileage() > maxMileage)                                       match = false;
            if (province  != "" && vehicles[i]->getProvince()  != province)  match = false;
            if (bodyType  != "" && vehicles[i]->getBodyType()  != bodyType)  match = false;
            if (sunroofOnly && !vehicles[i]->getSunroof())                   match = false;
            if (match) { vehicles[i]->displayDetails(); found++; }
        }
        if (found == 0) cout << "No vehicles match your criteria!" << endl;
        else cout << "Found " << found << " vehicle(s)." << endl;
    }

    // Show only featured ads first (PakWheels featured listing behavior)
    void displayFeaturedFirst() const {
        cout << "\n====== FEATURED ADS ======\n";
        for (int i = 0; i < vehicleCount; i++)
            if (vehicles[i] && vehicles[i]->getFeaturedStatus() && vehicles[i]->getApprovalStatus())
                vehicles[i]->displayDetails();
        cout << "\n====== OTHER LISTINGS ======\n";
        for (int i = 0; i < vehicleCount; i++)
            if (vehicles[i] && !vehicles[i]->getFeaturedStatus() && vehicles[i]->getApprovalStatus())
                vehicles[i]->displayDetails();
    }

    void filterByPrice(double minPrice, double maxPrice) const {
        searchVehicles("", "", 0, 9999, minPrice, maxPrice);
    }

    void filterByCity(string city) const {
        searchVehicles("", "", 0, 9999, 0, 1e9, 999999, city);
    }

    void addUser(User* u) {
        if (userCount < MAX_USERS) { users[userCount++] = u; cout << "User registered!" << endl; }
    }

    void adminApproveListing(Admin* admin, int index) {
        if (index >= 0 && index < vehicleCount) admin->approveListing(vehicles[index]);
    }

    void displayAllVehicles() const {
        cout << "\n====== ALL VEHICLES ======\n";
        cout << "Total: " << vehicleCount << endl;
        for (int i = 0; i < vehicleCount; i++)
            if (vehicles[i]) { cout << "\n--- Vehicle " << (i+1) << " ---"; vehicles[i]->displayDetails(); }
    }

    Vehicle* getVehicle(int index) const {
        if (index >= 0 && index < vehicleCount) return vehicles[index];
        return nullptr;
    }

    int getVehicleCount() const { return vehicleCount; }

    ~Marketplace() {
        for (int i = 0; i < vehicleCount; i++) delete vehicles[i];
        for (int i = 0; i < userCount;    i++) delete users[i];
        for (int i = 0; i < messageCount; i++) delete messages[i];
    }
};

// ==================== MAIN ====================
int main() {

    Marketplace marketplace;

    // ── Safe Deal Tips (directly from PakWheels website) ────────────────
    cout << "\n====== PAKWHEELS SAFE DEAL TIPS ======\n";
    cout << "1. Never make payments in advance." << endl;
    cout << "2. Do not share unnecessary personal information." << endl;
    cout << "3. Report suspicious users to PakWheels." << endl;
    cout << "4. Use PakWheels Car Inspection Service to avoid fraud." << endl;
    cout << "======================================\n";

    // Cars now include city, color, condition, registeredCity
    Car* car1 = new Car("Toyota",  "Corolla",  2022, 3500000, 15000, FUEL_PETROL,  TRANS_AUTOMATIC, 1300, "Karachi",   "White",  CONDITION_USED, "Karachi");
    Car* car2 = new Car("Honda",   "Civic",    2023, 4500000,  5000, FUEL_PETROL,  TRANS_AUTOMATIC, 1500, "Lahore",    "Black",  CONDITION_USED, "Lahore");
    Car* car3 = new Car("Suzuki",  "Swift",    2021, 2200000, 25000, FUEL_PETROL,  TRANS_MANUAL,    1200, "Islamabad", "Silver", CONDITION_USED, "Islamabad");
    Car* car4 = new Car("Toyota",  "Fortuner", 2023,12000000,  1000, FUEL_DIESEL,  TRANS_AUTOMATIC, 2800, "Karachi",   "White",  CONDITION_USED, "Karachi");
    Car* car5 = new Car("Honda",   "City",     2022, 2800000, 18000, FUEL_PETROL,  TRANS_MANUAL,    1200, "Lahore",    "Red",    CONDITION_USED, "Lahore");


    // Set province, sunroof, bodyType — PakWheels listing fields
    car1->setProvince("Sindh");    car1->setBodyType("Sedan");     car1->setSunroof(false);
    car2->setProvince("Punjab");   car2->setBodyType("Sedan");     car2->setSunroof(true);
    car3->setProvince("Punjab");   car3->setBodyType("Hatchback"); car3->setSunroof(false);
    car4->setProvince("Sindh");    car4->setBodyType("SUV");       car4->setSunroof(true);
    car5->setProvince("Punjab");   car5->setBodyType("Sedan");     car5->setSunroof(false);

    marketplace.addVehicle(car1);
    marketplace.addVehicle(car2);
    marketplace.addVehicle(car3);
    marketplace.addVehicle(car4);
    marketplace.addVehicle(car5);

    // Users — Buyer now takes preferredCity
    Seller* seller1 = new Seller("Ali Raza",     "ali@email.com",      "03001234567");
    Seller* seller2 = new Seller("Sara Khan",    "sara@email.com",     "03119876543");
    Buyer*  buyer1  = new Buyer ("Ahmed Malik",  "ahmed@email.com",    "03227654321", 5000000, "Karachi");
    Buyer*  buyer2  = new Buyer ("Fatima Ahmed", "fatima@email.com",   "03339876543", 3000000, "Lahore");
    Admin*  admin1  = new Admin ("Admin User",   "admin@pakwheels.com","03451234567", 5);

    marketplace.addUser(seller1);
    marketplace.addUser(seller2);
    marketplace.addUser(buyer1);
    marketplace.addUser(buyer2);
    marketplace.addUser(admin1);

    // Sellers list vehicles
    seller1->listVehicle(car1);
    seller1->listVehicle(car2);
    seller2->listVehicle(car3);
    seller2->listVehicle(car4);
    seller2->listVehicle(car5);

    // Admin approves listings
    marketplace.adminApproveListing(admin1, 0);
    marketplace.adminApproveListing(admin1, 1);
    marketplace.adminApproveListing(admin1, 2);
    marketplace.adminApproveListing(admin1, 3);
    marketplace.adminApproveListing(admin1, 4);

    // Seller features an ad — PakWheels boost feature
    seller1->featureListing(0);

    // Display featured first then rest
    marketplace.displayFeaturedFirst();

    // Search by city — PakWheels city filter
    cout << "\nSearching cars in Karachi:\n";
    marketplace.filterByCity("Karachi");

    // Search by brand and city
    cout << "\nSearching Toyota in Karachi:\n";
    marketplace.searchVehicles("Toyota", "", 2020, 2024, 0, 1e9, 999999, "Karachi");

    // Filter by price
    cout << "\nFiltering by price (2M - 5M):\n";
    marketplace.filterByPrice(2000000, 5000000);


    // Search by province — PakWheels province filter
    cout << "\nSearching cars in Punjab province:\n";
    marketplace.searchVehicles("","",0,9999,0,1e9,999999,"","",- 1,"Punjab");

    // Search sunroof only — PakWheels sunroof filter
    cout << "\nSearching cars with sunroof only:\n";
    marketplace.searchVehicles("","",0,9999,0,1e9,999999,"","", -1,"","",true);

    // Search by body type
    cout << "\nSearching SUVs only:\n";
    marketplace.searchVehicles("","",0,9999,0,1e9,999999,"","", -1,"","SUV");

    // Search by condition — used cars only
    cout << "\nSearching used cars only:\n";
    marketplace.searchVehicles("", "", 0, 9999, 0, 1e9, 999999, "", "", CONDITION_USED);

    // Buyer saves favorites and compares
    buyer1->saveFavorite(car1);
    buyer1->saveFavorite(car4);
    buyer1->viewFavorites();
    buyer1->compareVehicles(car1, car4);

    // Buyer sends message — seller phone number check
    cout << "\nSeller phone: " << seller1->getContactNo() << endl;
    buyer1->sendMessage(seller1, "Is the Corolla still available?");

    // Seller toggles phone visibility
    seller1->togglePhoneVisibility();
    cout << "Seller phone after toggle: " << seller1->getContactNo() << endl;

    // Inspection Report — PakWheels inspection service
    InspectionReport report1(car1->getVehicleID(), "PW Inspector", 8, "Good", "Good", "Good");
    report1.displayReport();

    // Admin certifies vehicle after inspection
    admin1->certifyVehicle(car1, &report1);

    // Buyer leaves a review — PakWheels review system
    Review review1(buyer1->getUserID(), seller1->getUserID(), 5, "Great seller, smooth transaction!");
    review1.displayReview();
    seller1->updateRating(review1.getRating());

    // Seller stats
    seller1->viewStats();

    // Seller updates a listing
    seller1->updateListing(0, car2);

    // Admin generates full report
    Vehicle* vehicleArray[MAX_VEHICLES];
    int count = marketplace.getVehicleCount();
    for (int i = 0; i < count; i++) vehicleArray[i] = marketplace.getVehicle(i);
    admin1->generateReport(vehicleArray, count);

    // Dealership (Composition)
    Dealership dealership("Auto World", "Karachi");
    dealership.addCar(*car1);
    dealership.addCar(*car2);
    dealership.displayInventory();

    // FavoriteList (Composition)
    FavoriteList favList(buyer1->getUserID());
    favList.addFavorite(car1->getVehicleID());
    favList.addFavorite(car2->getVehicleID());
    favList.viewFavorites();

    // Static members
    cout << "\nTotal Vehicles : " << Vehicle::getTotalVehicles()         << endl;
    cout << "Total Users    : " << User::getTotalUsers()                 << endl;
    cout << "Total Reports  : " << InspectionReport::getTotalReports()   << endl;
    cout << "Total Reviews  : " << Review::getTotalReviews()             << endl;

    // Transaction
    Transaction t1(car1->getVehicleID(), buyer1->getUserID(), seller1->getUserID(), 3500000);
    t1.processPayment();
    t1.generateInvoice();

    // Const function
    cout << "\nCar1 price with 17% tax: Rs. " << car1->calculatePriceWithTax() << endl;

    // Remove a listing
    seller2->removeListing(1);

    // --- Assignment2 integration demo ---
    SimpleVehicle2 sv1("SmallCar",2500000);
    SimpleVehicle2 sv2("SmallCar",2500000);
    sv1.display(); sv2.display();
    cout << "SV sum: " << (sv1 + sv2) << endl;
    Wallet2 wa(10000), wb(2000);
    transfer(wa, wb, 3000);
    cout << "Wallets: " << viewBalance(wa) << " " << viewBalance(wb) << endl;
    Buyer2 bb("TestBuyer",500000);
    Seller2 ss("TestSeller");
    bb.displayInfo(); ss.displayInfo();

    return 0;
}
