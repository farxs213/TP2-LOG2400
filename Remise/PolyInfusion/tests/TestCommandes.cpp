#include <MachinePolyInfusion.h>
#include <commandes/CommandeSelection.h>
#include <commandes/CommandePortions.h>
#include <materiel/FabriquePro.h>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    class CaptureSortie
    {
    public:
        CaptureSortie() : ancien(std::cout.rdbuf(sortie.rdbuf())) {}
        ~CaptureSortie() { std::cout.rdbuf(ancien); }
        CaptureSortie(const CaptureSortie&) = delete;
        CaptureSortie& operator=(const CaptureSortie&) = delete;
        std::string contenu() const { return sortie.str(); }
    private:
        std::ostringstream sortie;
        std::streambuf* ancien;
    };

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
        CommandeSelection vert(machine, TypeThe::VERT);
        CommandeSelection noir(machine, TypeThe::NOIR);
        CommandePortions trois(machine, 3);
        CommandePortions deux(machine, 2);
        verifier(!machine.obtenirTypeTheSelectionne().has_value(), "Selection initiale");
        verifier(machine.obtenirNombrePortions() == 1, "Portions initiales");

        verifier(vert.executer(), "Execution selection vert");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::VERT, "Selection vert");
        verifier(noir.executer(), "Execution selection noir");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::NOIR, "Selection noir");
        noir.annuler();
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::VERT, "Annulation noir");
        vert.annuler();
        verifier(!machine.obtenirTypeTheSelectionne(), "Annulation premiere selection");
        vert.retablir();
        noir.retablir();
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::NOIR, "Retablissement noir");

        verifier(trois.executer(), "Execution portions 3");
        verifier(deux.executer(), "Execution portions 2");
        deux.annuler();
        verifier(machine.obtenirNombrePortions() == 3, "Annulation portions 2");
        trois.annuler();
        verifier(machine.obtenirNombrePortions() == 1, "Annulation portions 3");
        trois.retablir();
        deux.retablir();
        verifier(machine.obtenirNombrePortions() == 2, "Retablissement portions 2");

        CommandePortions invalide(machine, 0);
        verifier(!invalide.executer(), "Refus de zero portion");
        verifier(machine.obtenirNombrePortions() == 2, "Etat conserve apres refus");

        CommandeSelection invalideSelection(machine, static_cast<TypeThe>(-1));
        verifier(!invalideSelection.executer(), "Refus de type invalide");
        verifier(machine.obtenirTypeTheSelectionne() == TypeThe::NOIR, "Selection conservee apres refus");

        CaptureSortie capture;
        deux.annuler();
        deux.retablir();
        noir.annuler();
        noir.retablir();
        verifier(capture.contenu().empty(), "Annulation et retablissement silencieux");
    }
    catch (const std::exception& erreur)
    {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    std::cout << "Tests des commandes elementaires reussis.\n";
    return 0;
}
