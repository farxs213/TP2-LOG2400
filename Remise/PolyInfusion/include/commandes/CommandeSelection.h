#pragma once

#include <commandes/Commande.h>
#include <materiel/TypeThe.h>
#include <optional>

class MachinePolyInfusion;

class CommandeSelection : public Commande
{
public:
    CommandeSelection(MachinePolyInfusion& machine, TypeThe typeThe);

    bool executer() override;
    void annuler() override;
    void retablir() override;
    std::unique_ptr<Commande> cloner() const override;
    std::string decrire() const override;

private:
    MachinePolyInfusion& machine;
    TypeThe typeThe;
    std::optional<TypeThe> ancienTypeThe;
};
