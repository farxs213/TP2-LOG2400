#include <materiel/SystemeChauffageCompact.h>

double SystemeChauffageCompact::calculerDuree(double temperatureCible) const
{
	return (temperatureCible-20)/vitesse;
}

double SystemeChauffageCompact::chauffer(double temperatureCible)
{
	// Le chauffage est simulé : aucune attente réelle.
	return calculerDuree(temperatureCible);
}
