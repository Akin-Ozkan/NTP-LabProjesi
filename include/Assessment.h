// Yazan: Akın Özkan | Değerlendirme taban sınıfı, ağırlık ve doğrulama arayüzü.
#ifndef PROJE_ASSESSMENT_H
#define PROJE_ASSESSMENT_H

#include <string>

class Assessment
{
private:
    std::string name;
    double weight;
public:
    Assessment(std::string, double);
    std::string getName() const;
    virtual ~Assessment() = default;
    virtual double getWeight() const;
    virtual double getMaxScore() const = 0;
    virtual void validateScore(double) const;
    virtual double contribution(double) const = 0;
    virtual bool isPassing(double) const;
};


#endif //PROJE_ASSESSMENT_H