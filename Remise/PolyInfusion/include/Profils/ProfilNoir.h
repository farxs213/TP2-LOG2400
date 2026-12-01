#pragma once
#include "ProfilInfusion.h"

class ProfilNoir : public ProfilInfusion
{
public:
	ProfilNoir()
	{
		dureeInfusion = 180;
		temperatureCible = 95;
	}
	virtual double calculerBesoinEau(const DistributeurEau* distributeurEau) const override;
	virtual TypeThe obtenirTypeThe() const override;
	virtual void preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
		DistributeurThe* distributeurThe, Reserves* reserves) override;
};
