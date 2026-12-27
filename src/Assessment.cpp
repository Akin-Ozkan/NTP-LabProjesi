#include "Assessment.h"
<<<<<<< HEAD
#include <stdexcept>
=======
#include "Exceptions.h"
>>>>>>> 7dcc842b5faeb375b9ed14aa442b63b74e7c1acf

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

<<<<<<< HEAD
void Assessment::validateScore(double score) const
{

        if (score < 0 || score > getMaxScore()) throw std::out_of_range("Geçersiz Not!\n");
=======
std::string Assessment::getName() const
{
    return name;
}

void Assessment::validateScore(double score) const {
    if (score < 0.0 || score > getMaxScore()) {
        throw InvalidScore("Not geçerli aralıkta değil.");
    }
>>>>>>> 7dcc842b5faeb375b9ed14aa442b63b74e7c1acf
}