#include <Profils/ProfilInfusion.h>
#include <util/Quantites.h>
#include <iostream>

double ProfilInfusion::calculerBesoinThe(const DistributeurThe* distributeurThe) const
{
	if (distributeurThe!=nullptr)
	{
		return distributeurThe->calculerConsommation(quantiteThe);

	}

	return 0;
}

void ProfilInfusion::preparerDirectement(const char* nomThe, SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
    DistributeurThe* distributeurThe, Reserves* reserves)
{
    if (!systemeChauffage || !distributeurEau || !distributeurThe || !reserves) return;

    const double besoinEau = calculerBesoinEau(distributeurEau);
    const double besoinThe = calculerBesoinThe(distributeurThe);

    if (!reserves->eauSuffisante(besoinEau) || !reserves->theSuffisant(obtenirTypeThe(), besoinThe)) return;

    std::cout << "Préparation d’un thé " << nomThe << "." << std::endl;

    const double dureeChauffage = systemeChauffage->chauffer(temperatureCible);

    if (!std::isfinite(dureeChauffage) || dureeChauffage < 0.0)
    {
        std::cout << "Erreur : chauffage impossible." << std::endl;
        return;
    }

    std::cout << "Chauffage à " << quantites::formater(temperatureCible) << " °C : " << quantites::formater(dureeChauffage) << " secondes simulées." << std::endl;
    std::cout << "Consommation d’eau : " << quantites::formater(besoinEau) << " mL." << std::endl;

    if (!quantites::proches(distributeurEau->distribuer(volumeEauService, reserves), besoinEau))
    {
        std::cout << "Erreur : distribution impossible. Préparation interrompue." << std::endl;
        return;
    }

    std::cout << "Consommation de thé " << nomThe << " : " << quantites::formater(besoinThe) << " g." << std::endl;

    if (!quantites::proches(distributeurThe->distribuer(obtenirTypeThe(), quantiteThe, reserves), besoinThe))
    {
        std::cout << "Erreur : distribution impossible. Préparation interrompue." << std::endl;
        return;
    }

    std::cout << "Infusion : " << quantites::formater(dureeInfusion) << " secondes simulées." << std::endl;
    std::cout << "Service : " << quantites::formater(volumeEauService) << " mL." << std::endl;
    std::cout << "Votre thé est prêt." << std::endl;
}
