// Yazan: Akın Özkan | Geçme barajlı harf notu hesaplama politikası.
#ifndef PROJE_LETTERGRADING_H
#define PROJE_LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading: public GradingPolicy
{
public:
    LetterGrading();
    std::string letterFor(double, bool) const override;
};


#endif //PROJE_LETTERGRADING_H