// Yazan: Akın Özkan
#include "Homework.h"
#include <stdexcept>

Homework::Homework(std::string name, double weight, double maxScore): Assessment(name, weight)
{
    if (maxScore <= 0) throw std::invalid_argument("En yüksek skor 0'dan büyük olmalı.\n");
    else this->maxScore = maxScore;
}

double Homework::getMaxScore() const
{
    return maxScore;
}

double Homework::contribution(double score) const
{
    return getWeight() * score / maxScore;
}
