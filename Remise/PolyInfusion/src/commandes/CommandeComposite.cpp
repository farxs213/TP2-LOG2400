#include <commandes/CommandeComposite.h>
#include <utility>

bool CommandeComposite::ajouter(std::unique_ptr<Commande> commande)
{
    if (!commande)
        return false;

    commandes.push_back(std::move(commande));
    return true;
}

bool CommandeComposite::executer()
{
    for (auto it = commandes.begin(); it != commandes.end(); ++it)
    {
        if (!(*it)->executer())
        {
            while (it != commandes.begin())
            {
                --it;
                (*it)->annuler();
            }

            return false;
        }
    }

    return true;
}

void CommandeComposite::annuler()
{
    for (auto it = commandes.rbegin(); it != commandes.rend(); ++it)
        (*it)->annuler();
}

void CommandeComposite::retablir()
{
    for (const auto& commande : commandes)
        commande->retablir();
}

std::unique_ptr<Commande> CommandeComposite::cloner() const
{
    auto copie = std::make_unique<CommandeComposite>();

    for (const auto& commande : commandes)
        copie->ajouter(commande->cloner());

    return copie;
}

std::string CommandeComposite::decrire() const
{
    return "Routine composée.";
}

const std::vector<std::unique_ptr<Commande>>* CommandeComposite::obtenirEnfants() const
{
    return &commandes;
}
