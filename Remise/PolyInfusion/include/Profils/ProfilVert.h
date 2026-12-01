#pragma once
#include "ProfilInfusion.h"

class ProfilVert : public ProfilInfusion
{
public:
	ProfilVert()
	{
		dureeInfusion = 120;
		temperatureCible = 80;
	}
	virtual double calculerBesoinEau(const DistributeurEau* distributeurEau) const override;
	virtual TypeThe obtenirTypeThe() const override;
	virtual void preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
		DistributeurThe* distributeurThe, Reserves* reserves) override;
};
