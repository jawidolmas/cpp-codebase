#pragma once
#include<string>



class Reservation{
    private:
        std::string customer;
    public:
        Reservation(std::string customer);
        virtual ~Reservation();
        std::string getCustomer() const;
        virtual double price() const = 0;
        virtual double discountRate() const = 0;
        double total() const;
};

class StayReservation : public Reservation{
    private:
        int checkInDay;
        int checkOutDay;
    public:
        StayReservation(std::string customer, int checkIn, int checkOut);
        int nights() const;
        virtual double nightlyFee() const = 0;
        double price() const;
};

class TourReservation : public Reservation{
    private:
        double tourPrice;
    public:
        TourReservation(std::string customer, double tprice);
        double price() const;
        double discountRate() const;
};

class HotelReservation : public StayReservation{
    public:
        HotelReservation(std::string customer, int checkIn, int checkOut);
        double nightlyFee() const;
        double discountRate() const;
};

class CampReservation : public StayReservation{
    public:
        CampReservation(std::string customer, int checkIn, int checkOut);
        double nightlyFee() const;    
        double discountRate() const;
};


double sumOfTotals(Reservation* list[], int count); 