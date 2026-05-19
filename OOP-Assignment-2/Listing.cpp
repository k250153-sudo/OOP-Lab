#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "Vehicle.cpp"

using namespace std;

class Listing {
protected:
    string listingId;
    Vehicle* vehicle;
    double price;
    string status;
    string sellerId;
    string description;

    static int totalListingsCreated;

public:
    Listing() : listingId(""), vehicle(nullptr), price(0), status("pending"), sellerId(""), description("") {}
    Listing(string id, Vehicle* v, double p)
        : listingId(id), vehicle(v), price(p), status("active"), sellerId(""), description("") {
        totalListingsCreated++;
    }
    Listing(string id, Vehicle* v, double p, string sid, string desc)
        : listingId(id), vehicle(v), price(p), status("pending"), sellerId(sid), description(desc) {
        totalListingsCreated++;
    }
    virtual ~Listing() = default;
    virtual void displayListing() const = 0;

    string getListingId()   const { return listingId;   }
    Vehicle* getVehicle()   const { return vehicle;     }
    double getPrice()       const { return price;       }
    string getStatus()      const { return status;      }
    string getSellerId()    const { return sellerId;    }
    string getDescription() const { return description; }
    void setPrice(double p)       { price       = p; }
    void setStatus(string s)      { status      = s; }
    void setDescription(string d) { description = d; }
    void setSellerId(string s)    { sellerId    = s; }

    static int getTotalListingsCreated() { return totalListingsCreated; }

    bool isActive()                          const { return status == "active"; }
    bool matchesBrand(const string& b)       const { return vehicle && vehicle->matchesBrand(b); }
    bool isInPriceRange(double lo, double hi) const { return price >= lo && price <= hi; }

    void display() const {
        cout << fixed << setprecision(0);
        cout << "Listing #" << listingId;
        if (vehicle) cout << " | " << vehicle->getSummary();
        cout << "\n   Price  : Rs. " << price << "  |  Status : " << status << "\n";
        if (!description.empty()) cout << "   Desc   : " << description << "\n";
    }

    bool operator>(const Listing& other) const { return price > other.price; }

    friend class Admin;
};

int Listing::totalListingsCreated = 0;

class StandardListing : public Listing {
public:
    StandardListing() : Listing() {}
    StandardListing(string id, Vehicle* v, double p) : Listing(id, v, p) {}

    void displayListing() const override {
        cout << "[Std Ad #" << listingId << "] Rs." << price << " | Status: " << status << "\n  -> ";
        if (vehicle) vehicle->displayDetails();
    }

    StandardListing operator-(double discount) const { return StandardListing(listingId, vehicle, price - discount); }
};

class FeaturedListing : public Listing {
    int boostDays;
public:
    FeaturedListing() : Listing(), boostDays(0) {}
    FeaturedListing(string id, Vehicle* v, double p, int days) : Listing(id, v, p), boostDays(days) {}

    void displayListing() const override {
        cout << "[FEATURED #" << listingId << "] Rs." << price << " | Boost: " << boostDays << " days | Status: " << status << "\n  -> ";
        if (vehicle) vehicle->displayDetails();
    }

    FeaturedListing& operator++() { boostDays++; return *this; }
};
