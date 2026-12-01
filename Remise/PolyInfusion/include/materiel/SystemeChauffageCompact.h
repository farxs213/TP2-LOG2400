#pragma once
#include "SystemeChauffage.h"

class SystemeChauffageCompact : public SystemeChauffage
{

public:
	double calculerDuree(double temperatureCible) const override;
	double chauffer(double temperatureCible) override;
private:
	double vitesse = 5.0;

};
