#pragma once
#include "SystemeChauffage.h"

class SystemeChauffagePro : public SystemeChauffage
{

public:
	double calculerDuree(double temperatureCible) const override;
	double chauffer(double temperatureCible) override;
private:
	double vitesse = 10.0;

};
