#pragma once

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <string>

namespace quantites
{
    inline bool valide(double valeur)
    {
        return std::isfinite(valeur) && valeur > 0.0;
    }

    inline bool ajoutPossible(double disponible, double quantite)
    {
        if (!valide(quantite)) return false;
        const double grand = std::max(disponible, quantite);
        const double petit = std::min(disponible, quantite);

        if (petit > std::numeric_limits<double>::max() - grand)
            return false;

        const double total = disponible + quantite;

        if (!std::isfinite(total) || total <= disponible)
            return false;

        return total - std::nextafter(total, 0.0) <= 0.5;
    }

    inline bool proches(double a, double b)
    {
        const double tolerance = std::min(1e-12, 16 * std::numeric_limits<double>::epsilon()
            * std::max(std::abs(a), std::abs(b)));
        return std::isfinite(a) && std::isfinite(b) && std::abs(a - b) <= tolerance;
    }

    inline bool suffisante(double disponible, double necessaire)
    {
        return valide(necessaire) && disponible > 0.0
            && (disponible >= necessaire || proches(disponible, necessaire))
            && disponible - necessaire < disponible;
    }

    inline double apresConsommation(double disponible, double quantite)
    {
        return proches(disponible, quantite) ? 0.0 : disponible - quantite;
    }

    inline double ajusterSeuil(double valeur, double seuil, double variation)
    {
        const double tolerance = 32 * std::numeric_limits<double>::epsilon() * seuil;
        return variation > tolerance && std::abs(valeur - seuil) <= tolerance ? seuil : valeur;
    }

    inline std::string formater(double valeur)
    {
        std::ostringstream flux;
        flux.imbue(std::locale::classic());
        flux << std::setprecision(std::numeric_limits<double>::digits10) << valeur;
        std::string texte = flux.str();
        std::replace(texte.begin(), texte.end(), '.', ',');
        return texte;
    }
}
