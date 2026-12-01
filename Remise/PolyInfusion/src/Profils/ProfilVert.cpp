#include <Profils/ProfilVert.h>

double ProfilVert::calculerBesoinEau(const DistributeurEau* distributeurEau) const
{
    return distributeurEau ? distributeurEau->calculerConsommation(volumeEauService) : 0.0;
}

TypeThe ProfilVert::obtenirTypeThe() const
{
    return TypeThe::VERT;
}

void ProfilVert::preparer(SystemeChauffage* systemeChauffage, DistributeurEau* distributeurEau,
    DistributeurThe* distributeurThe, Reserves* reserves)
{
    preparerDirectement("vert", systemeChauffage, distributeurEau, distributeurThe, reserves);
}
