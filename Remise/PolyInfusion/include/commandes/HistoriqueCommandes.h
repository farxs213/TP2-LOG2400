#pragma once

#include <commandes/Commande.h>
#include <memory>
#include <vector>

class HistoriqueCommandes
{
public:
    bool executer(std::unique_ptr<Commande> commande);
    bool annuler();
    bool retablir();

private:
    std::vector<std::unique_ptr<Commande>> commandesExecutees;
    std::vector<std::unique_ptr<Commande>> commandesAnnulees;
};
