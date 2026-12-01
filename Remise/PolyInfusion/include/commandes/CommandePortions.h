#pragma once

#include <commandes/Commande.h>

class MachinePolyInfusion;

class CommandePortions : public Commande
{
public:
    CommandePortions(MachinePolyInfusion& machine, int nombre);

    bool executer() override;
    void annuler() override;
    void retablir() override;
    std::unique_ptr<Commande> cloner() const override;
    std::string decrire() const override;

private:
    MachinePolyInfusion& machine;
    int nombre;
    int ancienNombre = 1;
};
