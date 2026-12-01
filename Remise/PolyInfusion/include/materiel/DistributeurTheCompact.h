#pragma once
#include "DistributeurThe.h"

class DistributeurTheCompact : public DistributeurThe
{
public:
	double calculerConsommation(double quantite) const override;
	double distribuer(TypeThe typeThe, double quantite, Reserves* reserves) override;
private:
	double facteur = 1.1;
};
