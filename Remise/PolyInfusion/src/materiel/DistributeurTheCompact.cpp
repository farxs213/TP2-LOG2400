#include <materiel/DistributeurTheCompact.h>
#include <materiel/Reserves.h>
double DistributeurTheCompact::calculerConsommation(double quantite) const
{
	return quantite*facteur;
}

double DistributeurTheCompact::distribuer(TypeThe typeThe, double quantite, Reserves* reserves)
{
	if (reserves==nullptr)
	{
		return 0;
	}

	double consommation = calculerConsommation(quantite);

	if (reserves->consommerThe(typeThe, consommation))
	{
		return consommation;
	}

	return 0;
}
