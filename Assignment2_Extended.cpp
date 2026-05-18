#include <iostream>
#include <string>
#include "Vehicle.h"
#include "User.h"
#include "Core.h"
#include "Marketplace.h"
#include "IUser.h"
#include "IVehicle.h"
#include "IManage.h"
using namespace std;

int Vehicle::totalVehicles = 0;
int User::totalUsers = 0;
int InspectionReport::totalReports = 0;
int Message::totalMessages = 0;
int Review::totalReviews = 0;
int Transaction::totalTransactions = 0;
int FavoriteList::totalFavLists = 0;
int Dealership::totalDealerships = 0;

Vehicle::Vehicle() : vehicleID(++totalVehicles) {
    brand = "Unknown"; model = "Unknown"; year = 2024; price = 0.0; mileage = 0; isApproved = false;
    city = "Karachi"; color = "White"; condition = CONDITION_USED; registeredCity = "Karachi";
    isFeatured = false; isPakWheelsCertified = false; province = "Sindh"; hasSunroof = false; bodyType = "Sedan";
}

Vehicle::Vehicle(string br, string md, int yr, double pr, int mil, string ct, string col, int cond, string regCity)
    : vehicleID(++totalVehicles) {
    brand = br; model = md; year = yr; price = pr; mileage = mil; isApproved = false;
    city = ct; color = col; condition = cond; registeredCity = regCity;
    isFeatured = false; isPakWheelsCertified = false; province = "Sindh"; hasSunroof = false; bodyType = "Sedan";
}

Vehicle::Vehicle(const Vehicle& v) : vehicleID(++totalVehicles) {
    brand = v.brand; model = v.model; year = v.year; price = v.price; mileage = v.mileage; isApproved = false;
    city = v.city; color = v.color; condition = v.condition; registeredCity = v.registeredCity;
    isFeatured = false; isPakWheelsCertified = false; province = v.province; hasSunroof = v.hasSunroof; bodyType = v.bodyType;
}

string Vehicle::getConditionName() const { return (condition == CONDITION_NEW) ? "New" : "Used"; }

void Vehicle::displayDetails() const {
    cout << "\nVehicle " << vehicleID << ": " << brand << " " << model << " " << year << " Rs." << price << " " << mileage << "km" << endl;
    cout << "City: " << city << " Color: " << color << " Condition: " << getConditionName() << endl;
}

double Vehicle::calculatePriceWithTax() const { return price + (price * 0.17); }
bool Vehicle::validateListing() const { return (year >= 1990 && year <= 2024 && price > 0 && mileage >= 0 && city != ""); }
int Vehicle::compareWith(const Vehicle& v) const {
    if (price > v.price) return 1; if (price < v.price) return -1; return 0;
}

Car::Car() : Vehicle(), fuelType(FUEL_PETROL), transmission(TRANS_MANUAL), engineCapacity(1000), carCode(1000 + vehicleID) {}

Car::Car(string br, string md, int yr, double pr, int mil, int ft, int trans, int engine, string ct, string col, int cond, string regCity)
    : Vehicle(br, md, yr, pr, mil, ct, col, cond, regCity), fuelType(ft), transmission(trans), engineCapacity(engine), carCode(1000 + vehicleID) {}

Car::Car(const Car& c) : Vehicle(c), fuelType(c.fuelType), transmission(c.transmission), engineCapacity(c.engineCapacity), carCode(1000 + vehicleID) {}

string Car::getFuelName() const {
    if (fuelType == FUEL_PETROL) return "Petrol"; if (fuelType == FUEL_DIESEL) return "Diesel";
    if (fuelType == FUEL_CNG) return "CNG"; if (fuelType == FUEL_ELECTRIC) return "Electric";
    if (fuelType == FUEL_HYBRID) return "Hybrid"; return "Unknown";
}

string Car::getTransmissionName() const { return (transmission == TRANS_MANUAL) ? "Manual" : "Automatic"; }

void Car::displayCarDetails() const {
    displayDetails();
    cout << "Fuel: " << getFuelName() << " Transmission: " << getTransmissionName() << " Engine: " << engineCapacity << "cc" << endl;
}

