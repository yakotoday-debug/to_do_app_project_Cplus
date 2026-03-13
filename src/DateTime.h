#pragma once

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

struct DateTime {
    int day{};
    int month{};
    int year{};   // 2-digit year, for example 26 means 2026
    int hour{};
    int minute{};

    [[nodiscard]] std::string toString() const {
        std::ostringstream out;
        out << std::setfill('0')
            << std::setw(2) << day << "/"
            << std::setw(2) << month << "/"
            << std::setw(2) << year << " "
            << std::setw(2) << hour << ":"
            << std::setw(2) << minute;
        return out.str();
    }

    [[nodiscard]] std::time_t toTimeT() const {
        std::tm tm{};
        tm.tm_mday = day;
        tm.tm_mon = month - 1;
        tm.tm_year = 2000 + year - 1900;
        tm.tm_hour = hour;
        tm.tm_min = minute;
        tm.tm_sec = 0;
        tm.tm_isdst = -1;
        return std::mktime(&tm);
    }

    [[nodiscard]] bool sameDate(const DateTime& other) const {
        return day == other.day && month == other.month && year == other.year;
    }

    [[nodiscard]] static DateTime now() {
        const std::time_t currentTime = std::time(nullptr);
        const std::tm* local = std::localtime(&currentTime);

        DateTime dt;
        dt.day = local->tm_mday;
        dt.month = local->tm_mon + 1;
        dt.year = (local->tm_year + 1900) % 100;
        dt.hour = local->tm_hour;
        dt.minute = local->tm_min;
        return dt;
    }

    [[nodiscard]] static DateTime parse(const std::string& dateStr, const std::string& timeStr) {
        DateTime dt;
        char sep1, sep2, sep3;

        std::istringstream dateIn(dateStr);
        dateIn >> dt.day >> sep1 >> dt.month >> sep2 >> dt.year;

        if (!dateIn || sep1 != '/' || sep2 != '/') {
            throw std::invalid_argument("Invalid date format. Use dd/mm/yy");
        }

        std::istringstream timeIn(timeStr);
        timeIn >> dt.hour >> sep3 >> dt.minute;

        if (!timeIn || sep3 != ':') {
            throw std::invalid_argument("Invalid time format. Use hh:mm");
        }

        if (dt.day < 1 || dt.day > 31 ||
            dt.month < 1 || dt.month > 12 ||
            dt.year < 0 || dt.year > 99 ||
            dt.hour < 0 || dt.hour > 23 ||
            dt.minute < 0 || dt.minute > 59) {
            throw std::invalid_argument("Date or time values are out of range");
        }

        return dt;
    }
};

inline bool operator<(const DateTime& a, const DateTime& b) {
    return a.toTimeT() < b.toTimeT();
}

inline bool operator>(const DateTime& a, const DateTime& b) {
    return a.toTimeT() > b.toTimeT();
}

inline bool operator==(const DateTime& a, const DateTime& b) {
    return a.toTimeT() == b.toTimeT();
}