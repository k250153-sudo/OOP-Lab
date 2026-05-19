#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "Address.cpp"
class Listing;

using namespace std;

class User {
protected:
    string userId, name, email, phone;
    Address address;

    static int totalUsers;

public:
    User() : userId(""), name(""), email(""), phone(""), address() {}
    User(string id, string n, string e, string p, Address a)
        : userId(id), name(n), email(e), phone(p), address(a) {
        totalUsers++;
    }
    User(const User& u) : userId(u.userId), name(u.name), email(u.email), phone(u.phone), address(u.address) {}
    virtual ~User() {}

    string  getUserId()  const { return userId;  }
    string  getName()    const { return name;    }
    string  getEmail()   const { return email;   }
    string  getPhone()   const { return phone;   }
    Address getAddress() const { return address; }
    void setName(string n)  { name  = n; }
    void setEmail(string e) { email = e; }
    void setPhone(string p) { phone = p; }

    static int getTotalUsers() { return totalUsers; }

    virtual void displayInfo() const {
        cout << "ID: " << userId << " | " << name << " | " << email << " | " << phone << endl;
    }
    bool   isValid()        const { return !userId.empty() && !name.empty(); }
    void   updateContact(string e, string p) { email = e; phone = p; }
    string getContactInfo() const { return "Email: " + email + "  Phone: " + phone; }

    friend inline bool operator==(const User& u1, const User& u2) { return u1.userId == u2.userId; }
};

int User::totalUsers = 0;

class Buyer : public User {
    double budget;
    string preferredBrand;
    static const int MAX_FAVORITES = 10;
    string favoriteIds[MAX_FAVORITES];
    int    favoriteCount;

public:
    Buyer() : User(), budget(0), preferredBrand(""), favoriteCount(0) {}
    Buyer(string id, string n, string e, string p, Address a, double b, string br)
        : User(id, n, e, p, a), budget(b), preferredBrand(br), favoriteCount(0) {}
    Buyer(const Buyer& b) : User(b), budget(b.budget), preferredBrand(b.preferredBrand), favoriteCount(b.favoriteCount) {
        for (int i = 0; i < favoriteCount; i++) favoriteIds[i] = b.favoriteIds[i];
    }

    double getBudget()         const { return budget;         }
    string getPreferredBrand() const { return preferredBrand; }
    void setBudget(double b)         { budget         = b; }
    void setPreferredBrand(string br){ preferredBrand = br; }

    void displayInfo() const override {
        User::displayInfo();
        cout << "   Role     : Buyer\n";
        cout << "   Budget   : Rs. " << fixed << budget << "\n";
        cout << "   Prefers  : " << preferredBrand << "\n";
    }

    bool saveFavorite(const string& lid) {
        if (favoriteCount >= MAX_FAVORITES) { cout << "Favorites full.\n"; return false; }
        favoriteIds[favoriteCount++] = lid;
        cout << "Saved " << lid << " to favorites.\n";
        return true;
    }
    void showFavorites() const {
        cout << name << "'s Favorites:\n";
        for (int i = 0; i < favoriteCount; i++)
            cout << "  [" << i+1 << "] Listing ID: " << favoriteIds[i] << "\n";
    }
    bool isFavorited(const string& lid) const {
        for (int i = 0; i < favoriteCount; i++)
            if (favoriteIds[i] == lid) return true;
        return false;
    }

    Buyer& operator+=(double amount) { budget += amount; return *this; }
};

class Seller : public User {
protected:
    string shopName;
    double rating;
    int    totalSales;
    bool   isVerified;
    static const double LISTING_FEE;

public:
    Seller() : User(), shopName(""), rating(0.0), totalSales(0), isVerified(false) {}
    Seller(string id, string n, string e, string p, Address a, string shop)
        : User(id, n, e, p, a), shopName(shop), rating(0.0), totalSales(0), isVerified(false) {}
    Seller(const Seller& s) : User(s), shopName(s.shopName), rating(s.rating), totalSales(s.totalSales), isVerified(s.isVerified) {}

    string getShopName()   const { return shopName;    }
    double getRating()     const { return rating;      }
    int    getTotalSales() const { return totalSales;  }
    bool   getVerified()   const { return isVerified;  }
    double getListingFee() const { return LISTING_FEE; }
    void setShopName(string s)  { shopName   = s; }
    void setRating(double r)    { rating     = r; }
    void setVerified(bool v)    { isVerified = v; }

    void displayInfo() const override {
        User::displayInfo();
        cout << "   Role       : Seller\n";
        cout << "   Shop       : " << shopName << "\n";
        cout << "   Rating     : " << fixed << setprecision(1) << rating << "\n";
        cout << "   Verified   : " << (isVerified ? "Yes" : "No") << "\n";
        cout << "   Listing Fee: Rs. " << fixed << setprecision(0) << LISTING_FEE << "\n";
    }

    void   completeSale()         { totalSales++; }
    void   updateRating(double r) { rating = (rating + r) / 2.0; }
    bool   isTopRated()     const { return rating >= 4.5; }
    string getContactInfo() const { return User::getContactInfo(); }

    Seller& operator++() { totalSales++; return *this; }
};

const double Seller::LISTING_FEE = 500.0;

class Admin : public User {
    string adminRole;
    int    approvedCount;
    int    removedCount;
    const int accessLevel;

public:
    Admin() : User(), adminRole("Moderator"), approvedCount(0), removedCount(0), accessLevel(1) {}
    Admin(string id, string n, string e, string p, Address a, int lvl)
        : User(id, n, e, p, a), adminRole("Admin"), approvedCount(0), removedCount(0), accessLevel(lvl) {}
    Admin(string id, string n, string e, string p, Address a, string role, int lvl)
        : User(id, n, e, p, a), adminRole(role), approvedCount(0), removedCount(0), accessLevel(lvl) {}
    Admin(const Admin& a) : User(a), adminRole(a.adminRole), approvedCount(a.approvedCount), removedCount(a.removedCount), accessLevel(a.accessLevel) {}

    string getAdminRole()   const { return adminRole;     }
    int    getAccessLevel() const { return accessLevel;   }
    int    getApproved()    const { return approvedCount; }
    int    getRemoved()     const { return removedCount;  }

    void displayInfo() const override {
        User::displayInfo();
        cout << "   Role         : Admin (" << adminRole << ")\n";
        cout << "   Access Level : " << accessLevel << "\n";
    }

    void approveListing(Listing& l);
    void removeListing(Listing& l);
    void showStats() const {
        cout << "Admin Stats -> Approved: " << approvedCount << "  |  Removed: " << removedCount << endl;
    }
};
