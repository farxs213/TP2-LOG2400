#include <Profils/ProfilOolong.h>
#include <util/Quantites.h>
#include <iostream>

double ProfilOolong::calculerBesoinEau(const DistributeurEau* distributeurEau) const
{
    return distributeurEau ? distributeurEau->calculerConsommation(volumeRincage) + distributeurEau->calculerConsommation(volumeEauService) : 0.0;
}

TypeThe ProfilOolong::obtenirTypeThe() const
{
    return TypeThe::OOLONG;
}

void ProfilOolong::preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
    DistributeurThe* distributeurThe, Reserves* reserves)
{
    if (!systemeChauffage || !distributeurEau || !distributeurThe || !reserves) return;

    const double besoinEau = calculerBesoinEau(distributeurEau);
    const double besoinThe = calculerBesoinThe(distributeurThe);

    if (!reserves->eauSuffisante(besoinEau) || !reserves->theSuffisant(obtenirTypeThe(), besoinThe)) return;

    const double eauRincage = distributeurEau->calculerConsommation(volumeRincage);
    const double eauService = distributeurEau->calculerConsommation(volumeEauService);

    if (!quantites::valide(eauRincage) || !quantites::valide(eauService)) return;

    std::cout << "Préparation d’un thé oolong." << std::endl;

    double dureeChauffage = systemeChauffage->chauffer(temperatureCible);

    if (!std::isfinite(dureeChauffage) || dureeChauffage < 0.0)
    {
        std::cout << "Erreur : chauffage impossible." << std::endl;
        return;
    }

    std::cout << "Chauffage de l’eau de rinçage à " << quantites::formater(temperatureCible) << " °C : " << quantites::formater(dureeChauffage) << " secondes simulées." << std::endl;
    std::cout << "Consommation d’eau : " << quantites::formater(eauRincage) << " mL." << std::endl;

    if (!quantites::proches(distributeurEau->distribuer(volumeRincage, reserves), eauRincage))
    {
        std::cout << "Erreur : distribution impossible. Préparation interrompue." << std::endl;
        return;
    }

    std::cout << "Consommation de thé oolong : " << quantites::formater(besoinThe) << " g." << std::endl;

    if (!quantites::proches(distributeurThe->distribuer(obtenirTypeThe(), quantiteThe, reserves), besoinThe))
    {
        std::cout << "Erreur : distribution impossible. Préparation interrompue." << std::endl;
        return;
    }

    std::cout << "Rinçage des feuilles." << std::endl;
    std::cout << "Évacuation de l’eau de rinçage." << std::endl;
    dureeChauffage = systemeChauffage->chauffer(temperatureCible);

    if (!std::isfinite(dureeChauffage) || dureeChauffage < 0.0)
    {
        std::cout << "Erreur : chauffage impossible." << std::endl;
        return;
    }

    std::cout << "Chauffage de l’eau de préparation à " << quantites::formater(temperatureCible) << " °C : " << quantites::formater(dureeChauffage) << " secondes simulées." << std::endl;
    std::cout << "Consommation d’eau : " << quantites::formater(eauService) << " mL." << std::endl;

    if (!quantites::proches(distributeurEau->distribuer(volumeEauService, reserves), eauService))
    {
        std::cout << "Erreur : distribution impossible. Préparation interrompue." << std::endl;
        return;
    }

    std::cout << "Infusion : " << quantites::formater(dureeInfusion) << " secondes simulées." << std::endl;
    std::cout << "Service : " << quantites::formater(volumeEauService) << " mL." << std::endl;
    std::cout << "Votre thé est prêt." << std::endl;
}
