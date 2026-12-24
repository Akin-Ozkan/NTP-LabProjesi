//
// Created by akin on 12/23/26.
//

#ifndef PROJE_HOMEWORK_H
#define PROJE_HOMEWORK_H

#include "Assessment.h"

class Homework: public Assessment
{
private:
    double maxScore;
public:
    Homework(std::string, double);
    double getMaxScore() const override;
    double contribution(double);
};


#endif //PROJE_HOMEWORK_H