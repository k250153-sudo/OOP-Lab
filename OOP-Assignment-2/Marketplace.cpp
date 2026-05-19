#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "User.cpp"
#include "Listing.cpp"
#include "Message.cpp"
#include "SearchFilter.cpp"

using namespace std;

const int MAX_LISTINGS = 50;
const int MAX_SELLERS  = 20;
const int MAX_BUYERS   = 20;
const int MAX_MESSAGES = 100;

class Marketplace {
    Listing* listings[MAX_LISTINGS];
    Seller   sellers[MAX_SELLERS];
    Buyer    buyers[MAX_BUYERS];
    Message* messages[MAX_MESSAGES];
    int listingCount, sellerCount, buyerCount, msgCount;

    const string PLATFORM_NAME;
    const double COMMISSION_RATE;

public:
    Marketplace()
        : listingCount(0), sellerCount(0), buyerCount(0), msgCount(0),
          PLATFORM_NAME("PakWheels Clone"), COMMISSION_RATE(0.02) {
        for (int i = 0; i < MAX_LISTINGS; i++) listings[i] = nullptr;
        for (int i = 0; i < MAX_MESSAGES; i++) messages[i] = nullptr;
    }
    ~Marketplace() {
        for (int i = 0; i < msgCount; i++) delete messages[i];
    }

    int    getListingCount()   const { return listingCount;    }
    int    getSellerCount()    const { return sellerCount;     }
    string getPlatformName()   const { return PLATFORM_NAME;   }
    double getCommissionRate() const { return COMMISSION_RATE; }

    bool addListing(Listing* l) {
        if (listingCount >= MAX_LISTINGS) { cout << "Listings full.\n"; return false; }
        listings[listingCount++] = l;
        cout << "Listing " << l->getListingId() << " added.\n";
        return true;
    }
    bool addSeller(const Seller& s) {
        if (sellerCount >= MAX_SELLERS) return false;
        sellers[sellerCount++] = s;
        return true;
    }
    bool addBuyer(const Buyer& b) {
        if (buyerCount >= MAX_BUYERS) return false;
        buyers[buyerCount++] = b;
        return true;
    }

    bool deleteListing(const string& id) {
        for (int i = 0; i < listingCount; i++) {
            if (listings[i] && listings[i]->getListingId() == id) {
                listings[i]->setStatus("removed");
                cout << "Listing " << id << " removed.\n";
                return true;
            }
        }
        cout << "Listing " << id << " not found.\n";
        return false;
    }

    bool updateListingPrice(const string& id, double p) {
        for (int i = 0; i < listingCount; i++) {
            if (listings[i] && listings[i]->getListingId() == id) {
                listings[i]->setPrice(p);
                cout << fixed << setprecision(0);
                cout << "Price of " << id << " updated to Rs. " << p << endl;
                return true;
            }
        }
        return false;
    }

    void searchListings(const SearchFilter& f) const {
        cout << "\n--- Search Results ---\n";
        f.display();
        int found = 0;
        for (int i = 0; i < listingCount; i++) {
            if (listings[i] && listings[i]->isActive() && f.matches(*listings[i])) {
                listings[i]->display();
                found++;
            }
        }
        cout << "Found: " << found << " listing(s)\n";
    }

    void displayActiveListings() const {
        cout << "\n--- Active Listings on " << PLATFORM_NAME << " ---\n";
        for (int i = 0; i < listingCount; i++)
            if (listings[i] && listings[i]->isActive()) listings[i]->display();
    }

    bool sendMessage(Message* msg) {
        if (msgCount >= MAX_MESSAGES) return false;
        messages[msgCount++] = msg;
        cout << "Message sent.\n";
        return true;
    }

    void displayStats() const {
        cout << "\n--- Marketplace Stats ---\n";
        cout << "Platform         : " << PLATFORM_NAME << endl;
        cout << "Commission Rate  : " << COMMISSION_RATE * 100 << "%" << endl;
        cout << "Sellers          : " << sellerCount  << endl;
        cout << "Buyers           : " << buyerCount   << endl;
        cout << "Listings         : " << listingCount << endl;
        cout << "Messages Sent    : " << msgCount     << endl;
        cout << "Total Users      : " << User::getTotalUsers() << endl;
        cout << "Total Listings Created : " << Listing::getTotalListingsCreated() << endl;
    }
};

// Admin methods that reference Listing are defined here, after Listing is fully declared
inline void Admin::approveListing(Listing& l) {
    l.setStatus("active");
    approvedCount++;
    cout << "[Admin " << name << "] Listing " << l.getListingId() << " APPROVED.\n";
}
inline void Admin::removeListing(Listing& l) {
    l.setStatus("removed");
    removedCount++;
    cout << "[Admin " << name << "] Listing " << l.getListingId() << " REMOVED.\n";
}
