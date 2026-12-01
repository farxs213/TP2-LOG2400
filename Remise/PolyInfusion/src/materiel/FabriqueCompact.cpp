#include <materiel/FabriqueCompact.h>
#include <materiel/DistributeurEauCompact.h>
#include <materiel/DistributeurTheCompact.h>
#include <materiel/SystemeChauffageCompact.h>

std::unique_ptr<DistributeurEau> FabriqueCompact::creerDistributeurEau()
{
    return std::make_unique<DistributeurEauCompact>();
}

std::unique_ptr<DistributeurThe> FabriqueCompact::creerDistributeurThe()
{
    return std::make_unique<DistributeurTheCompact>();
}

std::unique_ptr<SystemeChauffage> FabriqueCompact::creerSystemeChauffage()
{
    return std::make_unique<SystemeChauffageCompact>();
}
