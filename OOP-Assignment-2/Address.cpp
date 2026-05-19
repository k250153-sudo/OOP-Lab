#pragma once
#include <iostream>
#include <string>
using namespace std;

class Address {
    string street, city, province, country, zipCode;
public:
    Address() : street(""), city(""), province(""), country("Pakistan"), zipCode("") {}
    Address(string s, string c, string p, string z)
        : street(s), city(c), province(p), country("Pakistan"), zipCode(z) {}
    Address(const Address& a)
        : street(a.street), city(a.city), province(a.province),
          country(a.country), zipCode(a.zipCode) {}

    string getCity()     const { return city;     }
    string getProvince() const { return province; }
    string getCountry()  const { return country;  }
    string getZipCode()  const { return zipCode;  }
    void setCity(string c)     { city     = c; }
    void setProvince(string p) { province = p; }

    void   display()        const { cout << street << ", " << city << ", " << province << ", " << country << endl; }
    bool   isValid()        const { return !city.empty() && !province.empty(); }
    string getFullAddress() const { return street + ", " + city + ", " + province + ", " + country; }
    void   update(string c, string p) { city = c; province = p; }
};
