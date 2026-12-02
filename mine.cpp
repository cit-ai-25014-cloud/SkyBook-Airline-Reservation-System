#include "skybook.h"
using namespace SkyBook;

int main() {
    BookingSystem sys;
    sys.addFlight(Flight(101, "Dubai", 3));
    sys.addFlight(Flight(102, "Istanbul", 2));
    sys.addFlight(Flight(103, "Cairo", 5));
    sys.load();

    int choice = -1;
    while (choice != 0) {
        cout << "\n1. Show flights\n2. Book\n3. Cancel\n4. Show bookings\n0. Save and exit\nChoice: ";
        cin >> choice;

        if (choice == 1) sys.showFlights();
        else if (choice == 2) {
            string name, passport;
            int flightId, type;
            cout << "Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Passport: ";
            cin >> passport;
            cout << "Flight number: ";
            cin >> flightId;
            cout << "Type (1 = Economy, 2 = Business): ";
            cin >> type;
            sys.bookTicket(Passenger(name, passport), flightId, type);
        }
        else if (choice == 3) {
            int id;
            cout << "Booking number: ";
            cin >> id;
            sys.cancelBooking(id);
        }
        else if (choice == 4) sys.showBookings();
    }
    sys.save();
}
