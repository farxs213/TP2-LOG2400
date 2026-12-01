#pragma once

#include <memory>
#include <string>
#include <vector>

class IterateurRoutine;

class Commande
{
public:
    virtual ~Commande() = default;

    virtual bool executer() = 0;

    virtual void annuler() = 0;
    virtual void retablir() = 0;

    virtual std::unique_ptr<Commande> cloner() const = 0;

    virtual std::string decrire() const = 0;

private:
    friend class IterateurRoutine;
    virtual const std::vector<std::unique_ptr<Commande>>* obtenirEnfants() const
    {
        return nullptr;
    }
};
