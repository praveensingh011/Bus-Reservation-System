#include <iostream>
#include <string>
using namespace std;

const int maxSeats = 32;

class Bus {
private:
    string busNumber;
    string driverName;
    string arrivalTime;
    string departureTime;
    string origin;
    string destination;
    string seats[maxSeats];

public:
    void install();
    void show();
    void bookSeat();
    void cancelSeat();
    void showAvailableSeats();
};

Bus buses[10]; // Stores up to 10 buses
int totalBuses = 0;

// Install a new bus
void Bus::install() {
    cout << "Enter bus number: ";
    cin >> busNumber;
    cin.ignore();
    
    cout << "Enter driver's name: ";
    getline(cin, driverName);
    
    cout << "Enter arrival time: ";
    getline(cin, arrivalTime);
    
    cout << "Enter departure time: ";
    getline(cin, departureTime);
    
    cout << "Enter origin: ";
    getline(cin, origin);
    
    cout << "Enter destination: ";
    getline(cin, destination);

    for (int i = 0; i < maxSeats; i++) {
        seats[i] = "Empty";
    }

    cout << "✅ Bus installed successfully.\n";
}

// Show bus details
void Bus::show() {
    cout << "\n==============================\n";
    cout << "Bus Number: " << busNumber << endl;
    cout << "Driver Name: " << driverName << endl;
    cout << "Route: " << origin << " --> " << destination << endl;
    cout << "Arrival Time: " << arrivalTime << endl;
    cout << "Departure Time: " << departureTime << endl;
    showAvailableSeats();
    cout << "==============================\n";
}

// Book a seat
void Bus::bookSeat() {
    int seatNo;
    showAvailableSeats();
    cout << "Enter seat number to book (1-32): ";
    cin >> seatNo;
    cin.ignore();

    if (seatNo < 1 || seatNo > maxSeats) {
        cout << "❌ Invalid seat number!\n";
    } else if (seats[seatNo - 1] != "Empty") {
        cout << "❌ Seat already booked!\n";
    } else {
        cout << "Enter passenger's name: ";
        getline(cin, seats[seatNo - 1]);
        cout << "✅ Seat booked successfully!\n";
    }
}

// Cancel a seat booking
void Bus::cancelSeat() {
    int seatNo;
    showAvailableSeats();
    cout << "Enter seat number to cancel (1-32): ";
    cin >> seatNo;

    if (seatNo < 1 || seatNo > maxSeats) {
        cout << "❌ Invalid seat number!\n";
    } else if (seats[seatNo - 1] == "Empty") {
        cout << "❌ Seat is already empty!\n";
    } else {
        seats[seatNo - 1] = "Empty";
        cout << "✅ Booking cancelled successfully!\n";
    }
}

// Display available seats
void Bus::showAvailableSeats() {
    cout << "\nSeat Status (Empty/Booked):\n";
    for (int i = 0; i < maxSeats; i++) {
        cout << "Seat " << (i + 1) << ": " << seats[i] << "\t";
        if ((i + 1) % 4 == 0) cout << endl;
    }
}

// List all buses
void listBuses() {
    if (totalBuses == 0) {
        cout << "❌ No buses available.\n";
        return;
    }

    for (int i = 0; i < totalBuses; i++) {
        cout << "\nBus " << (i + 1) << ":";
        buses[i].show();
    }
}

// Main program
int main() {
    int choice;
    do {
        cout << "\n🚍---- Bus Reservation System ----🚍\n";
        cout << "1. Install New Bus\n";
        cout << "2. View All Buses\n";
        cout << "3. Book Ticket\n";
        cout << "4. Cancel Ticket\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            if (totalBuses < 10) {
                buses[totalBuses].install();
                totalBuses++;
            } else {
                cout << "❌ Bus limit reached!\n";
            }
            break;

        case 2:
            listBuses();
            break;

        case 3:
            if (totalBuses == 0) {
                cout << "❌ No buses available for booking!\n";
            } else {
                int busId;
                cout << "Enter bus number (1 to " << totalBuses << "): ";
                cin >> busId;
                if (busId >= 1 && busId <= totalBuses)
                    buses[busId - 1].bookSeat();
                else
                    cout << "❌ Invalid bus ID!\n";
            }
            break;

        case 4:
            if (totalBuses == 0) {
                cout << "❌ No buses available for cancellation!\n";
            } else {
                int busId;
                cout << "Enter bus number (1 to " << totalBuses << "): ";
                cin >> busId;
                if (busId >= 1 && busId <= totalBuses)
                    buses[busId - 1].cancelSeat();
                else
                    cout << "❌ Invalid bus ID!\n";
            }
            break;

        case 5:
            cout << "✅ Exiting system. Thank you!\n";
            break;

        default:
            cout << "❌ Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
