#pragma once
#include "DistributeurEau.h"

class DistributeurEauPro : public DistributeurEau
{
public:
	double calculerConsommation(double quantite) const override;
	double distribuer(double quantite, Reserves* reserves) override;
private:
	double facteur = 1.0;
};
