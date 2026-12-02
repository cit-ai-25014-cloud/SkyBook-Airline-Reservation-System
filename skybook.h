#ifndef SKYBOOK_H
#define SKYBOOK_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

namespace SkyBook {

class Person {
private:
    string name;
public:
    Person(string n = "");
    string getName() const;
};

class Passenger : public Person {
private:
    string passport;
public:
    Passenger(string n = "", string p = "");
    string getPassport() const;
};

class Flight {
private:
    int id;
    string destination;
    int seats;
public:
    Flight(int i, string d, int s);
    int getId() const;
    bool book();
    void cancel();
    void display() const;
};

class Booking {
private:
    int id;
    Passenger passenger;
    int flightId;
    int type;   // 1 = Economy, 2 = Business
public:
    Booking(int i, Passenger p, int f, int t);
    int getId() const;
    int getFlightId() const;
    void save(ostream& os) const;
    friend ostream& operator<<(ostream& os, const Booking& b);
};

class BookingSystem {
private:
    vector<Flight> flights;
    vector<Booking> bookings;
    int nextId;
    Flight* findFlight(int id);
public:
    BookingSystem();
    void addFlight(Flight f);
    void showFlights() const;
    void bookTicket(Passenger p, int flightId, int type);
    void cancelBooking(int id);
    void showBookings() const;
    void save() const;
    void load();
};

}

#endif