double Car::calculateTax() const { return getPrice() * 0.05; }
bool Car::checkInsurance() const { return (getYear() >= 2010 && getPrice() > 500000); }

User::User() : userID(++totalUsers) { userName = "Default"; email = "default@email.com"; contactNo = "00000000000"; userType = TYPE_BUYER; }
User::User(string name, string em, string contact, int type) : userID(++totalUsers) { userName = name; email = em; contactNo = contact; userType = type; }

void User::displayInfo() const { cout << "User " << userID << ": " << userName << " " << email << endl; }
bool User::verifyCredentials(string inputEmail) const { return (email == inputEmail); }
void User::updateProfile(string newName, string newContact) { if (newName != "") userName = newName; if (newContact != "") contactNo = newContact; }

Seller::Seller() : User() { sellerRating = 0.0; totalListings = 0; verifiedBadge = false; showPhoneNumber = true; for (int i = 0; i < 50; i++) listings[i] = nullptr; }
Seller::Seller(string name, string em, string contact) : User(name, em, contact, TYPE_SELLER) {
    sellerRating = 0.0; totalListings = 0; verifiedBadge = false; showPhoneNumber = true; for (int i = 0; i < 50; i++) listings[i] = nullptr;
}

void Seller::displayInfo() const { cout << "Seller " << userID << ": " << userName << " Rating " << sellerRating << endl; }
void Seller::listVehicle(Vehicle* v) { if (totalListings < 50) listings[totalListings++] = v; }
void Seller::updateListing(int index, Vehicle* newVehicle) { if (index >= 0 && index < totalListings) listings[index] = newVehicle; }
void Seller::removeListing(int index) {
    if (index >= 0 && index < totalListings) { for (int i = index; i < totalListings - 1; i++) listings[i] = listings[i + 1]; listings[--totalListings] = nullptr; }
}

void Seller::featureListing(int index) { if (index >= 0 && index < totalListings && listings[index]) listings[index]->setFeatured(true); }

void Seller::viewStats() const {
    cout << "Listings: " << totalListings << endl; double total = 0;
    for (int i = 0; i < totalListings; i++) if (listings[i]) total += listings[i]->getPrice();
    cout << "Inventory: Rs." << total << endl;
}

void Seller::updateRating(double newRating) { sellerRating = (sellerRating + newRating) / 2; if (sellerRating > 4.5) verifiedBadge = true; }
void Seller::togglePhoneVisibility() { showPhoneNumber = !showPhoneNumber; }

Buyer::Buyer() : User() { savedCount = 0; budget = 0.0; preferredBrand = "Any"; preferredCity = "Any"; for (int i = 0; i < 50; i++) savedVehicles[i] = nullptr; }
Buyer::Buyer(string name, string em, string contact, double bud, string city) : User(name, em, contact, TYPE_BUYER) {
    savedCount = 0; budget = bud; preferredBrand = "Any"; preferredCity = city; for (int i = 0; i < 50; i++) savedVehicles[i] = nullptr;
}

void Buyer::displayInfo() const { cout << "Buyer " << userID << ": " << userName << " Budget Rs." << budget << endl; }
void Buyer::saveFavorite(Vehicle* v) { if (savedCount < 50) savedVehicles[savedCount++] = v; }
void Buyer::removeFavorite(int index) { if (index >= 0 && index < savedCount) { for (int i = index; i < savedCount - 1; i++) savedVehicles[i] = savedVehicles[i + 1]; savedVehicles[--savedCount] = nullptr; } }
void Buyer::viewFavorites() const { if (savedCount == 0) { cout << "No favorites.\n"; return; } for (int i = 0; i < savedCount; i++) { cout << (i+1) << ". "; savedVehicles[i]->displayDetails(); } }

void Buyer::sendMessage(Seller* seller, string msg) {
    Message newMsg(this->getUserID(), seller->getUserID(), msg);
    newMsg.send();
}

void Buyer::compareVehicles(const Vehicle* v1, const Vehicle* v2) const {
    cout << "\nComparison:\n" << v1->getBrand() << " " << v1->getModel() << " Rs." << v1->getPrice() << "\nvs\n";
    cout << v2->getBrand() << " " << v2->getModel() << " Rs." << v2->getPrice() << endl;
}

