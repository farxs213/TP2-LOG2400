#pragma once

#include <commandes/Commande.h>
#include <map>
#include <memory>
#include <string>

class MachinePolyInfusion;

class CatalogueRoutines
{
public:
    explicit CatalogueRoutines(MachinePolyInfusion& machine);

    const Commande* obtenirRoutine(const std::string& nom) const;
    std::unique_ptr<Commande> creerCommande(const std::string& nom) const;

private:
    std::map<std::string, std::unique_ptr<Commande>> routines;
};
