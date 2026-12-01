#include <commandes/IterateurRoutine.h>
#include <stdexcept>

IterateurRoutine::IterateurRoutine(const Commande& racine)
    : aVisiter{&racine}
{
    avancer();
}

bool IterateurRoutine::aSuivant() const
{
    return !aVisiter.empty();
}

const Commande& IterateurRoutine::suivant()
{
    if (!aSuivant())
        throw std::out_of_range("Iterateur de routine epuise");

    const auto* commande = aVisiter.back();
    aVisiter.pop_back();
    avancer();
    return *commande;
}

void IterateurRoutine::avancer()
{
    while (!aVisiter.empty())
    {
        const auto* enfants = aVisiter.back()->obtenirEnfants();

        if (!enfants)
            return;

        aVisiter.pop_back();

        for (auto it = enfants->rbegin(); it != enfants->rend(); ++it)
            aVisiter.push_back(it->get());
    }
}
