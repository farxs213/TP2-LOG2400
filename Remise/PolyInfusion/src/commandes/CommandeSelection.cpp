#include <commandes/CommandeSelection.h>
#include <MachinePolyInfusion.h>

CommandeSelection::CommandeSelection(MachinePolyInfusion& machine, TypeThe typeThe)
    : machine(machine), typeThe(typeThe)
{
}

bool CommandeSelection::executer()
{
    const auto precedent = machine.obtenirTypeTheSelectionne();

    if (!machine.selectionnerProfil(typeThe))
        return false;

    ancienTypeThe = precedent;
    return true;
}

void CommandeSelection::annuler()
{
    machine.definirProfil(ancienTypeThe);
}

void CommandeSelection::retablir()
{
    machine.definirProfil(typeThe);
}

std::unique_ptr<Commande> CommandeSelection::cloner() const
{
    return std::make_unique<CommandeSelection>(machine, typeThe);
}

std::string CommandeSelection::decrire() const
{
    switch (typeThe)
    {
    case TypeThe::VERT: return "Sélectionner le thé vert.";
    case TypeThe::NOIR: return "Sélectionner le thé noir.";
    case TypeThe::OOLONG: return "Sélectionner le thé oolong.";
    }

    return "Sélectionner un type de thé invalide.";
}
