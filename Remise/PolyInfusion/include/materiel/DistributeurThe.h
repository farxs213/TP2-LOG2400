#pragma once
#include <materiel/TypeThe.h>
class Reserves;
class DistributeurThe
{
public:
    virtual double calculerConsommation(double quantite) const = 0;
    virtual double distribuer(TypeThe typeThe, double quantite, Reserves* reserves) = 0;
    virtual ~DistributeurThe() = default;
};
