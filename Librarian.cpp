#include "StudyRoom.h"
#include <fstream>
#include <iostream>
#include <windows.h>
#include <commdlg.h>
using namespace std;

int readNumber(const string& prompt);

// An empty path opens the normal Windows file picker.
bool importLayout(StudyRoom& next) {
    cout << "One row per line. Separate labels with spaces or commas. Use - for aisles.\n"
         << "Enter a file name (e.g. sample.csv), or press Enter to browse: ";
    string path;
    if (!getline(cin, path))
        return false;

    ifstream input;
    if (path.empty()) {
        wchar_t name[MAX_PATH] = {};
        OPENFILENAMEW dialog = {};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = GetConsoleWindow();
        dialog.lpstrTitle = L"Choose a seating plan";
        dialog.lpstrFilter = L"Seat maps (*.txt, *.csv)\0*.txt;*.csv\0";
        dialog.lpstrFile = name;
        dialog.nMaxFile = MAX_PATH;
        dialog.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
        if (!GetOpenFileNameW(&dialog))
            return false;
        input.open(name);
    } else {
        if (path.front() == '"' && path.back() == '"')
            path = path.substr(1, path.size() - 2);
        input.open(path.c_str());
    }
    if (!input) {
        cout << "Cannot open the layout file.\n";
        return false;
    }
    return next.readGrid(input);
}

bool createLayout(StudyRoom& next, int mode) {
    if (mode == 3)
        return importLayout(next);

    int rows = readNumber("Rows (1-30): ");
    int cols = readNumber("Columns per row (1-12, including aisles): ");
    if (rows < 1 || rows > StudyRoom::MAX_ROWS || cols < 1 || cols > StudyRoom::MAX_COLS) {
        cout << "Choose 1-30 rows and 1-12 columns.\n";
        return false;
    }

    if (mode == 1) {
        int start = readNumber("First seat number: ");
        if (start < 1 || start > 100000000 - rows * cols) {
            cout << "Seat numbers must fit in eight digits.\n";
            return false;
        }
        next.makeGrid(rows, cols, start);
        return true;
    }
    cout << "Enter " << cols << " positions per row. Example: A01 A02 - A03 A04\n"
         << "Use - for an aisle. Seat labels must be unique (up to 8 characters).\n";
    return next.readGrid(cin, rows, cols);
}

bool previewLayout(const StudyRoom& room, StudyRoom& next) {
    if (next.capacity() < room.bookingCount()) {
        cout << "Too few seats for " << room.bookingCount() << " current bookings.\n";
        return false;
    }
    vector<Seat> displaced = room.carryBookingsTo(next);
    cout << "\nLAYOUT PREVIEW  |  " << room.capacity() << " -> " << next.capacity()
         << " seats, " << displaced.size() << " bookings to move\n";
    next.showSeats();
    for (const Seat& old : displaced) {
        cout << "Seat " << old.getNumber() << " was removed. Student "
             << old.getStudentId() << " needs a new seat.\n";
        string target;
        while (true) {
            cout << "Choose a free label (0 to discard the whole change): ";
            if (!getline(cin, target) || target == "0")
                return false;
            if (next.book(upperCase(target), old.getStudentId()))
                break;
            cout << "Seat unavailable. Try another label.\n";
        }
        next.showSeats();
    }
    string answer;
    cout << "Apply this layout and keep all bookings? (y/n): ";
    getline(cin, answer);
    return upperCase(answer) == "Y";
}

void librarianMenu(StudyRoom& room) {
    string code;
    cout << "\nLibrarian demo code (0 to return): ";
    getline(cin, code);
    if (code != "2026") {
        if (code != "0")
            cout << "Incorrect librarian code.\n";
        return;
    }
    cout << "\nLIBRARIAN  |  " << room.capacity() << " seats, "
         << room.bookingCount() << " booked\n"
         << "1. Automatic numbering    2. Custom rows\n"
         << "3. Import TXT or CSV      0. Back\n"
         << "Layout option: ";
    string option;
    getline(cin, option);
    if (option == "0")
        return;
    if (option != "1" && option != "2" && option != "3") {
        cout << "Unknown layout option.\n";
        return;
    }

    StudyRoom next;
    if (createLayout(next, stoi(option)) && previewLayout(room, next)) {
        room = next;
        cout << "Layout applied. Use 5 to save and exit.\n";
    } else {
        cout << "Layout unchanged.\n";
        if (room.capacity() > 0)
            room.showSeats();
    }
}
