#include "Assessment.h"
#include "Exceptions.h"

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

std::string Assessment::getName() const
{
    return name;
}

void Assessment::validateScore(double score) const {
    if (score < 0.0 || score > getMaxScore()) {
        throw InvalidScore("Not geçerli aralıkta değil.");
    }
}