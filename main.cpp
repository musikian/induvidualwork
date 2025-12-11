#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// ============================
// Passenger Class
// ============================
class Passenger {
private:
    string firstName;
    string lastName;
    string documentID;

public:
    Passenger(const string& fn, const string& ln, const string& id)
        : firstName(fn), lastName(ln), documentID(id) {}

    void printInfo() const {
        cout << firstName << " " << lastName << " (ID: " << documentID << ")";
    }
};

// ============================
// Flight Class
// ============================
class Flight {
private:
    string flightNumber;
    string destination;
    string dateTime;
    int maxPassengers;
    vector<Passenger> passengers;

public:
    Flight(const string& fn, const string& dest, const string& dt, int maxP)
        : flightNumber(fn), destination(dest), dateTime(dt), maxPassengers(maxP) {}

    string getFlightNumber() const { return flightNumber; }

    // Register a new passenger
    bool addPassenger(const Passenger& p) {
        if ((int)passengers.size() >= maxPassengers)
            return false; // Flight is full
        passengers.push_back(p);
        return true;
    }

    void printFlightInfo() const {
        cout << "Flight " << flightNumber
             << " | Destination: " << destination
             << " | Date/Time: " << dateTime
             << " | Seats: " << passengers.size() << "/" << maxPassengers << endl;
    }

    void printPassengerList() const {
        if (passengers.empty()) {
            cout << "No passengers registered.\n";
            return;
        }
        cout << "\nPassenger list for flight " << flightNumber << ":\n";
        for (size_t i = 0; i < passengers.size(); i++) {
            cout << i + 1 << ". ";
            passengers[i].printInfo();
            cout << endl;
        }
    }
};

// ============================
// Airport Class
// ============================
class Airport {
private:
    vector<Flight> flights;

public:
    // Add a new flight
    void addFlight(const Flight& f) {
        flights.push_back(f);
    }

    // Find a flight by flight number
    Flight* findFlight(const string& flightNumber) {
        for (auto& f : flights) {
            if (f.getFlightNumber() == flightNumber)
                return &f;
        }
        return nullptr;
    }

    void printAllFlights() const {
        if (flights.empty()) {
            cout << "No flights available.\n";
            return;
        }
        cout << "\n=== All Flights ===\n";
        for (const auto& f : flights) {
            f.printFlightInfo();
        }
        cout << "===================\n";
    }
};

// ============================
// Main Program
// ============================
int main() {
    Airport airport;
    int choice;

    while (true) {
        cout << "\n=== Airport Flight Scheduler ===\n";
        cout << "1. Add Flight\n";
        cout << "2. Register Passenger to Flight\n";
        cout << "3. Show All Flights\n";
        cout << "4. Show Passenger List for a Flight\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (choice == 1) {
            // Add Flight
            string fn, dest, dt;
            int maxP;

            cout << "Enter flight number: ";
            cin >> fn;

            cout << "Enter destination: ";
            cin >> dest;

            cout << "Enter date/time (e.g., 2025-02-18 14:30): ";
            cin.ignore();
            getline(cin, dt);

            cout << "Enter maximum passengers: ";
            cin >> maxP;

            airport.addFlight(Flight(fn, dest, dt, maxP));
            cout << "Flight added successfully.\n";

        } else if (choice == 2) {
            // Register passenger
            string fn;
            cout << "Enter flight number: ";
            cin >> fn;

            Flight* f = airport.findFlight(fn);
            if (!f) {
                cout << "Flight not found!\n";
                continue;
            }

            string first, last, id;
            cout << "Enter passenger first name: ";
            cin >> first;
            cout << "Enter last name: ";
            cin >> last;
            cout << "Enter document ID: ";
            cin >> id;

            Passenger p(first, last, id);

            if (f->addPassenger(p))
                cout << "Passenger registered successfully.\n";
            else
                cout << "Flight is full. Registration failed.\n";

        } else if (choice == 3) {
            airport.printAllFlights();

        } else if (choice == 4) {
            string fn;
            cout << "Enter flight number: ";
            cin >> fn;

            Flight* f = airport.findFlight(fn);
            if (!f) {
                cout << "Flight not found!\n";
            } else {
                f->printPassengerList();
            }

        } else if (choice == 5) {
            cout << "Exiting program...\n";
            break;
        } else {
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}
