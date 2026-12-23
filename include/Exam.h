//
// Created by akin on 12/23/26.
//

#ifndef PROJE_EXAM_H
#define PROJE_EXAM_H

#include "Assessment.h"

class Exam: public Assessment
{
private:
    double minScore;
public:
    Exam();
    double getMaxScore() override;
    double contribution(bool);
    bool isPassing(double);
};


#endif //PROJE_EXAM_H