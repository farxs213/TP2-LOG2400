#pragma once
#include <memory>
#include <optional>
#include <materiel/FabriqueMachine.h>
#include <materiel/Reserves.h>
#include <materiel/NotificationEcran.h>
#include <materiel/NotificationDistante.h>
#include <Profils/ProfilInfusion.h>

class MachinePolyInfusion
{
public:
    MachinePolyInfusion(FabriqueMachine& fabrique);
    MachinePolyInfusion(const MachinePolyInfusion&) = delete;
    MachinePolyInfusion& operator=(const MachinePolyInfusion&) = delete;
    MachinePolyInfusion(MachinePolyInfusion&&) = delete;
    MachinePolyInfusion& operator=(MachinePolyInfusion&&) = delete;

    bool selectionnerProfil(TypeThe typeThe);
    bool definirProfil(std::optional<TypeThe> typeThe);
    std::optional<TypeThe> obtenirTypeTheSelectionne() const;

    bool definirNombrePortions(int nombre);
    bool reglerNombrePortions(int nombre);
    int obtenirNombrePortions() const;
    void afficherConfiguration() const;
    void infuser();
    void afficherReserves() const;
    void remplirEau(double quantite);
    void remplirThe(TypeThe typeThe, double quantite);
    void configurerNotificationsDistantes(bool activer);

private:
    std::unique_ptr<SystemeChauffage> systemeChauffage;
    std::unique_ptr<DistributeurEau> distributeurEau;
    std::unique_ptr<DistributeurThe> distributeurThe;
    std::unique_ptr<ProfilInfusion> profilActuel;

    NotificationEcran notificationEcran;
    NotificationDistante notificationDistante;
    Reserves reserves;
    bool notificationsDistantesActives = true;
    int nombrePortions = 1;
};
