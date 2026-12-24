#ifndef PROJE_EXAM_H
#define PROJE_EXAM_H

#include "Assessment.h"
#include <string>
class Exam: public Assessment
{
private:
    double minScore;
public:
    Exam(std::string, double);
    double getMaxScore() const override;
    double contribution(bool);
    bool isPassing(double) const override;
};


#endif //PROJE_EXAM_H