// class Homework: public Assessment
// {
// private:
//     double maxScore;
// public:
//     Homework();
//     double getMaxScore() override;
//     double contribution(double);
// };

#include "Homework.h"
#include <string>

Homework::Homework(std::string name, double weight): Assessment(name, weight)
{

}

double Homework::getMaxScore() const
{

}

double Homework::contribution(double)
{
}
