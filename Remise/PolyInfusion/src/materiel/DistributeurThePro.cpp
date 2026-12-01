#include <materiel/DistributeurThePro.h>
#include <materiel/Reserves.h>
double DistributeurThePro::calculerConsommation(double quantite) const
{
	return quantite*facteur;
}

double DistributeurThePro::distribuer(TypeThe typeThe, double quantite, Reserves* reserves)
{
	if (reserves==nullptr)
	{
		return 0;
	}

	double consommation = calculerConsommation(quantite);

	if (reserves->consommerThe(typeThe,consommation))
	{
		return consommation;
	}

	return 0;
}
