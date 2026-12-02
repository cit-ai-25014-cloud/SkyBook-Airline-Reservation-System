# SkyBook – Flight Ticket Booking System

SkyBook is a console flight ticket booking system. It lets the user view available flights, book and cancel seats, and view all bookings. Bookings are saved to a file so they remain after the program is closed.

## Project Files

| File | Purpose |
|------|---------|
| `skybook.h` | Declares all classes inside the `SkyBook` namespace |
| `skybook.cpp` | Implements all class functions |
| `main.cpp` | Main menu and program flow |
| `bookings.txt` | Created automatically to store bookings |

## Classes

| Class | Role |
|-------|------|
| `Person` | Base class. Stores the name |
| `Passenger` | Inherits from `Person`. Adds the passport number |
| `Flight` | Stores flight number, destination, and available seats. Can book and cancel a seat |
| `Booking` | Links a passenger to a flight. Stores booking number and ticket type |
| `BookingSystem` | Manages all flights and bookings, and saves/loads data |

## OOP Concepts Used

- **Encapsulation:** all data members are `private`, accessed through functions.
- **Inheritance:** `Passenger` inherits from `Person`.
- **Operator overloading:** `operator<<` prints a `Booking` directly with `cout`.
- **Namespace:** all classes are grouped in `SkyBook`.
- **File I/O:** bookings are saved to and loaded from `bookings.txt`.

## How to Compile and Run

```
g++ -std=c++17 main.cpp skybook.cpp -o skybook
./skybook
```

On Windows, run `skybook.exe` instead of `./skybook`.

## How to Use

```
1. Show flights
2. Book
3. Cancel
4. Show bookings
0. Save and exit
```

- **Book:** enter the passenger name, passport number, flight number, and ticket type (`1` = Economy $200, `2` = Business $500).
- **Cancel:** enter the booking number. The seat returns to the flight.
- **Exit (0):** saves all bookings to `bookings.txt`. They load automatically next time.

## Sample Run

```
Choice: 2
Name: Ali Hassan
Passport: A1
Flight number: 101
Type (1 = Economy, 2 = Business): 2
Booked: Booking #1 | Ali Hassan | Flight 101 | Business $500
```

## Notes

- The passport number must be one word (no spaces). The name can contain spaces.
- Sample flights (101 Dubai, 102 Istanbul, 103 Cairo) are added in `main.cpp`. Edit them there to add more.
- Always exit with option `0` so the data is saved.
