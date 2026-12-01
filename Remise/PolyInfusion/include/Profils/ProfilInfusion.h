#pragma once
#include <materiel/DistributeurEau.h>
#include <materiel/DistributeurThe.h>
#include <materiel/SystemeChauffage.h>
#include <materiel/Reserves.h>

class ProfilInfusion
{
public:
    virtual double calculerBesoinEau(const DistributeurEau* distributeurEau) const = 0;
    double calculerBesoinThe(const DistributeurThe* distributeurThe) const;
    virtual TypeThe obtenirTypeThe() const = 0;
    virtual void preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
        DistributeurThe* distributeurThe, Reserves* reserves) = 0;
    virtual ~ProfilInfusion() = default;
protected:
    void preparerDirectement(const char* nomThe, SystemeChauffage* systemeChauffage,
        DistributeurEau* distributeurEau, DistributeurThe* distributeurThe, Reserves* reserves);

    double volumeEauService = 250;
    double quantiteThe = 5;
    double dureeInfusion = 0;
    double temperatureCible = 0;
};
