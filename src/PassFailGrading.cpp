// Yazan: Akın Özkan
#include "PassFailGrading.h"
#include <string>

PassFailGrading::PassFailGrading(): GradingPolicy()
{

}

std::string PassFailGrading::letterFor(double average, bool passed) const
{
    if (average >= 60 && passed == true) return "YT";
    else return "YZ";
}