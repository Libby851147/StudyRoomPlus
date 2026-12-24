#ifndef STUDY_ROOM_H
#define STUDY_ROOM_H

#include "Seat.h"
#include <iosfwd>
#include <vector>

class StudyRoom {
private:
    std::vector<Seat> seats;  // Left to right, then front to back.
    int columns = 0;

public:
    static const int MAX_ROWS = 30;
    static const int MAX_COLS = 12;

    int seatIndex(const std::string& number) const;
    std::string findSeat(int id) const;
    bool book(const std::string& number, int id);
    bool cancel(const std::string& number, int id);
    int capacity() const;
    int bookingCount() const;
    void showSeats() const;

    void makeGrid(int rows, int cols, int start);
    bool readGrid(std::istream& input, int rows = 0, int cols = 0);
    std::vector<Seat> carryBookingsTo(StudyRoom& next) const;
    bool load();
    bool save() const;
};

std::string upperCase(std::string text);

#endif
