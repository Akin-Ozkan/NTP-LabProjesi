// Yazan: Akın Özkan
#include "Exam.h"

Exam::Exam(std::string name, double weight, double minScore): Assessment( name, weight), minScore(minScore)
{

}

double Exam::getMaxScore() const
{
    return 100;
}

double Exam::contribution(double score) const
{
    return getWeight() * score / getMaxScore();
}

bool Exam::isPassing(double score) const
{
    if (score >= minScore) return true;
    else return false;
}