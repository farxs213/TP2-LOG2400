#pragma once
#include "ProfilInfusion.h"

class ProfilOolong : public ProfilInfusion
{
public:
	ProfilOolong()
	{
		dureeInfusion = 90;
		temperatureCible = 90;
	}
	virtual double calculerBesoinEau(const DistributeurEau* distributeurEau) const override;
	virtual TypeThe obtenirTypeThe() const override;
	virtual void preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
		DistributeurThe* distributeurThe, Reserves* reserves) override;
private:
	double volumeRincage = 50;
};
