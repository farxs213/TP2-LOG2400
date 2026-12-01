#include <commandes/CommandePortions.h>
#include <MachinePolyInfusion.h>

CommandePortions::CommandePortions(MachinePolyInfusion& machine, int nombre)
    : machine(machine), nombre(nombre)
{
}

bool CommandePortions::executer()
{
    const int precedent = machine.obtenirNombrePortions();

    if (!machine.reglerNombrePortions(nombre))
        return false;

    ancienNombre = precedent;
    return true;
}

void CommandePortions::annuler()
{
    machine.definirNombrePortions(ancienNombre);
}

void CommandePortions::retablir()
{
    machine.definirNombrePortions(nombre);
}

std::unique_ptr<Commande> CommandePortions::cloner() const
{
    return std::make_unique<CommandePortions>(machine, nombre);
}

std::string CommandePortions::decrire() const
{
    return "Régler le nombre de portions à " + std::to_string(nombre) + ".";
}
