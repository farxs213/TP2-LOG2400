#include <materiel/FabriquePro.h>
#include <materiel/DistributeurEauPro.h>
#include <materiel/DistributeurThePro.h>
#include <materiel/SystemeChauffagePro.h>

std::unique_ptr<DistributeurEau> FabriquePro::creerDistributeurEau()
{
    return std::make_unique<DistributeurEauPro>();
}

std::unique_ptr<DistributeurThe> FabriquePro::creerDistributeurThe()
{
    return std::make_unique<DistributeurThePro>();
}

std::unique_ptr<SystemeChauffage> FabriquePro::creerSystemeChauffage()
{
    return std::make_unique<SystemeChauffagePro>();
}
