#include <materiel/SystemeChauffagePro.h>

double SystemeChauffagePro::calculerDuree(double temperatureCible) const
{
	return (temperatureCible-20)/vitesse;
}

double SystemeChauffagePro::chauffer(double temperatureCible)
{
	// Le chauffage est simulé : aucune attente réelle.
	return calculerDuree(temperatureCible);
}
