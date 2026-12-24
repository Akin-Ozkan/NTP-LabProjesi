// class Assessment
// {
// private:
//     std::string name;
//     double weight;
// public:
//     Assessment(std::string, double);
//     virtual double getWeight();
//     virtual double getMaxScore() = 0;
//     virtual void validateScore(double);
//     virtual double contribution() = 0;
//     virtual bool isPassing(double);
// };

#include "Assessment.h"
#include <string>

Assessment::Assessment(std::string name, double weight): name(name), weight(weight)
{
}

double Assessment::getWeight()
{
    return weight;
}

bool Assessment::isPassing(double) const
{
    return true;
}