//
// Created by akin on 12/23/26.
//

#ifndef PROJE_LETTERGRADING_H
#define PROJE_LETTERGRADING_H

#include "GradingPolicy.h"
#include <string>

class LetterGrading: public GradingPolicy
{
public:
    LetterGrading();
    std::string letterFor(double, bool) override;
};


#endif //PROJE_LETTERGRADING_H