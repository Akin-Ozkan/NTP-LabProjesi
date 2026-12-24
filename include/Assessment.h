//
// Created by akin on 12/23/26.
//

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
    virtual ~Assessment() = default;
    virtual double getWeight();
    virtual double getMaxScore() const = 0;
    virtual void validateScore(double) const = 0;
    virtual double contribution() const = 0;
    virtual bool isPassing(double) const;
};


#endif //PROJE_ASSESSMENT_H