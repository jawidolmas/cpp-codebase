#include <iostream>
#include <iomanip>
#include <string>

#include "Reservation.h"

bool assertEqualInt(int actual, int expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

bool assertEqualBool(bool actual, bool expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << (expected ? "true" : "false")
        << " but got " << (actual ? "true" : "false") << "\n";
    return false;
}

bool assertEqualString(const std::string& actual, const std::string& expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected \"" << expected << "\" but got \"" << actual << "\"\n";
    return false;
}

bool assertNear(double actual, double expected, double eps, const char* name, int testNo) {
    double diff = actual - expected;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff <= eps) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    int t = 1;
    int passed = 0;
    const double EPS = 1e-3;

    std::string name1 = "Ayse";
    std::string name2 = "Mehmet";
    std::string name3 = "Zeynep";
    std::string name4 = "Can";
    HotelReservation hotel(name1, 10, 12);
    CampReservation camp(name2, 15, 19);
    TourReservation tour(name3, 450.5);
    CampReservation camp2(name4, 5, 8);

    std::cout << "--- Soyut siniflar ---\n";
    passed += assertEqualBool(__is_abstract(Reservation), true, "Reservation soyut sinif", t++);
    passed += assertEqualBool(__is_abstract(StayReservation), true, "StayReservation soyut sinif", t++);

    std::cout << "\n--- Kurucular, getCustomer() ve nights() ---\n";
    passed += assertEqualString(hotel.getCustomer(), "Ayse", "hotel.getCustomer()", t++);
    passed += assertEqualString(camp.getCustomer(), "Mehmet", "camp.getCustomer()", t++);
    passed += assertEqualString(tour.getCustomer(), "Zeynep", "tour.getCustomer()", t++);
    passed += assertEqualInt(hotel.nights(), 2, "hotel.nights()", t++);
    passed += assertEqualInt(camp.nights(), 4, "camp.nights()", t++);

    std::cout << "\n--- nightlyFee() ve discountRate() ---\n";
    passed += assertNear(hotel.nightlyFee(), 2000.0, EPS, "hotel.nightlyFee()", t++);
    passed += assertNear(camp.nightlyFee(), 312.5, EPS, "camp.nightlyFee()", t++);
    passed += assertNear(hotel.discountRate(), 0.25, EPS, "hotel.discountRate()", t++);
    passed += assertNear(camp.discountRate(), 0.20, EPS, "camp.discountRate()", t++);
    passed += assertNear(tour.discountRate(), 0.10, EPS, "tour.discountRate()", t++);

    std::cout << "\n--- price() ---\n";
    passed += assertNear(hotel.price(), 4000.0, EPS, "hotel.price()", t++);
    passed += assertNear(camp2.price(), 937.5, EPS, "camp2.price()", t++);
    passed += assertNear(camp.price(), 1250.0, EPS, "camp.price()", t++);
    passed += assertNear(tour.price(), 450.5, EPS, "tour.price()", t++);

    std::cout << "\n--- total() ---\n";
    passed += assertNear(hotel.total(), 3000.0, EPS, "hotel.total()", t++);
    passed += assertNear(camp2.total(), 750.0, EPS, "camp2.total()", t++);
    passed += assertNear(camp.total(), 1000.0, EPS, "camp.total()", t++);
    passed += assertNear(tour.total(), 405.45, EPS, "tour.total()", t++);

    std::cout << "\n--- Reservation* ile ---\n";
    Reservation* pHotel = &hotel;
    Reservation* pCamp = &camp;
    Reservation* pTour = &tour;
    passed += assertNear(pHotel->price(), 4000.0, EPS, "pHotel->price()", t++);
    passed += assertNear(pHotel->total(), 3000.0, EPS, "pHotel->total()", t++);
    passed += assertNear(pCamp->total(), 1000.0, EPS, "pCamp->total()", t++);
    passed += assertNear(pTour->total(), 405.45, EPS, "pTour->total()", t++);

    std::cout << "\n--- StayReservation* ile ---\n";
    StayReservation* pStay = &camp;
    passed += assertNear(pStay->nightlyFee(), 312.5, EPS, "pStay->nightlyFee()", t++);
    passed += assertNear(pStay->price(), 1250.0, EPS, "pStay->price()", t++);
    passed += assertNear(pStay->total(), 1000.0, EPS, "pStay->total()", t++);

    std::cout << "\n--- sumOfTotals ---\n";
    Reservation* list1[] = { &hotel, &camp, &tour };
    Reservation* list2[] = { &tour, &camp2, &hotel };
    passed += assertNear(sumOfTotals(list1, 3), 4405.45, EPS, "sumOfTotals(list1, 3)", t++);
    passed += assertNear(sumOfTotals(list1, 1), 3000.0, EPS, "sumOfTotals(list1, 1)", t++);
    passed += assertNear(sumOfTotals(list2, 3), 4155.45, EPS, "sumOfTotals(list2, 3)", t++);

    int total = t - 1;
    std::cout << "\nSonuc: " << passed << " / " << total << " test gecti.\n";
    if (passed == total) {
        std::cout << "Tebrikler, tum testler gecti!\n";
    }
    return 0;
}
