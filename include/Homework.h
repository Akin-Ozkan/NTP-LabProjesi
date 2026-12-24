#ifndef PROJE_HOMEWORK_H
#define PROJE_HOMEWORK_H

#include "Assessment.h"

class Homework: public Assessment
{
private:
    double maxScore;
public:
    Homework(std::string, double, double);
    double getMaxScore() const override;
    double contribution(double) const override;
};


#endif //PROJE_HOMEWORK_H