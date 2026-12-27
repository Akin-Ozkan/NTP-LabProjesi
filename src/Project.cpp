#include "Project.h"

#include <iostream>
#include <stdexcept>

Project::Project(std::string name, double weight, double bonusLimit): Assessment(name, weight)
{
    if (bonusLimit < 0) throw std::invalid_argument("Bonus limit negatif olamaz.\n");
    this->bonusLimit = bonusLimit;
}

double Project::getMaxScore() const
{
    return 100 + bonusLimit;
}

double Project::contribution(double score) const
{
    validateScore(score);
    return getWeight() * score / getMaxScore();
}