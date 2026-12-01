#include <MachinePolyInfusion.h>
#include <commandes/CatalogueRoutines.h>
#include <commandes/CommandeComposite.h>
#include <commandes/CommandePortions.h>
#include <commandes/CommandeSelection.h>
#include <commandes/HistoriqueCommandes.h>
#include <commandes/IterateurRoutine.h>
#include <materiel/FabriquePro.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    void verifier(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    std::vector<std::string> descriptions(const Commande& commande)
    {
        IterateurRoutine iterateur(commande);
        std::vector<std::string> resultat;

        while (iterateur.aSuivant())
            resultat.push_back(iterateur.suivant().decrire());

        return resultat;
    }
}

int main()
{
    try
    {
        FabriquePro fabrique;
        MachinePolyInfusion machine(fabrique);
        const CatalogueRoutines catalogue(machine);
        HistoriqueCommandes historique;
        verifier(historique.executer(std::make_unique<CommandeSelection>(machine, TypeThe::VERT)), "Selection initiale");
        verifier(historique.executer(std::make_unique<CommandePortions>(machine, 3)), "Portions initiales");
        verifier(historique.annuler(), "Undo avant apercu");

        const auto* matin = catalogue.obtenirRoutine("matin");
        const auto* solo = catalogue.obtenirRoutine("solo");
        const auto* duo = catalogue.obtenirRoutine("duo");
        verifier(matin && solo && duo, "Routines disponibles");

        const std::vector<std::string> attenduMatin{
            "Sélectionner le thé noir.",
            "Régler le nombre de portions à 2.",
            "Sélectionner le thé oolong."
        };
        verifier(descriptions(*matin) == attenduMatin, "Apercu exact de matin");
        verifier(descriptions(*solo) == std::vector<std::string>{
            "Sélectionner le thé vert.", "Régler le nombre de portions à 1."
        }, "Apercu solo");
        verifier(descriptions(*duo) == std::vector<std::string>{
            "Sélectionner le thé noir.", "Régler le nombre de portions à 2."
        }, "Apercu duo");
        verifier(!catalogue.obtenirRoutine("inconnue"), "Routine inconnue");

        IterateurRoutine premier(*matin);
        IterateurRoutine second(*matin);

        for (const auto& attendu : attenduMatin)
        {
            verifier(premier.aSuivant() && second.aSuivant(), "Iterateurs non epuises");
            verifier(premier.suivant().decrire() == attendu, "Premier parcours");
            verifier(second.suivant().decrire() == attendu, "Second parcours");
        }

        verifier(!premier.aSuivant() && !second.aSuivant(), "Fin des deux parcours");
        bool exception = false;
        try { premier.suivant(); }
        catch (const std::out_of_range&) { exception = true; }
        verifier(exception, "Fin de parcours protegee");

        CommandeComposite vide;
        verifier(descriptions(vide).empty(), "Composite vide");
        CommandeComposite mixte;
        mixte.ajouter(std::make_unique<CommandeComposite>());
        mixte.ajouter(std::make_unique<CommandePortions>(machine, 7));
        mixte.ajouter(std::make_unique<CommandeComposite>());
        verifier(descriptions(mixte) == std::vector<std::string>{
            "Régler le nombre de portions à 7."
        }, "Sous-composites vides ignores");

        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::VERT, "Selection inchangee");
        verifier(machine.obtenirNombrePortions() == 1, "Portions inchangees");
        verifier(historique.retablir(), "Redo conserve apres apercu");
        verifier(machine.obtenirNombrePortions() == 3, "Portions apres redo");
        verifier(historique.annuler() && historique.annuler(), "Undo conserve apres apercu");
        verifier(!historique.annuler() && !machine.obtenirTypeTheSelectionne(), "Aucune entree d'apercu");
    }
    catch (const std::exception& erreur)
    {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    std::cout << "Tests de l'iterateur reussis.\n";
    return 0;
}