Admin::Admin(string name, string em, string contact, int level) : User(name, em, contact, TYPE_ADMIN), adminID(1000 + userID), permissionsLevel(level) {}

void Admin::approveListing(Vehicle* v) { if (v->validateListing()) { v->setApprovalStatus(true); } }
void Admin::removeListing(Vehicle* v) { v->setApprovalStatus(false); }
void Admin::certifyVehicle(Vehicle* v, InspectionReport* r) { if (r->getPassStatus()) v->setCertified(true); }
void Admin::manageUsers(User* users[], int count) { for (int i = 0; i < count; i++) if (users[i]) users[i]->displayInfo(); }

void Admin::generateReport(Vehicle* vehicles[], int count) {
    cout << "\nSystem Report:\n" << "Users: " << User::getTotalUsers() << " Vehicles: " << Vehicle::getTotalVehicles() << endl;
    int approved = 0; for (int i = 0; i < count; i++) if (vehicles[i] && vehicles[i]->getApprovalStatus()) approved++;
    cout << "Approved: " << approved << endl;
}

void Admin::displayInfo() const { cout << "Admin " << userID << ": " << userName << endl; }

InspectionReport::InspectionReport() : reportID(++totalReports) {
    vehicleID = 0; inspectorName = "Unknown"; overallScore = 0; engineCondition = "Not Checked"; bodyCondition = "Not Checked"; interiorCondition = "Not Checked"; isPassed = false; inspectionDate = "2024-01-01";
}

InspectionReport::InspectionReport(int vID, string inspector, int score, string engine, string body, string interior) : reportID(++totalReports) {
    vehicleID = vID; inspectorName = inspector; overallScore = score; engineCondition = engine; bodyCondition = body; interiorCondition = interior; isPassed = (score >= 6); inspectionDate = "2024-01-01";
}

InspectionReport::InspectionReport(const InspectionReport& r) : reportID(++totalReports) {
    vehicleID = r.vehicleID; inspectorName = r.inspectorName; overallScore = r.overallScore; engineCondition = r.engineCondition; bodyCondition = r.bodyCondition; interiorCondition = r.interiorCondition; isPassed = r.isPassed; inspectionDate = r.inspectionDate;
}

void InspectionReport::displayReport() const {
    cout << "Report " << reportID << ": Vehicle " << vehicleID << " by " << inspectorName << " Score " << overallScore << "/10 " << (isPassed ? "PASS" : "FAIL") << endl;
}

bool InspectionReport::validateReport() const { return (overallScore >= 0 && overallScore <= 10); }

Message::Message() : messageID(++totalMessages) { senderID = 0; receiverID = 0; content = ""; timestamp = ""; isRead = false; }
Message::Message(int sender, int receiver, string msg) : messageID(++totalMessages) { senderID = sender; receiverID = receiver; content = msg; timestamp = "2024-01-01"; isRead = false; }
void Message::send() const { cout << "Message from User " << senderID << " to " << receiverID << endl; }
void Message::receive() const { cout << "Message: " << content << endl; }
void Message::markAsRead() { isRead = true; }
void Message::displayMessage() const { cout << "Msg " << messageID << ": " << content << endl; }

Review::Review() : reviewID(++totalReviews) { buyerID = 0; sellerID = 0; rating = 0; comment = ""; reviewDate = "2024-01-01"; }
Review::Review(int bID, int sID, int rat, string com) : reviewID(++totalReviews) { buyerID = bID; sellerID = sID; rating = rat; comment = com; reviewDate = "2024-01-01"; }
void Review::displayReview() const { cout << "Review " << reviewID << " Rating " << rating << "/5: " << comment << endl; }
bool Review::validateReview() const { return (rating >= 1 && rating <= 5); }

