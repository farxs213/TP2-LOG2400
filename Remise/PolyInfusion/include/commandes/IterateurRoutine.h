#pragma once

#include <commandes/Commande.h>
#include <vector>

class IterateurRoutine
{
public:
    explicit IterateurRoutine(const Commande& racine);
    bool aSuivant() const;
    const Commande& suivant();

private:
    void avancer();
    std::vector<const Commande*> aVisiter;
};
