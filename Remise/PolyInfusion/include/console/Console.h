#pragma once

#include <string>

namespace console {

// Une instruction console est une donnée issue de la saisie utilisateur.
// Elle ne constitue pas une implémentation du patron Commande.
enum class TypeInstruction {
    Vide, Selection, Portions, Configuration, Infuser, Reserves, RemplirEau, RemplirThe,
    Notifications, Routine, Apercu, Undo, Redo, Aide, Quitter, Invalide
};

struct Instruction {
    TypeInstruction type = TypeInstruction::Vide;
    std::string the;
    std::string nomRoutine;
    double quantite = 0.0;
    int nombrePortions = 1;
    bool notificationsActives = false;
    std::string erreur;
};

Instruction analyser(const std::string& ligne);
void afficherAide();

} // namespace console
