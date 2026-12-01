#include <commandes/HistoriqueCommandes.h>
#include <utility>

bool HistoriqueCommandes::executer(std::unique_ptr<Commande> commande)
{
    if (!commande || !commande->executer())
        return false;

    commandesExecutees.push_back(std::move(commande));
    commandesAnnulees.clear();
    return true;
}

bool HistoriqueCommandes::annuler()
{
    if (commandesExecutees.empty())
        return false;

    commandesExecutees.back()->annuler();
    commandesAnnulees.push_back(std::move(commandesExecutees.back()));
    commandesExecutees.pop_back();
    return true;
}

bool HistoriqueCommandes::retablir()
{
    if (commandesAnnulees.empty())
        return false;

    commandesAnnulees.back()->retablir();
    commandesExecutees.push_back(std::move(commandesAnnulees.back()));
    commandesAnnulees.pop_back();
    return true;
}
