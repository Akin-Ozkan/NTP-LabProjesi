// Yazan: Akın Özkan
#include "Assessment.h"
#include <stdexcept>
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

void Assessment::validateScore(double score) const
{
    if (score < 0 || score > getMaxScore()) throw InvalidScore("Geçersiz Not!\n");
}
std::string Assessment::getName() const
{
    return name;
}