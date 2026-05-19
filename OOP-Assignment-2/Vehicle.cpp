#pragma once
#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    string make, model, color, fuelType;
    int year, mileage;
public:
    Vehicle() : make("Unknown"), model("Unknown"), color("White"), fuelType("Petrol"), year(2020), mileage(0) {}
    Vehicle(string mk, string md, int y, int m, string c) : make(mk), model(md), year(y), mileage(m), color(c), fuelType("") {}
    Vehicle(string mk, string md, int y, int m, string c, string fuel) : make(mk), model(md), year(y), mileage(m), color(c), fuelType(fuel) {}
    Vehicle(const Vehicle& v) : make(v.make), model(v.model), color(v.color), fuelType(v.fuelType), year(v.year), mileage(v.mileage) {}
    virtual ~Vehicle() = default;
    virtual void displayDetails() const = 0;

    string getMake()     const { return make;     }
    string getModel()    const { return model;    }
    int    getYear()     const { return year;     }
    int    getMileage()  const { return mileage;  }
    string getColor()    const { return color;    }
    string getFuelType() const { return fuelType; }
    void setMake(string m)   { make    = m; }
    void setModel(string m)  { model   = m; }
    void setYear(int y)      { year    = y; }
    void setMileage(int m)   { mileage = m; }

    bool   matchesBrand(const string& b)  const { return make == b; }
    string getSummary()                   const { return to_string(year) + " " + make + " " + model; }
    void   updateMileage(int m)                 { if (m > mileage) mileage = m; }

    bool operator==(const Vehicle& other) const { return make == other.make && model == other.model && year == other.year; }

    friend inline ostream& operator<<(ostream& os, const Vehicle& v) {
        os << v.year << " " << v.make << " " << v.model << " (" << v.mileage << "km)";
        return os;
    }
};

class Car : public Vehicle {
public:
    Car() : Vehicle() {}
    Car(string mk, string md, int y, int m, string c, string fuel) : Vehicle(mk, md, y, m, c, fuel) {}
    Car(const Car& c) : Vehicle(c) {}

    void displayDetails() const override {
        cout << "[Car] " << year << " " << make << " " << model
             << " | " << color << " | " << mileage << " km | " << fuelType << "\n";
    }

    friend inline istream& operator>>(istream& is, Car& c) {
        cout << "Enter Make Model Year Mileage Color Fuel: ";
        is >> c.make >> c.model >> c.year >> c.mileage >> c.color >> c.fuelType;
        return is;
    }
};

class Bike : public Vehicle {
    string engineType;
public:
    Bike() : Vehicle(), engineType("") {}
    Bike(string mk, string md, int y, int m, string c, string eng) : Vehicle(mk, md, y, m, c), engineType(eng) {}
    Bike(const Bike& b) : Vehicle(b), engineType(b.engineType) {}

    void displayDetails() const override {
        cout << "[Bike] " << year << " " << make << " " << model << " | " << engineType << "\n";
    }
};
