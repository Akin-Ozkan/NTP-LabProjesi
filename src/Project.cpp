#include "Project.h"

Project::Project(std::string name, double weight, double bonusLimit): Assessment(name, weight), bonusLimit(bonusLimit)
{

}

double Project::getMaxScore() const
{
    return 100 + bonusLimit;
}

double Project::contribution(double score) const
{
    return getWeight() * score / getMaxScore();
}