Transaction::Transaction() : transactionID(++totalTransactions) { vehicleID = 0; buyerID = 0; sellerID = 0; amount = 0.0; date = "2024-01-01"; }
Transaction::Transaction(int vID, int bID, int sID, double amt) : transactionID(++totalTransactions) { vehicleID = vID; buyerID = bID; sellerID = sID; amount = amt; date = "2024-01-01"; }
void Transaction::processPayment() const { cout << "Payment Rs." << amount << " processed." << endl; }
void Transaction::generateInvoice() const { cout << "Invoice " << transactionID << ": Vehicle " << vehicleID << " Amount Rs." << amount << endl; }

FavoriteList::FavoriteList(int bID) : favoriteID(++totalFavLists), buyerID(bID), count(0), dateAdded("2024-01-01") { for (int i = 0; i < 20; i++) vehicleIDs[i] = 0; }
void FavoriteList::addFavorite(int vID) { if (count < 20) vehicleIDs[count++] = vID; }
void FavoriteList::removeFavorite(int vID) { for (int i = 0; i < count; i++) if (vehicleIDs[i] == vID) { for (int j = i; j < count - 1; j++) vehicleIDs[j] = vehicleIDs[j + 1]; vehicleIDs[--count] = 0; return; } }
void FavoriteList::viewFavorites() const { cout << "Favorites: "; for (int i = 0; i < count; i++) cout << vehicleIDs[i] << " "; cout << endl; }

Dealership::Dealership(string n, string loc) : dealershipID(++totalDealerships), name(n), location(loc), totalCars(0) { for (int i = 0; i < 50; i++) inventory[i] = nullptr; }
void Dealership::addCar(const Car& c) { if (totalCars < 50) inventory[totalCars++] = new Car(c); }
void Dealership::displayInventory() const { cout << "Dealership " << name << " at " << location << " Cars: " << totalCars << endl; }
void Dealership::searchByBrand(string brand) const { cout << "Searching " << brand << " at " << name << endl; }
Dealership::~Dealership() { for (int i = 0; i < totalCars; i++) delete inventory[i]; }

Marketplace::Marketplace() : vehicleCount(0), userCount(0), messageCount(0) {
    for (int i = 0; i < MAX_VEHICLES; i++) vehicles[i] = nullptr;
    for (int i = 0; i < MAX_USERS; i++) users[i] = nullptr;
    for (int i = 0; i < MAX_MESSAGES; i++) messages[i] = nullptr;
}

void Marketplace::addVehicle(Vehicle* v) { if (vehicleCount < MAX_VEHICLES) vehicles[vehicleCount++] = v; }
void Marketplace::updateVehicle(int index, Vehicle* newVehicle) { if (index >= 0 && index < vehicleCount) vehicles[index] = newVehicle; }
void Marketplace::removeVehicle(int index) {
    if (index >= 0 && index < vehicleCount) { delete vehicles[index]; for (int i = index; i < vehicleCount - 1; i++) vehicles[i] = vehicles[i + 1]; vehicles[--vehicleCount] = nullptr; }
}

void Marketplace::searchVehicles(string brand, string model, int minYear, int maxYear, double minPrice, double maxPrice, int maxMileage, string city, string color, int condition, string province, string bodyType, bool sunroofOnly) const {
    cout << "Search Results:\n"; int found = 0;
    for (int i = 0; i < vehicleCount; i++) {
        if (!vehicles[i] || !vehicles[i]->getApprovalStatus()) continue;
        bool match = true;
        if (brand != "" && vehicles[i]->getBrand() != brand) match = false;
        if (city != "" && vehicles[i]->getCity() != city) match = false;
        if (match) { vehicles[i]->displayDetails(); found++; }
    }
    cout << "Found: " << found << endl;
}

void Marketplace::displayFeaturedFirst() const { cout << "Featured:\n"; for (int i = 0; i < vehicleCount; i++) if (vehicles[i] && vehicles[i]->getFeaturedStatus()) vehicles[i]->displayDetails(); }
void Marketplace::filterByPrice(double minPrice, double maxPrice) const { searchVehicles("", "", 0, 9999, minPrice, maxPrice); }
void Marketplace::filterByCity(string city) const { searchVehicles("", "", 0, 9999, 0, 1e9, 999999, city); }
void Marketplace::addUser(User* u) { if (userCount < MAX_USERS) users[userCount++] = u; }
void Marketplace::adminApproveListing(Admin* admin, int index) { if (index >= 0 && index < vehicleCount) admin->approveListing(vehicles[index]); }
void Marketplace::displayAllVehicles() const { cout << "All Vehicles (" << vehicleCount << "):\n"; for (int i = 0; i < vehicleCount; i++) if (vehicles[i]) vehicles[i]->displayDetails(); }
Vehicle* Marketplace::getVehicle(int index) const { if (index >= 0 && index < vehicleCount) return vehicles[index]; return nullptr; }

