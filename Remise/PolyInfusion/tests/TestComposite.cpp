#include <MachinePolyInfusion.h>
#include <commandes/CommandeComposite.h>
#include <commandes/CommandeSelection.h>
#include <commandes/CommandePortions.h>
#include <commandes/HistoriqueCommandes.h>
#include <materiel/FabriquePro.h>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
    void verifier(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    std::unique_ptr<CommandeComposite> creerMatin(MachinePolyInfusion& machine)
    {
        auto duo = std::make_unique<CommandeComposite>();
        duo->ajouter(std::make_unique<CommandeSelection>(machine, TypeThe::NOIR));
        duo->ajouter(std::make_unique<CommandePortions>(machine, 2));

        auto matin = std::make_unique<CommandeComposite>();
        matin->ajouter(std::move(duo));
        matin->ajouter(std::make_unique<CommandeSelection>(machine, TypeThe::OOLONG));
        return matin;
    }

    void verifierConfiguration(MachinePolyInfusion& machine, TypeThe type, int portions)
    {
        verifier(machine.obtenirTypeTheSelectionne() == type, "Type de the inattendu");
        verifier(machine.obtenirNombrePortions() == portions, "Nombre de portions inattendu");
    }
}

int main()
{
    try
    {
        FabriquePro fabrique;
        MachinePolyInfusion machine(fabrique);
        HistoriqueCommandes historique;
        verifier(machine.definirProfil(TypeThe::VERT), "Configuration initiale du test");
        verifier(machine.definirNombrePortions(3), "Configuration initiale des portions");

        auto matin = creerMatin(machine);
        verifier(!matin->ajouter(nullptr), "Refus d'un enfant nul");
        verifierConfiguration(machine, TypeThe::VERT, 3);
        verifier(historique.executer(std::move(matin)), "Execution composite");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(historique.annuler(), "Annulation en ordre inverse");
        verifierConfiguration(machine, TypeThe::VERT, 3);
        verifier(!historique.annuler(), "Une seule entree dans l'historique");
        verifier(historique.retablir(), "Retablissement composite");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(!historique.retablir(), "Une seule entree redo");

        verifier(historique.executer(creerMatin(machine)), "Seconde execution independante");
        verifier(historique.annuler(), "Annulation de la seconde execution");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(historique.annuler(), "Annulation de la premiere execution");
        verifierConfiguration(machine, TypeThe::VERT, 3);

        auto invalide = std::make_unique<CommandeComposite>();
        invalide->ajouter(std::make_unique<CommandeSelection>(machine, TypeThe::NOIR));
        auto enfant = std::make_unique<CommandeComposite>();
        enfant->ajouter(std::make_unique<CommandePortions>(machine, 5));
        enfant->ajouter(std::make_unique<CommandePortions>(machine, 0));
        invalide->ajouter(std::move(enfant));
        verifier(!historique.executer(std::move(invalide)), "Refus composite invalide");
        verifierConfiguration(machine, TypeThe::VERT, 3);
        verifier(!historique.annuler(), "Echec absent de la pile undo");
        verifier(historique.retablir(), "Premier redo conserve apres echec");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(historique.retablir(), "Second redo conserve apres echec");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
    }
    catch (const std::exception& erreur)
    {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    std::cout << "Tests des commandes composites reussis.\n";
    return 0;
}
