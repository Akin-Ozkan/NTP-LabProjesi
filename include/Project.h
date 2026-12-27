// Yazan: Akın Özkan | Bonus limitli proje değerlendirme sınıfı tanımı.
#ifndef PROJE_PROJECT_H
#define PROJE_PROJECT_H

#include "Assessment.h"

class Project: public Assessment
{
private:
    double bonusLimit;
public:
    Project(std::string, double, double);
    double getMaxScore() const override;
    double contribution(double) const override;
};


#endif //PROJE_PROJECT_H