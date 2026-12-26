#include "Assessment.h"

Assessment::Assessment(std::string name, double weight): name(name), weight(weight)
{
}

double Assessment::getWeight() const
{
    return weight;
}

bool Assessment::isPassing(double score) const
{
    return true;
}