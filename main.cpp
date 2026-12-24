#include "StudyRoom.h"
#include <cerrno>
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

void librarianMenu(StudyRoom& room);

int readNumber(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line))
            return 0;
        istringstream input(line);
        int value;
        char extra;
        if (input >> value && value > 0 && !(input >> extra))
            return value;
        cout << "Please enter a positive whole number.\n";
    }
}

void changeBooking(StudyRoom& room, int choice) {
    string number;
    cout << "Seat label (0 to go back): ";
    getline(cin, number);
    number = upperCase(number);
    if (number == "0")
        return;
    if (room.seatIndex(number) < 0) {
        cout << "Seat not found. Choose a label on the map.\n";
        return;
    }

    int id = readNumber("Student ID: ");
    if (id == 0)
        return;
    if (choice == 2) {
        if (room.book(number, id))
            cout << "Booked seat " << number << " for " << id << ".\n";
        else if (!room.findSeat(id).empty())
            cout << "This ID already has a booking.\n";
        else
            cout << "Seat " << number << " is already booked.\n";
    } else {
        if (room.cancel(number, id))
            cout << "Cancelled seat " << number << ".\n";
        else
            cout << "No matching booking for this seat and ID.\n";
    }
    room.showSeats();
}

int main() {
    StudyRoom room;
    cout << "STUDY ROOM  |  Evening session\n";
    if (!ifstream("bookings.txt") && errno == ENOENT) {
        cout << "New room. A librarian must set up the seating plan first.\n";
        librarianMenu(room);
        if (room.capacity() == 0)
            return 0;
    } else if (!room.load()) {
        cout << "Cannot load bookings.txt. Check the folder and the booking data.\n"
             << "Press Enter to close.";
        cin.get();
        return 1;
    }

    room.showSeats();
    while (cin) {
        cout << "\n1. Seat map     2. Book            3. Find by ID\n"
             << "4. Cancel       5. Save and exit   6. Librarian - layout\n";
        int choice = readNumber("Choice: ");
        if (choice == 0)
            break;
        if (choice == 1) {
            room.showSeats();
        } else if (choice == 2 || choice == 4) {
            changeBooking(room, choice);
        } else if (choice == 3) {
            int id = readNumber("Student ID: ");
            if (id == 0)
                break;
            string number = room.findSeat(id);
            if (number.empty())
                cout << "No booking for " << id << ".\n";
            else
                cout << "Student " << id << " has seat " << number << ".\n";
        } else if (choice == 5) {
            if (room.save()) {
                cout << "Bookings saved. Layout saved. Goodbye!\n";
                return 0;
            }
            cout << "Save failed. Check the project folder and try again.\n";
        } else if (choice == 6) {
            librarianMenu(room);
        } else {
            cout << "Choose a menu option from 1 to 6.\n";
        }
    }
    cout << "\nInput ended. Exiting without saving.\n";
    return 0;
}
