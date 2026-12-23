//
// Created by akin on 12/23/26.
//

#ifndef PROJE_GRADINGPOLICY_H
#define PROJE_GRADINGPOLICY_H

#include <string>
class GradingPolicy
{
public:
    GradingPolicy();
    virtual std::string letterFor(double, bool) = 0;
};


#endif //PROJE_GRADINGPOLICY_H