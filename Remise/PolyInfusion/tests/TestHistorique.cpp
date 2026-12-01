#include <MachinePolyInfusion.h>
#include <commandes/CommandeSelection.h>
#include <commandes/CommandePortions.h>
#include <commandes/HistoriqueCommandes.h>
#include <materiel/FabriquePro.h>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace
{
    void verifier(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }
}

int main()
{
    try
    {
        FabriquePro fabrique;
        MachinePolyInfusion machine(fabrique);
        HistoriqueCommandes historique;

        verifier(!historique.annuler(), "Undo initial");
        verifier(!historique.retablir(), "Redo initial");
        verifier(historique.executer(std::make_unique<CommandeSelection>(machine, TypeThe::VERT)), "Selection vert");
        verifier(historique.executer(std::make_unique<CommandePortions>(machine, 2)), "Portions 2");
        verifier(historique.annuler(), "Undo portions");
        verifier(machine.obtenirNombrePortions() == 1, "Portions restaurees");
        verifier(historique.annuler(), "Undo selection");
        verifier(!machine.obtenirTypeTheSelectionne(), "Aucune selection");
        verifier(!historique.annuler(), "Pile undo vide");

        verifier(historique.retablir(), "Redo selection");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::VERT, "Vert restaure");
        verifier(historique.retablir(), "Redo portions");
        verifier(machine.obtenirNombrePortions() == 2, "Deux portions restaurees");
        verifier(!historique.retablir(), "Pile redo vide");

        verifier(historique.annuler(), "Undo avant commande invalide");
        verifier(!historique.executer(std::make_unique<CommandePortions>(machine, 0)), "Portions invalides");
        verifier(!historique.executer(nullptr), "Commande nulle");
        verifier(machine.obtenirNombrePortions() == 1, "Etat inchange");
        verifier(historique.retablir(), "Redo conserve apres echec");
        verifier(machine.obtenirNombrePortions() == 2, "Deux portions apres redo");

        verifier(historique.annuler(), "Undo avant nouvelle selection");
        verifier(historique.executer(std::make_unique<CommandeSelection>(machine, TypeThe::NOIR)), "Selection noir");
        verifier(!historique.retablir(), "Redo efface apres succes");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::NOIR, "Noir selectionne");
        verifier(machine.obtenirNombrePortions() == 1, "Une portion");

        verifier(historique.annuler(), "Undo noir");
        machine.afficherConfiguration();
        machine.infuser();
        machine.remplirEau(100);
        machine.configurerNotificationsDistantes(false);
        verifier(historique.retablir(), "Redo conserve apres operations non reversibles");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::NOIR, "Noir restaure");

        verifier(historique.executer(std::make_unique<CommandePortions>(machine, 1)), "Commande valide sans changement apparent");
        verifier(historique.annuler(), "Commande identique enregistree");
        verifier(machine.obtenirNombrePortions() == 1, "Valeur identique restauree");
        verifier(historique.annuler(), "Undo noir independant");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::VERT, "Vert restaure apres deux annulations");
    }
    catch (const std::exception& erreur)
    {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    std::cout << "Tests de l'historique reussis.\n";
    return 0;
}
