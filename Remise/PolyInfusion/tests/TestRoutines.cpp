#include <MachinePolyInfusion.h>
#include <commandes/CatalogueRoutines.h>
#include <commandes/HistoriqueCommandes.h>
#include <materiel/FabriquePro.h>
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <utility>

namespace
{
    void verifier(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    void verifierConfiguration(const MachinePolyInfusion& machine, TypeThe type, int portions)
    {
        verifier(machine.obtenirTypeTheSelectionne() == type, "Type de the inattendu");
        verifier(machine.obtenirNombrePortions() == portions, "Nombre de portions inattendu");
    }

    class CaptureSortie
    {
    public:
        CaptureSortie() : ancien(std::cout.rdbuf(sortie.rdbuf())) {}
        ~CaptureSortie() { std::cout.rdbuf(ancien); }
        std::string contenu() const { return sortie.str(); }
    private:
        std::ostringstream sortie;
        std::streambuf* ancien;
    };
}

int main()
{
    try
    {
        FabriquePro fabrique;
        MachinePolyInfusion machine(fabrique);
        HistoriqueCommandes historique;
        CaptureSortie capture;
        const CatalogueRoutines catalogue(machine);
        verifier(capture.contenu().empty(), "Construction silencieuse");
        verifier(!machine.obtenirTypeTheSelectionne(), "Selection initiale inchangee");
        verifier(machine.obtenirNombrePortions() == 1, "Portions initiales inchangees");
        verifier(!historique.annuler() && !historique.retablir(), "Historique initial vide");

        verifier(catalogue.obtenirRoutine("solo") != nullptr, "Solo disponible");
        verifier(catalogue.obtenirRoutine("duo") != nullptr, "Duo disponible");
        verifier(catalogue.obtenirRoutine("matin") != nullptr, "Matin disponible");
        verifier(!catalogue.creerCommande("inconnue"), "Routine inconnue");

        verifier(historique.executer(catalogue.creerCommande("solo")), "Execution solo");
        verifierConfiguration(machine, TypeThe::VERT, 1);
        verifier(historique.executer(catalogue.creerCommande("duo")), "Execution duo");
        verifierConfiguration(machine, TypeThe::NOIR, 2);
        verifier(historique.annuler(), "Undo duo");
        verifierConfiguration(machine, TypeThe::VERT, 1);
        verifier(!historique.executer(catalogue.creerCommande("inconnue")), "Refus routine inconnue");
        verifier(historique.retablir(), "Redo conserve apres routine inconnue");
        verifierConfiguration(machine, TypeThe::NOIR, 2);

        verifier(machine.definirProfil(TypeThe::VERT), "Configuration de test");
        verifier(machine.definirNombrePortions(3), "Configuration de test");
        HistoriqueCommandes historiqueMatin;
        const auto avant = capture.contenu().size();
        auto premiere = catalogue.creerCommande("matin");
        auto seconde = catalogue.creerCommande("matin");
        verifier(premiere && seconde && premiere.get() != seconde.get(), "Deux objets distincts");
        verifier(capture.contenu().size() == avant, "Clonage silencieux");
        verifierConfiguration(machine, TypeThe::VERT, 3);

        verifier(historiqueMatin.executer(std::move(premiere)), "Premier matin");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(capture.contenu().substr(avant) ==
            "Thé sélectionné : noir.\nNombre de portions : 2.\nThé sélectionné : oolong.\n",
            "Ordre exact des commandes");
        verifier(historiqueMatin.executer(std::move(seconde)), "Second matin");
        verifier(historiqueMatin.annuler(), "Undo second matin");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(historiqueMatin.annuler(), "Undo premier matin");
        verifierConfiguration(machine, TypeThe::VERT, 3);
        verifier(!historiqueMatin.annuler(), "Deux entrees seulement");
        const auto avantRedo = capture.contenu().size();
        verifier(historiqueMatin.retablir() && historiqueMatin.retablir(), "Deux redo");
        verifierConfiguration(machine, TypeThe::OOLONG, 2);
        verifier(capture.contenu().size() == avantRedo, "Redo silencieux");
    }
    catch (const std::exception& erreur)
    {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    std::cout << "Tests du catalogue de routines reussis.\n";
    return 0;
}
