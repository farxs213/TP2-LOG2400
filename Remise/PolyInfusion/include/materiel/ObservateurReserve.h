#pragma once
#include <string>

class ObservateurReserve
{
public:
    virtual ~ObservateurReserve() = default;
    virtual void notifier(const std::string& message) = 0;
};
