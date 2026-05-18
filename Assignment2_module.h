#pragma once
#include <iostream>
#include <string>
using namespace std;

class IDisplay2 { public: virtual void display() const = 0; virtual ~IDisplay2(){} };

class SimpleVehicle2 : public IDisplay2 {
protected:
    int id;
    string name;
    double price;
    static int cnt;
public:
    SimpleVehicle2(): id(++cnt), name("Veh"), price(0) {}
    SimpleVehicle2(string n, double p): id(++cnt), name(n), price(p) {}
    void display() const override { cout << "SV " << id << ": " << name << " Rs." << price << endl; }
    double getPrice() const { return price; }
    friend double operator+(const SimpleVehicle2& a, const SimpleVehicle2& b);
    friend bool operator==(const SimpleVehicle2& a, const SimpleVehicle2& b);
};

int SimpleVehicle2::cnt = 0;
double operator+(const SimpleVehicle2& a, const SimpleVehicle2& b) { return a.price + b.price; }
bool operator==(const SimpleVehicle2& a, const SimpleVehicle2& b) { return a.price == b.price && a.name == b.name; }

class Wallet2 {
private:
    double bal;
public:
    Wallet2(): bal(0) {}
    Wallet2(double b): bal(b) {}
    friend bool transfer(Wallet2& from, Wallet2& to, double amt);
    friend double viewBalance(const Wallet2& w);
};
bool transfer(Wallet2& from, Wallet2& to, double amt) { if (from.bal>=amt) { from.bal-=amt; to.bal+=amt; return true; } return false; }
double viewBalance(const Wallet2& w) { return w.bal; }

class BaseUser2 { protected: int id; string n; static int ucnt; public: BaseUser2(): id(++ucnt), n("U") {} virtual void displayInfo() const { cout<<"U"<<id<<":"<<n<<"\n";} };
int BaseUser2::ucnt = 0;

class Buyer2 : public BaseUser2 { double budget; public: Buyer2(string name,double b): budget(b){ n=name;} void displayInfo() const override { cout<<"Buyer2 "<<id<<":"<<n<<" B="<<budget<<"\n";} };

class Seller2 : public BaseUser2 { double rating; public: Seller2(string name): rating(0){ n=name;} double getRating() const { return rating; } friend double getSellerRating2(const Seller2& s); };
double getSellerRating2(const Seller2& s){ return s.rating; }
