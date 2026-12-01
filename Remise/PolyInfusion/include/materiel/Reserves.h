#pragma once
#include <string>
#include <vector>
#include "TypeThe.h"

class ObservateurReserve;

class Reserves
{
public:
    Reserves() = default;
    Reserves(const Reserves&) = delete;
    Reserves& operator=(const Reserves&) = delete;
    Reserves(Reserves&&) = delete;
    Reserves& operator=(Reserves&&) = delete;

    void ajouterObservateur(ObservateurReserve* observateur);
    void retirerObservateur(ObservateurReserve* observateur);

    void remplirEau(double quantite);
    void remplirThe(TypeThe typeThe, double quantite);
    double obtenirEau() const;
    double obtenirThe(TypeThe typeThe) const;
    bool eauSuffisante(double quantiteNecessaire) const;
    bool theSuffisant(TypeThe typeThe, double quantiteNecessaire) const;
    bool consommerEau(double quantite);
    bool consommerThe(TypeThe typeThe, double quantite);

private:
    void notifierObservateurs(const std::string& message);
    double eauDisponible = 2000.0;
    std::vector<ObservateurReserve*> observateurs;
    static constexpr double seuilEau = 500.0;
    static constexpr double seuilThe = 10.0;
    double theNoir = 20.0;
    double theVert = 20.0;
    double theOolong = 20.0;
};
