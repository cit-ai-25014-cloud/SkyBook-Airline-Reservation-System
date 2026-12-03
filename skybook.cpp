
#include "skybook.h"
#include <fstream>

namespace SkyBook {

Person::Person(string n) : name(n) {}
string Person::getName() const { return name; }

Passenger::Passenger(string n, string p) : Person(n), passport(p) {}
string Passenger::getPassport() const { return passport; }

Flight::Flight(int i, string d, int s) : id(i), destination(d), seats(s) {}
int Flight::getId() const { return id; }

void Flight::cancel() {
    seats++;
}

bool Flight::book() {
    if (seats <= 0 ) return false;
    seats--;
    return true;
}

void Flight::display() const {
    cout << "Flight " << id << " -> " << destination
         << " | Seats: " << seats << endl;
}

Booking::Booking(int i, Passenger p, int f, int t)
    : id(i), passenger(p), flightId(f), type(t) {}

int Booking::getId() const {
    return id;
}

int Booking::getFlightId() const {
    return flightId;
}

void Booking::save(ostream& os) const {
    os << id << " " << flightId << " " << type << " "
       << passenger.getPassport() << endl;
    os << passenger.getName() << endl;
}

void Booking::display() const {
    cout << "Booking #" << id << " | "
         << passenger.getName() << " | Flight " << flightId;

    if (type == 1)
        cout << " | Economy $200";
    else
        cout << " | Business $500";

    cout << endl;
}

BookingSystem::BookingSystem() : nextId(1) {}

Flight* BookingSystem::findFlight(int id) {
    for (Flight& f : flights) {
        if (f.getId() == id)
            return &f;
    }
    return nullptr;
}

void BookingSystem::addFlight(Flight f) {
    flights.push_back(f);
}

void BookingSystem::showFlights() const {
    for (const Flight& f : flights)
        f.display();
}

void BookingSystem::bookTicket(Passenger p, int flightId, int type) {
    Flight* f = findFlight(flightId);

    if (f == nullptr)
        cout << "Flight not found." << endl;

    else if (!f->book())
        cout << "Flight is full." << endl;

    else {
        bookings.push_back(Booking(nextId++, p, flightId, type));
        cout << "Ticket booked successfully." << endl;
    }
}

void BookingSystem::cancelBooking(int id) {
    for (size_t i = 0; i < bookings.size(); i++) {
        if (bookings[i].getId() == id) {
            findFlight(bookings[i].getFlightId())->cancel();

            bookings.erase(bookings.begin() + i);

            cout << "Booking cancelled." << endl;
            return;
        }
    }

    cout << "Booking not found." << endl;
}

void BookingSystem::showBookings() const {
    for (const Booking& b : bookings)
        b.display();
}

void BookingSystem::save() const {
    ofstream out("bookings.txt");

    for (const Booking& b : bookings)
        b.save(out);
}

void BookingSystem::load() {
    ifstream in("bookings.txt");

    int id, flightId, type;
    string name, passport;

    while (in >> id >> flightId >> type >> passport) {
        in.ignore();
        getline(in, name);

        Flight* f = findFlight(flightId);

        if (f != nullptr && f->book()) {
            bookings.push_back(
                Booking(id, Passenger(name, passport), flightId, type)
            );

            nextId = id + 1;
        }
    }
}

}
