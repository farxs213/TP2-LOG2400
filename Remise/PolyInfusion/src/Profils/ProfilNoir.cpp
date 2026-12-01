#include <Profils/ProfilNoir.h>

double ProfilNoir::calculerBesoinEau(const DistributeurEau* distributeurEau) const
{
    return distributeurEau ? distributeurEau->calculerConsommation(volumeEauService) : 0.0;
}

TypeThe ProfilNoir::obtenirTypeThe() const
{
    return TypeThe::NOIR;
}

void ProfilNoir::preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
    DistributeurThe* distributeurThe, Reserves* reserves)
{
    preparerDirectement("noir", systemeChauffage, distributeurEau, distributeurThe, reserves);
}
