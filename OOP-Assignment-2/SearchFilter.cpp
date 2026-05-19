#pragma once
#include <iostream>
#include <string>
#include "Listing.cpp"

using namespace std;

class SearchFilter {
protected:
    string brand;
    double minPrice, maxPrice;
    int    minYear;
    const int MAX_YEAR;
    int    maxMileage;

public:
    SearchFilter() : brand(""), minPrice(0), maxPrice(99999999), minYear(1990), MAX_YEAR(2030), maxMileage(999999) {}
    SearchFilter(double maxP) : brand(""), minPrice(0), maxPrice(maxP), minYear(1990), MAX_YEAR(2030), maxMileage(999999) {}
    SearchFilter(string b, double minP, double maxP, int minY, int maxY)
        : brand(b), minPrice(minP), maxPrice(maxP), minYear(minY), MAX_YEAR(maxY), maxMileage(999999) {}
    SearchFilter(const SearchFilter& f)
        : brand(f.brand), minPrice(f.minPrice), maxPrice(f.maxPrice),
          minYear(f.minYear), MAX_YEAR(f.MAX_YEAR), maxMileage(f.maxMileage) {}
    virtual ~SearchFilter() = default;
    virtual void applyFilter() const { display(); }

    string getBrand()    const { return brand;    }
    double getMinPrice() const { return minPrice; }
    double getMaxPrice() const { return maxPrice; }
    int    getMaxYear()  const { return MAX_YEAR; }
    void setBrand(string b)                  { brand    = b; }
    void setPriceRange(double lo, double hi) { minPrice = lo; maxPrice = hi; }
    void setMinYear(int y)                   { minYear  = y; }
    void setMaxMileage(int m)                { maxMileage = m; }

    bool matches(const Listing& l) const {
        if (!brand.empty() && !l.matchesBrand(brand)) return false;
        if (!l.isInPriceRange(minPrice, maxPrice))    return false;
        if (l.getVehicle() && l.getVehicle()->getYear() < minYear)      return false;
        if (l.getVehicle() && l.getVehicle()->getYear() > MAX_YEAR)     return false;
        if (l.getVehicle() && l.getVehicle()->getMileage() > maxMileage) return false;
        return true;
    }
    void display() const {
        cout << "Filter | Brand: " << (brand.empty() ? "Any" : brand)
             << "  Price: " << minPrice << " - " << maxPrice
             << "  Year: "  << minYear  << " - " << MAX_YEAR << endl;
    }
    void reset() {
        brand = ""; minPrice = 0; maxPrice = 99999999;
        minYear = 1990; maxMileage = 999999;
    }

    bool operator<(const SearchFilter& other) const { return maxPrice < other.maxPrice; }
};

class PriceFilter : public SearchFilter {
public:
    PriceFilter() : SearchFilter() {}
    PriceFilter(double maxP) : SearchFilter(maxP) {}

    void applyFilter() const override { cout << "[Filter Applied] Max Price: Rs." << maxPrice << "\n"; }
};
