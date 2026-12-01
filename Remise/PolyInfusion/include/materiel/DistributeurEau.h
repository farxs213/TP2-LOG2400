#pragma once

class Reserves;

class DistributeurEau
{
public:
	virtual double calculerConsommation(double quantite) const=0;
	virtual double distribuer(double quantite, Reserves* reserves) = 0;
	virtual ~DistributeurEau() = default;

};
