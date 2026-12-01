#include "console/Console.h"
#include <MachinePolyInfusion.h>
#include <commandes/CommandeSelection.h>
#include <commandes/CommandePortions.h>
#include <commandes/HistoriqueCommandes.h>
#include <commandes/CatalogueRoutines.h>
#include <commandes/IterateurRoutine.h>
#include <materiel/FabriqueCompact.h>
#include <materiel/FabriquePro.h>
#include <materiel/TypeThe.h>
#include <iostream>
#include <cstddef>
#include <memory>
#include <string>
#include <stdexcept>
#include <utility>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc != 2 || (std::string(argv[1]) != "compact" && std::string(argv[1]) != "pro")) {
        std::cerr << "Utilisation : PolyInfusion <compact|pro>\n";
        return 1;
    }

    const std::string modele = argv[1];
    std::unique_ptr<FabriqueMachine> fabrique;

    if (modele == "compact") fabrique = std::make_unique<FabriqueCompact>();
    else fabrique = std::make_unique<FabriquePro>();
    MachinePolyInfusion machine(*fabrique);
    HistoriqueCommandes historique;
    const CatalogueRoutines catalogue(machine);

    auto convertirType = [](const std::string& type) {
        if (type == "vert") return TypeThe::VERT;

        if (type == "noir") return TypeThe::NOIR;

        if (type == "oolong") return TypeThe::OOLONG;

        throw std::invalid_argument("Type de thé inconnu");
    };
    std::cout << "Machine PolyInfusion démarrée : modèle "
              << (modele == "compact" ? "Compact" : "Pro") << ".\n";

    for (std::string ligne; std::cout << "> " << std::flush, std::getline(std::cin, ligne);) {
        const auto instruction = console::analyser(ligne);

        switch (instruction.type) {
        case console::TypeInstruction::Vide: break;
        case console::TypeInstruction::Aide: console::afficherAide(); break;
        case console::TypeInstruction::Quitter:
            std::cout << "Arrêt de PolyInfusion.\n";
            return 0;
        case console::TypeInstruction::Invalide:
            std::cout << "Erreur : " << instruction.erreur << '\n'; break;
        case console::TypeInstruction::Selection:
            historique.executer(std::make_unique<CommandeSelection>(machine, convertirType(instruction.the)));
            break;
        case console::TypeInstruction::Portions:
            historique.executer(std::make_unique<CommandePortions>(machine, instruction.nombrePortions));
            break;
        case console::TypeInstruction::Routine: {
            auto commande = catalogue.creerCommande(instruction.nomRoutine);

            if (!commande) {
                std::cout << "Erreur : routine inconnue.\n";
            } else if (historique.executer(std::move(commande))) {
                std::cout << "Routine appliquée : " << instruction.nomRoutine << ".\n";
            }

            break;
        }
        case console::TypeInstruction::Apercu: {
            const auto* routine = catalogue.obtenirRoutine(instruction.nomRoutine);

            if (!routine) {
                std::cout << "Erreur : routine inconnue.\n";
                break;
            }

            IterateurRoutine iterateur(*routine);
            std::size_t numero = 1;

            while (iterateur.aSuivant()) {
                std::cout << numero++ << ". " << iterateur.suivant().decrire() << '\n';
            }

            break;
        }
        case console::TypeInstruction::Undo:
            std::cout << (historique.annuler()
                ? "Opération annulée.\n"
                : "Erreur : aucune opération à annuler.\n");
            break;
        case console::TypeInstruction::Redo:
            std::cout << (historique.retablir()
                ? "Opération rétablie.\n"
                : "Erreur : aucune opération à rétablir.\n");
            break;
        case console::TypeInstruction::Configuration: machine.afficherConfiguration(); break;
        case console::TypeInstruction::Infuser: machine.infuser(); break;
        case console::TypeInstruction::Reserves: machine.afficherReserves(); break;
        case console::TypeInstruction::RemplirEau: machine.remplirEau(instruction.quantite); break;
        case console::TypeInstruction::RemplirThe: machine.remplirThe(convertirType(instruction.the), instruction.quantite); break;
        case console::TypeInstruction::Notifications: machine.configurerNotificationsDistantes(instruction.notificationsActives); break;
        }
    }

    std::cout << "\nArrêt de PolyInfusion.\n";
    return 0;
}
