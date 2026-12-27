// Yazan: Akın Özkan | Sabit 100 puanlık sınav değerlendirme sınıfı.
#ifndef PROJE_EXAM_H
#define PROJE_EXAM_H

#include "Assessment.h"

class Exam: public Assessment
{
private:
    double minScore;
public:
    Exam(std::string, double, double);
    double getMaxScore() const override;
    double contribution(double) const override;
    bool isPassing(double) const override;
};


#endif //PROJE_EXAM_H