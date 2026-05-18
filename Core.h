#pragma once
#include <string>
#include <iostream>
using namespace std;

class InspectionReport {
private:
    const int reportID;
    int vehicleID;
    string inspectorName;
    int overallScore;
    string engineCondition;
    string bodyCondition;
    string interiorCondition;
    bool isPassed;
    string inspectionDate;
    static int totalReports;

public:
    InspectionReport();
    InspectionReport(int vID, string inspector, int score, string engine, string body, string interior);
    InspectionReport(const InspectionReport& r);

    int getReportID() const { return reportID; }
    int getVehicleID() const { return vehicleID; }
    int getScore() const { return overallScore; }
    bool getPassStatus() const { return isPassed; }
    string getInspectorName() const { return inspectorName; }

    void setScore(int s) { overallScore = s; isPassed = (s >= 6); }
    void setEngineCondition(string e) { engineCondition = e; }
    void setBodyCondition(string b) { bodyCondition = b; }

    void displayReport() const;
    bool validateReport() const;
    static int getTotalReports() { return totalReports; }
};

class Message {
private:
    const int messageID;
    int senderID;
    int receiverID;
    string content;
    string timestamp;
    bool isRead;
    static int totalMessages;

public:
    Message();
    Message(int sender, int receiver, string msg);

    void send() const;
    void receive() const;
    void markAsRead();
    void displayMessage() const;
    static int getTotalMessages() { return totalMessages; }
};

class Review {
private:
    const int reviewID;
    int buyerID;
    int sellerID;
    int rating;
    string comment;
    string reviewDate;
    static int totalReviews;

public:
    Review();
    Review(int bID, int sID, int rat, string com);

    int getReviewID() const { return reviewID; }
    int getRating() const { return rating; }
    int getSellerID() const { return sellerID; }
    string getComment() const { return comment; }

    void setRating(int r) { rating = r; }
    void setComment(string c) { comment = c; }

    void displayReview() const;
    bool validateReview() const;
    static int getTotalReviews() { return totalReviews; }
};

class Transaction {
private:
    const int transactionID;
    int vehicleID;
    int buyerID;
    int sellerID;
    double amount;
    string date;
    static int totalTransactions;

public:
    Transaction();
    Transaction(int vID, int bID, int sID, double amt);

    void processPayment() const;
    void generateInvoice() const;
    static int getTotalTransactions() { return totalTransactions; }
};

class FavoriteList {
private:
    const int favoriteID;
    int buyerID;
    int vehicleIDs[20];
    string dateAdded;
    int count;
    static int totalFavLists;

public:
    FavoriteList(int bID);

    void addFavorite(int vID);
    void removeFavorite(int vID);
    void viewFavorites() const;
};

class Dealership {
private:
    const int dealershipID;
    string name;
    string location;
    class Car* inventory[50];
    int totalCars;
    static int totalDealerships;

public:
    Dealership(string n, string loc);

    void addCar(const class Car& c);
    void displayInventory() const;
    void searchByBrand(string brand) const;
    ~Dealership();
};
