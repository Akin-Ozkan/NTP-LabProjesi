// Yazan: Akın Özkan | Notlandırma politikaları için soyut taban arayüzü.
#ifndef PROJE_GRADINGPOLICY_H
#define PROJE_GRADINGPOLICY_H

#include <string>

class GradingPolicy
{
public:
    GradingPolicy();
    virtual ~GradingPolicy() = default;
    virtual std::string letterFor(double, bool) const = 0;
};


#endif //PROJE_GRADINGPOLICY_H