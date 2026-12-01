#pragma once

class SystemeChauffage
{
public:
	virtual double calculerDuree(double temperatureCible) const=0;
	virtual double chauffer(double temperatureCible)=0;
	virtual ~SystemeChauffage()=default;
};
