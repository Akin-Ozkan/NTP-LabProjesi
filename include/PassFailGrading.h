//
// Created by akin on 12/23/26.
//

#ifndef PROJE_PASSFAILGRADING_H
#define PROJE_PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading: public GradingPolicy
{
    public:
    PassFailGrading();
    std::string letterFor(double, bool);
};


#endif //PROJE_PASSFAILGRADING_H