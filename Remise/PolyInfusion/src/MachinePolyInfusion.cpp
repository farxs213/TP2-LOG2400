#include <MachinePolyInfusion.h>
#include <Profils/ProfilVert.h>
#include <Profils/ProfilNoir.h>
#include <Profils/ProfilOolong.h>
#include <util/Quantites.h>
#include <iostream>
#include <string>

namespace
{
    std::string obtenirNomThe(TypeThe typeThe)
    {
        switch (typeThe)
        {
        case TypeThe::VERT: return "vert";
        case TypeThe::NOIR: return "noir";
        case TypeThe::OOLONG: return "oolong";
        }

        return "";
    }
}

MachinePolyInfusion::MachinePolyInfusion(FabriqueMachine& fabrique)
{
    systemeChauffage = fabrique.creerSystemeChauffage();
    distributeurEau = fabrique.creerDistributeurEau();
    distributeurThe = fabrique.creerDistributeurThe();
    reserves.ajouterObservateur(&notificationEcran);
    reserves.ajouterObservateur(&notificationDistante);
}

bool MachinePolyInfusion::selectionnerProfil(TypeThe typeThe)
{
    if (!definirProfil(typeThe))
    {
        std::cout << "Erreur : type de thé inconnu." << std::endl;
        return false;
    }

    std::cout << "Thé sélectionné : " << obtenirNomThe(typeThe) << "." << std::endl;
    return true;
}

bool MachinePolyInfusion::definirProfil(std::optional<TypeThe> typeThe)
{
    if (!typeThe.has_value())
    {
        profilActuel.reset();
        return true;
    }

    switch (*typeThe)
    {
    case TypeThe::VERT: profilActuel = std::make_unique<ProfilVert>(); break;
    case TypeThe::NOIR: profilActuel = std::make_unique<ProfilNoir>(); break;
    case TypeThe::OOLONG: profilActuel = std::make_unique<ProfilOolong>(); break;
    default: return false;
    }

    return true;
}

std::optional<TypeThe> MachinePolyInfusion::obtenirTypeTheSelectionne() const
{
    if (!profilActuel)
    {
        return std::nullopt;
    }

    return profilActuel->obtenirTypeThe();
}

bool MachinePolyInfusion::definirNombrePortions(int nombre)
{
    if (nombre <= 0)
    {
        return false;
    }

    nombrePortions = nombre;
    return true;
}

bool MachinePolyInfusion::reglerNombrePortions(int nombre)
{
    if (!definirNombrePortions(nombre))
    {
        std::cout << "Erreur : le nombre de portions doit être un entier strictement positif." << std::endl;
        return false;
    }

    std::cout << "Nombre de portions : " << nombrePortions << "." << std::endl;
    return true;
}

int MachinePolyInfusion::obtenirNombrePortions() const
{
    return nombrePortions;
}

void MachinePolyInfusion::afficherConfiguration() const
{
    const auto typeThe = obtenirTypeTheSelectionne();
    std::cout << "Thé sélectionné : "
              << (typeThe.has_value() ? obtenirNomThe(*typeThe) : "aucun")
              << "." << std::endl;
    std::cout << "Nombre de portions : " << nombrePortions << "." << std::endl;
}

void MachinePolyInfusion::infuser()
{
    if (!profilActuel)
    {
        std::cout << "Erreur : aucun thé sélectionné." << std::endl;
        return;
    }

    if (!systemeChauffage || !distributeurEau || !distributeurThe)
    {
        std::cout << "Erreur : composants de la machine indisponibles." << std::endl;
        return;
    }

    const double besoinEau = nombrePortions * profilActuel->calculerBesoinEau(distributeurEau.get());
    const double besoinThe = nombrePortions * profilActuel->calculerBesoinThe(distributeurThe.get());
    const TypeThe typeThe = profilActuel->obtenirTypeThe();

    if (!quantites::valide(besoinEau) || !quantites::valide(besoinThe))
    {
        std::cout << "Erreur : besoins du profil invalides. Aucune consommation effectuée." << std::endl;
        return;
    }

    if (!reserves.eauSuffisante(besoinEau))
    {
        std::cout << "Erreur : réserve d’eau insuffisante." << std::endl;
        std::cout << "Quantité requise : " << quantites::formater(besoinEau) << " mL. Quantité disponible : " << quantites::formater(reserves.obtenirEau()) << " mL." << std::endl;
        std::cout << "Aucune consommation effectuée." << std::endl;
        return;
    }

    if (!reserves.theSuffisant(typeThe, besoinThe))
    {
        std::cout << "Erreur : réserve de thé " << obtenirNomThe(typeThe) << " insuffisante." << std::endl;
        std::cout << "Quantité requise : " << quantites::formater(besoinThe) << " g. Quantité disponible : " << quantites::formater(reserves.obtenirThe(typeThe)) << " g." << std::endl;
        std::cout << "Aucune consommation effectuée." << std::endl;
        return;
    }

    for (int i = 0; i < nombrePortions; ++i)
    {
        profilActuel->preparer(systemeChauffage.get(), distributeurEau.get(), distributeurThe.get(), &reserves);
    }
}

void MachinePolyInfusion::afficherReserves() const
{
    std::cout << "Eau : " << quantites::formater(reserves.obtenirEau()) << " mL" << std::endl;
    std::cout << "Thé vert : " << quantites::formater(reserves.obtenirThe(TypeThe::VERT)) << " g" << std::endl;
    std::cout << "Thé noir : " << quantites::formater(reserves.obtenirThe(TypeThe::NOIR)) << " g" << std::endl;
    std::cout << "Thé oolong : " << quantites::formater(reserves.obtenirThe(TypeThe::OOLONG)) << " g" << std::endl;
}

void MachinePolyInfusion::remplirEau(double quantite)
{
    if (!quantites::ajoutPossible(reserves.obtenirEau(), quantite))
    {
        std::cout << "Erreur : quantité de remplissage invalide ou non représentable." << std::endl;
        return;
    }

    std::cout << "Ajout d’eau : " << quantites::formater(quantite) << " mL." << std::endl;
    reserves.remplirEau(quantite);
}

void MachinePolyInfusion::remplirThe(TypeThe typeThe, double quantite)
{
    if (obtenirNomThe(typeThe).empty() || !quantites::ajoutPossible(reserves.obtenirThe(typeThe), quantite))
    {
        std::cout << "Erreur : type de thé ou quantité de remplissage invalide." << std::endl;
        return;
    }

    std::cout << "Ajout de thé " << obtenirNomThe(typeThe) << " : " << quantites::formater(quantite) << " g." << std::endl;
    reserves.remplirThe(typeThe, quantite);
}

void MachinePolyInfusion::configurerNotificationsDistantes(bool activer)
{
    if (activer)
    {
        if (!notificationsDistantesActives)
        {
            reserves.ajouterObservateur(&notificationDistante);
            notificationsDistantesActives = true;
        }

        std::cout << "Notifications à distance activées." << std::endl;
    }
    else
    {
        if (notificationsDistantesActives)
        {
            reserves.retirerObservateur(&notificationDistante);
            notificationsDistantesActives = false;
        }

        std::cout << "Notifications à distance désactivées." << std::endl;
    }
}
