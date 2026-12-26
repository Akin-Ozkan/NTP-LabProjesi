#include "Homework.h"

Homework::Homework(std::string name, double weight, double maxScore): Assessment(name, weight), maxScore(maxScore)
{
}

double Homework::getMaxScore() const
{
    return maxScore;
}

double Homework::contribution(double score) const
{
    return getWeight() * score / maxScore;
}
