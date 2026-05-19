#include <iostream>
#include <iomanip>
#include "Marketplace.cpp"

using namespace std;

int main() {
    cout << fixed << setprecision(0);
    cout << "============================================\n";
    cout << "   Car Marketplace System - PakWheels\n";
    cout << "============================================\n\n";

    Marketplace market;

    Address addrKarachi  ("Block 5 Clifton", "Karachi",   "Sindh",  "75300");
    Address addrLahore   ("Model Town",      "Lahore",    "Punjab", "54000");
    Address addrIslamabad("G-10 Markaz",     "Islamabad", "ICT",    "44000");

    Seller s1("S001", "Ahmed Autos",   "ahmed@gmail.com",  "0300-1234567", addrKarachi, "Ahmed Autos Karachi");
    Seller s2("S002", "Lahore Motors", "lahore@gmail.com", "0321-7654321", addrLahore,  "Lahore Motors");
    s1.setVerified(true);
    market.addSeller(s1);
    market.addSeller(s2);

    Buyer b1("B001", "Sara Khan",   "sara@gmail.com",  "0312-9876543", addrIslamabad, 3500000, "Toyota");
    Buyer b2("B002", "Usman Ahmed", "usman@gmail.com", "0333-1111222", addrKarachi,   5000000, "Honda");
    market.addBuyer(b1);
    market.addBuyer(b2);

    Admin admin("A001", "Ali Admin", "admin@pakwheels.com", "0300-0000001", addrKarachi, "SuperAdmin", 2);

    cout << "--- Polymorphism Demo (User* pointer) ---\n";
    User* users[3];
    users[0] = &s1;
    users[1] = &b1;
    users[2] = &admin;
    for (int i = 0; i < 3; i++) {
        users[i]->displayInfo();
        cout << endl;
    }

    Car* car1 = new Car("Toyota", "Corolla",  2021, 45000, "White",  "Petrol");
    Car* car2 = new Car("Honda",  "Civic",    2020, 62000, "Black",  "Petrol");
    Car* car3 = new Car("Suzuki", "Alto",     2022, 18000, "Silver", "Petrol");
    Car* car4 = new Car("Toyota", "Fortuner", 2019, 85000, "Grey",   "Diesel");
    Bike* bike1 = new Bike("Yamaha", "YBR", 2023, 5000, "Black", "125cc");

    StandardListing* l1 = new StandardListing("L001", car1, 3200000);
    StandardListing* l2 = new StandardListing("L002", car2, 4500000);
    StandardListing* l3 = new StandardListing("L003", car3, 1600000);
    StandardListing* l4 = new StandardListing("L004", car4, 8500000);
    FeaturedListing* l5 = new FeaturedListing("L005", bike1, 250000, 7);

    cout << "--- Admin Approving Listings ---\n";
    admin.approveListing(*l1);
    admin.approveListing(*l2);
    admin.approveListing(*l3);
    admin.approveListing(*l4);
    admin.approveListing(*l5);

    cout << "\n--- Adding to Marketplace ---\n";
    market.addListing(l1);
    market.addListing(l2);
    market.addListing(l3);
    market.addListing(l4);
    market.addListing(l5);

    market.displayActiveListings();

    cout << "\n--- Sara searches Toyota under Rs. 4,000,000 ---\n";
    SearchFilter filter("Toyota", 0, 4000000, 2018, 2026);
    market.searchListings(filter);

    cout << "\n--- Sara saves favorites ---\n";
    b1.saveFavorite("L001");
    b1.saveFavorite("L004");
    b1.showFavorites();

    cout << "\n--- Sara messages Ahmed Autos ---\n";
    TextMessage* msg1 = new TextMessage("M001", "B001", "S001", "Is the 2021 Corolla still available?", "2026-03-04");
    market.sendMessage(msg1);
    msg1->display();

    cout << "\n--- Seller updates Civic price ---\n";
    market.updateListingPrice("L002", 4300000);

    cout << "\n--- Admin removes Alto listing ---\n";
    admin.removeListing(*l3);
    market.deleteListing("L003");

    cout << "\n--- Operator Overloads ---\n";
    b1 += 500000;
    cout << "[+=] Budget increased. "; b1.displayInfo();

    if (*l1 > *l5)
        cout << "[>] L001 is more expensive than L005.\n";

    market.displayStats();
    cout << endl;
    admin.showStats();

    delete car1; delete car2; delete car3; delete car4; delete bike1;

    return 0;
}
