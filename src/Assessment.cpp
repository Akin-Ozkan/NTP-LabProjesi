#include "Assessment.h"

Assessment::Assessment(std::string name, double weight): name(name), weight(weight)
{
}

double Assessment::getWeight() const
{
    return weight;
}

double Assessment::contribution(double score) const
{

}

bool Assessment::isPassing(double) const
{
    return true;
}