#ifndef SEAT_H
#define SEAT_H

#include <string>

class Seat {
private:
    std::string number;
    int studentId;  // 0 means the seat is free.

public:
    explicit Seat(const std::string& label) : number(label), studentId(0) {}

    const std::string& getNumber() const {
        return number;
    }

    bool isAisle() const {
        return number == "-";
    }

    bool isFree() const {
        return !isAisle() && studentId == 0;
    }

    int getStudentId() const {
        return studentId;
    }

    bool book(int id) {
        if (!isFree() || id <= 0)
            return false;
        studentId = id;
        return true;
    }

    bool cancel(int id) {
        if (id <= 0 || studentId != id)
            return false;
        studentId = 0;
        return true;
    }
};

#endif
