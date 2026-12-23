//
// Created by akin on 12/23/26.
//

#ifndef PROJE_PROJECT_H
#define PROJE_PROJECT_H

#include "Assessment.h"

class Project: public Assessment
{
private:
    double bonusLimit;
public:
    Project();
    double getMaxScore();
    double contribution(double);
};


#endif //PROJE_PROJECT_H