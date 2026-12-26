// Yazan: Mehmet Akif Ağlık
// Tarih: 24.12.2026
// Aciklama: Ders durumları için enumeration tanımı

#ifndef COURSE_STATUS_H
#define COURSE_STATUS_H

#include <string>

enum class CourseStatus {
    Open,
    Grading,
    Finalized
};

inline std::string getCourseStatus(CourseStatus status) {
    switch (status) {
    case CourseStatus::Open:
        return "Open";
    case CourseStatus::Grading:
        return "Grading";
    case CourseStatus::Finalized:
        return "Finalized";
    }
    return "Unknown";
}

#endif