#include<iostream>
#include "Reservation.h"

// Reservation
Reservation::Reservation(std::string customer) : customer(customer){}

Reservation::~Reservation(){}

std::string Reservation::getCustomer() const{
    return customer;
}

double Reservation::discountRate() const{
    return 0.25;
}

double Reservation::total() const{
    double _price = price();
    return _price *(1 - discountRate());
}

// StayReservation
StayReservation::StayReservation(std::string customer, int checkin, int checkout) : Reservation(customer),  checkInDay(checkin), checkOutDay(checkout){}

int StayReservation::nights() const{
    return checkOutDay - checkInDay ;
}

double StayReservation::price() const{
    return nights() * nightlyFee();
}

// HotelReservation
HotelReservation::HotelReservation(std::string customer, int checkin, int checkout) : StayReservation(customer, checkin, checkout){}

double HotelReservation::nightlyFee() const{
    return 2000;
}

double HotelReservation::discountRate() const{
    return 0.25;
}


// CampReservation
CampReservation::CampReservation(std::string customer, int checkin, int checkout) : StayReservation(customer, checkin, checkout){}

double CampReservation::nightlyFee() const{
    return 312.5;
}

double CampReservation::discountRate() const{
    return 0.20;
}

// TourReservation
TourReservation::TourReservation(std::string customer, double tourprice) : Reservation(customer), tourPrice(tourprice){}

double TourReservation::price() const{
    return tourPrice;
}

double TourReservation::discountRate() const{
    return 0.10;    
}

double sumOfTotals(Reservation* list[], int count){
    double sum = 0.0;
    int i = 0;
    while(i < count){
        if(list[i] != nullptr){
            sum += list[i]->total();
        }
        ++i;
    }
    return sum;
}
