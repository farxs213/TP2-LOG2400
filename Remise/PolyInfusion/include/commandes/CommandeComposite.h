#pragma once

#include <commandes/Commande.h>
#include <memory>
#include <vector>

class CommandeComposite : public Commande
{
public:
    bool ajouter(std::unique_ptr<Commande> commande);
    bool executer() override;
    void annuler() override;
    void retablir() override;
    std::unique_ptr<Commande> cloner() const override;
    std::string decrire() const override;

private:
    const std::vector<std::unique_ptr<Commande>>* obtenirEnfants() const override;
    std::vector<std::unique_ptr<Commande>> commandes;
};
