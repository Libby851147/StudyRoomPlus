#include "StudyRoom.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <windows.h>
using namespace std;

string upperCase(string text) {
    for (char& ch : text)
        ch = toupper(static_cast<unsigned char>(ch));
    return text;
}

int StudyRoom::seatIndex(const string& number) const {
    for (int i = 0; i < (int)seats.size(); i++) {
        if (!seats[i].isAisle() && seats[i].getNumber() == number)
            return i;
    }
    return -1;
}

string StudyRoom::findSeat(int id) const {
    for (const Seat& seat : seats) {
        if (seat.getStudentId() == id && id > 0)
            return seat.getNumber();
    }
    return "";
}

bool StudyRoom::book(const string& number, int id) {
    int index = seatIndex(number);
    if (index < 0 || !findSeat(id).empty())
        return false;
    return seats[index].book(id);
}

bool StudyRoom::cancel(const string& number, int id) {
    int index = seatIndex(number);
    return index >= 0 && seats[index].cancel(id);
}

int StudyRoom::capacity() const {
    int count = 0;
    for (const Seat& seat : seats) {
        if (!seat.isAisle())
            count++;
    }
    return count;
}

int StudyRoom::bookingCount() const {
    int count = 0;
    for (const Seat& seat : seats) {
        if (seat.getStudentId() > 0)
            count++;
    }
    return count;
}

void StudyRoom::showSeats() const {
    int width = 2;
    for (const Seat& seat : seats)
        width = max(width, (int)seat.getNumber().size());

    cout << "\nFRONT  |  " << seats.size() / columns << " rows x "
         << columns << " columns\n";
    for (int i = 0; i < (int)seats.size(); i++) {
        const Seat& seat = seats[i];
        if (seat.isAisle()) {
            cout << setw(width + 5) << " ";
        } else {
            cout << setw(width) << seat.getNumber();
            cout << (seat.isFree() ? "[ ]  " : "[X]  ");
        }
        if ((i + 1) % columns == 0)
            cout << '\n';
    }
    int total = capacity();
    cout << "[X] = booked    Free: " << total - bookingCount() << "/" << total << "\n";
}

void StudyRoom::makeGrid(int rows, int cols, int start) {
    columns = cols;
    seats.clear();
    for (int i = 0; i < rows * cols; i++)
        seats.push_back(Seat(to_string(start + i)));
}

// Each line is a physical row. A dash reserves a position for an aisle.
bool StudyRoom::readGrid(istream& input, int rows, int cols) {
    StudyRoom grid;
    grid.columns = cols;
    int row = 0;
    string line;
    while (rows == 0 || row < rows) {
        if (&input == &cin)
            cout << "Row " << row + 1 << ": ";
        if (!getline(input, line))
            break;
        if (row == 0 && line.compare(0, 3, "\xEF\xBB\xBF") == 0)
            line.erase(0, 3);  // UTF-8 files from Windows editors
        if (line.find_first_not_of(" \t\r\v\f") == string::npos)
            continue;
        if (++row > MAX_ROWS) {
            cout << "Too many rows. Maximum: " << MAX_ROWS << ".\n";
            return false;
        }

        if (line.find(',') != string::npos) {
            istringstream csv(line + ",");
            string cell;
            while (getline(csv, cell, ',')) {
                if (cell.find_first_not_of(" \t\r") == string::npos) {
                    cout << "Row " << row << ": use - for each empty position.\n";
                    return false;
                }
            }
            replace(line.begin(), line.end(), ',', ' ');
        }
        istringstream cells(line);
        string label;
        int count = 0;
        while (cells >> label) {
            if (++count > MAX_COLS) {
                cout << "Use at most " << MAX_COLS << " columns.\n";
                return false;
            }
            label = upperCase(label);
            if (label != "-") {
                if (label == "0" || label.size() > 8 || label[0] == '-' ||
                    label.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") != string::npos) {
                    cout << "Row " << row << ": invalid seat label " << label << ".\n";
                    return false;
                }
                if (grid.seatIndex(label) != -1) {
                    cout << "Row " << row << ": duplicate seat " << label << ".\n";
                    return false;
                }
            }
            grid.seats.push_back(Seat(label));
        }
        if (grid.columns == 0)
            grid.columns = count;
        if (count != grid.columns) {
            cout << "Row " << row << ": expected " << grid.columns << " positions.\n";
            return false;
        }
    }
    if (input.bad() || (rows > 0 && row != rows) || grid.capacity() == 0) {
        cout << "Please provide a complete layout with at least one seat.\n";
        return false;
    }
    *this = grid;
    return true;
}

// Keep every matching label before asking anyone to move.
vector<Seat> StudyRoom::carryBookingsTo(StudyRoom& next) const {
    vector<Seat> displaced;
    for (const Seat& seat : seats) {
        if (seat.getStudentId() > 0 && !next.book(seat.getNumber(), seat.getStudentId()))
            displaced.push_back(seat);
    }
    return displaced;
}

bool StudyRoom::load() {
    ifstream file("bookings.txt");
    if (!file)
        return false;

    StudyRoom room;
    string line, number;
    int id;
    char extra;
    if (file.peek() == '#') {
        getline(file, line);
        istringstream header(line);
        string tag;
        int rows, cols;
        if (!(header >> tag >> rows >> cols) || tag != "#ROOM" ||
            rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS)
            return false;
        if (!room.readGrid(file, rows, cols))
            return false;
    } else {
        // The first version only stored bookings for seats 1 to 12.
        room.makeGrid(3, 4, 1);
    }

    while (getline(file, line)) {
        if (line.empty())
            continue;
        istringstream record(line);
        if (!(record >> number >> id) || record >> extra)
            return false;
        if (!room.book(upperCase(number), id))
            return false;
    }
    if (!file.eof())
        return false;
    *this = room;
    return true;
}

bool StudyRoom::save() const {
    // Replace the previous file only after the complete room has been written.
    ofstream file("bookings.tmp");
    file << "#ROOM " << seats.size() / columns << ' ' << columns << '\n';
    for (int i = 0; i < (int)seats.size(); i++) {
        file << seats[i].getNumber();
        file << ((i + 1) % columns == 0 ? '\n' : ' ');
    }
    for (const Seat& seat : seats) {
        if (seat.getStudentId() > 0)
            file << seat.getNumber() << ' ' << seat.getStudentId() << '\n';
    }
    file.close();
    return !file.fail() && MoveFileExA("bookings.tmp", "bookings.txt", MOVEFILE_REPLACE_EXISTING);
}
