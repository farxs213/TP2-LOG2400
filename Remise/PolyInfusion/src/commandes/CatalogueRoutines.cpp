#include <commandes/CatalogueRoutines.h>
#include <commandes/CommandeComposite.h>
#include <commandes/CommandePortions.h>
#include <commandes/CommandeSelection.h>
#include <utility>

CatalogueRoutines::CatalogueRoutines(MachinePolyInfusion& machine)
{
    auto solo = std::make_unique<CommandeComposite>();
    solo->ajouter(std::make_unique<CommandeSelection>(machine, TypeThe::VERT));
    solo->ajouter(std::make_unique<CommandePortions>(machine, 1));
    routines.emplace("solo", std::move(solo));

    auto duo = std::make_unique<CommandeComposite>();
    duo->ajouter(std::make_unique<CommandeSelection>(machine, TypeThe::NOIR));
    duo->ajouter(std::make_unique<CommandePortions>(machine, 2));
    routines.emplace("duo", std::move(duo));

    auto matin = std::make_unique<CommandeComposite>();
    matin->ajouter(routines.at("duo")->cloner());
    matin->ajouter(std::make_unique<CommandeSelection>(machine, TypeThe::OOLONG));
    routines.emplace("matin", std::move(matin));
}

const Commande* CatalogueRoutines::obtenirRoutine(const std::string& nom) const
{
    const auto it = routines.find(nom);
    return it == routines.end() ? nullptr : it->second.get();
}

std::unique_ptr<Commande> CatalogueRoutines::creerCommande(const std::string& nom) const
{
    const auto* routine = obtenirRoutine(nom);
    return routine ? routine->cloner() : nullptr;
}
