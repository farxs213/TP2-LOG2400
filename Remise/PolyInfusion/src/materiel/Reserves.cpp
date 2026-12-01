#include <materiel/Reserves.h>
#include <materiel/ObservateurReserve.h>
#include <util/Quantites.h>
#include <algorithm>

namespace
{
    std::string nomThe(TypeThe type)
    {
        switch (type)
        {
        case TypeThe::VERT: return "vert";
        case TypeThe::NOIR: return "noir";
        case TypeThe::OOLONG: return "oolong";
        }

        return "";
    }
}

void Reserves::ajouterObservateur(ObservateurReserve* observateur)
{
    if (observateur && std::find(observateurs.begin(), observateurs.end(), observateur) == observateurs.end())
        observateurs.push_back(observateur);
}

void Reserves::retirerObservateur(ObservateurReserve* observateur)
{
    observateurs.erase(std::remove(observateurs.begin(), observateurs.end(), observateur), observateurs.end());
}

void Reserves::remplirEau(double quantite)
{
    if (!quantites::ajoutPossible(eauDisponible, quantite)) return;

    const double ancienneValeur = eauDisponible;
    eauDisponible = quantites::ajusterSeuil(eauDisponible + quantite, seuilEau, quantite);

    if (ancienneValeur < seuilEau && eauDisponible >= seuilEau)
        notifierObservateurs("Réserve d’eau de nouveau suffisante : " + quantites::formater(eauDisponible) + " mL.");
}

void Reserves::remplirThe(TypeThe typeThe, double quantite)
{
    const double ancienneValeur = obtenirThe(typeThe);

    if (nomThe(typeThe).empty() || !quantites::ajoutPossible(ancienneValeur, quantite)) return;

    const double nouvelleValeur = quantites::ajusterSeuil(ancienneValeur + quantite, seuilThe, quantite);

    switch (typeThe)
    {
    case TypeThe::VERT: theVert = nouvelleValeur; break;
    case TypeThe::NOIR: theNoir = nouvelleValeur; break;
    case TypeThe::OOLONG: theOolong = nouvelleValeur; break;
    }

    if (ancienneValeur < seuilThe && nouvelleValeur >= seuilThe)
        notifierObservateurs("Réserve de thé " + nomThe(typeThe) + " de nouveau suffisante : " + quantites::formater(nouvelleValeur) + " g.");
}

bool Reserves::consommerEau(double quantite)
{
    if (!eauSuffisante(quantite)) return false;

    const double ancienneValeur = eauDisponible;
    eauDisponible = quantites::ajusterSeuil(quantites::apresConsommation(eauDisponible, quantite), seuilEau, quantite);

    if (ancienneValeur >= seuilEau && eauDisponible < seuilEau)
        notifierObservateurs("Réserve d’eau faible : " + quantites::formater(eauDisponible) + " mL.");

    return true;
}

bool Reserves::consommerThe(TypeThe typeThe, double quantite)
{
    if (!theSuffisant(typeThe, quantite)) return false;

    const double ancienneValeur = obtenirThe(typeThe);
    const double nouvelleValeur = quantites::ajusterSeuil(quantites::apresConsommation(ancienneValeur, quantite), seuilThe, quantite);

    switch (typeThe)
    {
    case TypeThe::VERT: theVert = nouvelleValeur; break;
    case TypeThe::NOIR: theNoir = nouvelleValeur; break;
    case TypeThe::OOLONG: theOolong = nouvelleValeur; break;
    }

    if (ancienneValeur >= seuilThe && nouvelleValeur < seuilThe)
        notifierObservateurs("Réserve de thé " + nomThe(typeThe) + " faible : " + quantites::formater(nouvelleValeur) + " g.");

    return true;
}

double Reserves::obtenirEau() const { return eauDisponible; }

double Reserves::obtenirThe(TypeThe typeThe) const
{
    switch (typeThe)
    {
    case TypeThe::VERT: return theVert;
    case TypeThe::NOIR: return theNoir;
    case TypeThe::OOLONG: return theOolong;
    }

    return 0.0;
}

bool Reserves::eauSuffisante(double quantiteNecessaire) const
{
    return quantites::suffisante(eauDisponible, quantiteNecessaire);
}

bool Reserves::theSuffisant(TypeThe typeThe, double quantiteNecessaire) const
{
    return quantites::suffisante(obtenirThe(typeThe), quantiteNecessaire);
}

void Reserves::notifierObservateurs(const std::string& message)
{
    const auto inscrits = observateurs;

    for (auto* observateur : inscrits)
        if (std::find(observateurs.begin(), observateurs.end(), observateur) != observateurs.end())
            observateur->notifier(message);
}
