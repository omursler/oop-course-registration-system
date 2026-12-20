/*
 * 20/12/2026
 * Written by Omurhan Isler
 *
 */

#ifndef COURSESTATUS_H
#define COURSESTATUS_H

#include <string>

enum class CourseStatus { Open, Grading, Finalized };

inline std::string toString(CourseStatus status) {
    switch (status) {
        case CourseStatus::Open:
            return "Open";
        case CourseStatus::Grading:
            return "Grading";
        case CourseStatus::Finalized:
            return "Finalized";
        default:
            return "Unknown";
    }
}

#endif // end COURSESTATUS_H
