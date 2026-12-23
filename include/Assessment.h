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
    Assessment();
    virtual double getWeight();
    virtual double getMaxScore() = 0;
    virtual void validateScore(double);
    virtual double contribution() = 0;
    virtual bool isPassing(double);
};


#endif //PROJE_ASSESSMENT_H