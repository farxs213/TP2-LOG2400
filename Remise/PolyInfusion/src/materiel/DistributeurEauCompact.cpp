#include <materiel/DistributeurEauCompact.h>
#include <materiel/Reserves.h>
double DistributeurEauCompact::calculerConsommation(double quantite) const
{
	return quantite * facteur;
}

double DistributeurEauCompact::distribuer(double quantite, Reserves* reserves)
{

	if (reserves==nullptr)
	{
		return 0;
	}

	double consommation = calculerConsommation(quantite);

	if (reserves->consommerEau(consommation))
	{
		return consommation;
	}

	return 0;
}