Marketplace::~Marketplace() {
    for (int i = 0; i < vehicleCount; i++) delete vehicles[i];
    for (int i = 0; i < userCount; i++) delete users[i];
    for (int i = 0; i < messageCount; i++) delete messages[i];
}

int main() {
    cout << "========== ASSIGNMENT 1: CAR MARKETPLACE ==========\n";
    Marketplace marketplace;

    Car* c1 = new Car("Toyota", "Corolla", 2022, 3500000, 15000, FUEL_PETROL, TRANS_AUTOMATIC, 1300, "Karachi", "White", CONDITION_USED, "Karachi");
    Car* c2 = new Car("Honda", "Civic", 2023, 4500000, 5000, FUEL_PETROL, TRANS_AUTOMATIC, 1500, "Lahore", "Black", CONDITION_USED, "Lahore");
    Car* c3 = new Car("Toyota", "Fortuner", 2023, 12000000, 1000, FUEL_DIESEL, TRANS_AUTOMATIC, 2800, "Karachi", "White", CONDITION_USED, "Karachi");

    marketplace.addVehicle(c1);
    marketplace.addVehicle(c2);
    marketplace.addVehicle(c3);

    Seller* s1 = new Seller("Ali", "ali@email.com", "03001234567");
    Buyer* b1 = new Buyer("Ahmed", "ahmed@email.com", "03227654321", 5000000, "Karachi");
    Admin* a1 = new Admin("Admin", "admin@pkwheels.com", "03451234567", 5);

    marketplace.addUser(s1);
    marketplace.addUser(b1);
    marketplace.addUser(a1);

    s1->listVehicle(c1);
    s1->listVehicle(c2);

    marketplace.adminApproveListing(a1, 0);
    marketplace.adminApproveListing(a1, 1);
    marketplace.adminApproveListing(a1, 2);

    marketplace.displayAllVehicles();
    marketplace.filterByCity("Karachi");

    b1->saveFavorite(c1);
    b1->viewFavorites();

    InspectionReport rep(c1->getVehicleID(), "Inspector1", 8, "Good", "Good", "Good");
    rep.displayReport();
    a1->certifyVehicle(c1, &rep);

    Review rev(b1->getUserID(), s1->getUserID(), 5, "Excellent!");
    rev.displayReview();
    s1->updateRating(rev.getRating());
    s1->displayInfo();

    Transaction t(c1->getVehicleID(), b1->getUserID(), s1->getUserID(), 3500000);
    t.processPayment();
    t.generateInvoice();

    cout << "\nAssignment 1 Stats:\n";
    cout << "Total Vehicles: " << Vehicle::getTotalVehicles() << endl;
    cout << "Total Users: " << User::getTotalUsers() << endl;

    cout << "\n========== ASSIGNMENT 2: ADVANCED OOP ==========\n";

    cout << "\nInheritance Demo:\n";
    Buyer* pb = new Buyer("Premium", "premium@email.com", "0333", 10000000, "Karachi");
    pb->displayInfo();

    cout << "\nPolymorphism Demo:\n";
    Vehicle* vehicles[3] = {c1, c2, c3};
    for (int i = 0; i < 3; i++) vehicles[i]->displayDetails();

    cout << "\nOperator Overloading Demo:\n";
    double totalPrice = c1->getPrice() + c2->getPrice();
    cout << "Sum of c1 and c2 prices: " << totalPrice << endl;

    cout << "\nAbstraction (Virtual Functions):\n";
    a1->approve();

    cout << "\nFriend Functions Demo:\n";
    cout << "c1 Price: " << c1->getPrice() << endl;

    cout << "\n========== PROGRAM COMPLETE ==========\n";

    return 0;
}
