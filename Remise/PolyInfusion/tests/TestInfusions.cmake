include("${CMAKE_CURRENT_LIST_DIR}/VerifierScenario.cmake")

set(portionDebut [=[Préparation d’un thé oolong.
Chauffage de l’eau de rinçage à 90 °C : 14 secondes simulées.
Consommation d’eau : 60 mL.
Consommation de thé oolong : 5,5 g.
]=])
set(portionFin [=[Rinçage des feuilles.
Évacuation de l’eau de rinçage.
Chauffage de l’eau de préparation à 90 °C : 14 secondes simulées.
Consommation d’eau : 300 mL.
Infusion : 90 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
]=])
set(alerte [=[[Écran] Réserve de thé oolong faible : 9 g.
[Notification distante] Réserve de thé oolong faible : 9 g.
]=])
set(reserves [=[> Eau : 1280 mL
Thé vert : 20 g
Thé noir : 20 g
Thé oolong : 9 g
]=])
set(attendu "Machine PolyInfusion démarrée : modèle Compact.\n> Thé sélectionné : oolong.\n> Nombre de portions : 2.\n> ${portionDebut}${portionFin}${portionDebut}${alerte}${portionFin}${reserves}")
string(APPEND attendu "> Erreur : réserve de thé oolong insuffisante.\nQuantité requise : 11 g. Quantité disponible : 9 g.\nAucune consommation effectuée.\n${reserves}")
string(APPEND attendu "> Opération annulée.\n> Thé sélectionné : oolong.\nNombre de portions : 1.\n${reserves}> ${portionDebut}${portionFin}")
string(APPEND attendu "> Eau : 920 mL\nThé vert : 20 g\nThé noir : 20 g\nThé oolong : 3,5 g\n> Opération rétablie.\n> Thé sélectionné : oolong.\nNombre de portions : 2.\n> Arrêt de PolyInfusion.\n")
verifier(scenario6 compact [=[selection oolong
portions 2
infuser
reserves
infuser
reserves
undo
configuration
reserves
infuser
reserves
redo
configuration
q
]=] "${attendu}")

verifier(eauInsuffisante compact [=[selection oolong
remplir oolong 20
portions 6
infuser
reserves
q
]=] [=[Machine PolyInfusion démarrée : modèle Compact.
> Thé sélectionné : oolong.
> Ajout de thé oolong : 20 g.
> Nombre de portions : 6.
> Erreur : réserve d’eau insuffisante.
Quantité requise : 2160 mL. Quantité disponible : 2000 mL.
Aucune consommation effectuée.
> Eau : 2000 mL
Thé vert : 20 g
Thé noir : 20 g
Thé oolong : 40 g
> Arrêt de PolyInfusion.
]=])

set(attendu "Machine PolyInfusion démarrée : modèle Pro.\n> Thé sélectionné : vert.\n> Ajout de thé vert : 20 g.\n> Nombre de portions : 8.\n> ")
foreach(i RANGE 1 8)
    string(APPEND attendu "Préparation d’un thé vert.\nChauffage à 80 °C : 6 secondes simulées.\nConsommation d’eau : 250 mL.\n")
    if(i EQUAL 7)
        string(APPEND attendu "[Écran] Réserve d’eau faible : 250 mL.\n[Notification distante] Réserve d’eau faible : 250 mL.\n")
    endif()
    string(APPEND attendu "Consommation de thé vert : 5 g.\n")
    if(i EQUAL 7)
        string(APPEND attendu "[Écran] Réserve de thé vert faible : 5 g.\n[Notification distante] Réserve de thé vert faible : 5 g.\n")
    endif()
    string(APPEND attendu "Infusion : 120 secondes simulées.\nService : 250 mL.\nVotre thé est prêt.\n")
endforeach()
string(APPEND attendu "> Eau : 0 mL\nThé vert : 0 g\nThé noir : 20 g\nThé oolong : 20 g\n")
string(APPEND attendu "> Notifications à distance désactivées.\n> Ajout d’eau : 500 mL.\n[Écran] Réserve d’eau de nouveau suffisante : 500 mL.\n")
string(APPEND attendu "> Notifications à distance activées.\n> Ajout de thé vert : 10 g.\n[Écran] Réserve de thé vert de nouveau suffisante : 10 g.\n[Notification distante] Réserve de thé vert de nouveau suffisante : 10 g.\n")
string(APPEND attendu "> Eau : 500 mL\nThé vert : 10 g\nThé noir : 20 g\nThé oolong : 20 g\n> Arrêt de PolyInfusion.\n")
verifier(reservesExactes pro [=[selection vert
remplir vert 20
portions 8
infuser
reserves
notifications desactiver
remplir eau 500
notifications activer
remplir vert 10
reserves
q
]=] "${attendu}")

set(attenduPrecision [=[Machine PolyInfusion démarrée : modèle Compact.
> Erreur : quantité de remplissage invalide ou non représentable.
> Erreur : type de thé ou quantité de remplissage invalide.
> Eau : 2000 mL
Thé vert : 20 g
Thé noir : 20 g
Thé oolong : 20 g
> Ajout d’eau : 0,5 mL.
> Ajout de thé oolong : 0,5 g.
> Thé sélectionné : oolong.
]=])
string(APPEND attenduPrecision "> ${portionDebut}${portionFin}> Eau : 1640,5 mL\nThé vert : 20 g\nThé noir : 20 g\nThé oolong : 15 g\n> Arrêt de PolyInfusion.\n")
verifier(precisionReserves compact [=[remplir eau 1e18
remplir oolong 1e18
reserves
remplir eau 0.5
remplir oolong 0.5
selection oolong
infuser
reserves
q
]=] "${attenduPrecision}")

foreach(modele IN ITEMS compact pro)
    if(modele STREQUAL "compact")
        set(nomModele Compact)
        set(chauffageVert 12)
        set(chauffageNoir 15)
        set(eau 300)
        set(the "5,5")
        set(eauRestante 1400)
        set(theRestant "14,5")
    else()
        set(nomModele Pro)
        set(chauffageVert 6)
        set(chauffageNoir "7,5")
        set(eau 250)
        set(the 5)
        set(eauRestante 1500)
        set(theRestant 15)
    endif()
    set(attendu "Machine PolyInfusion démarrée : modèle ${nomModele}.\n")
    foreach(profil IN ITEMS vert noir)
        if(profil STREQUAL "vert")
            set(temperature 80)
            set(chauffage "${chauffageVert}")
            set(duree 120)
        else()
            set(temperature 95)
            set(chauffage "${chauffageNoir}")
            set(duree 180)
        endif()
        string(APPEND attendu "> Thé sélectionné : ${profil}.\n> Préparation d’un thé ${profil}.\n")
        string(APPEND attendu "Chauffage à ${temperature} °C : ${chauffage} secondes simulées.\n")
        string(APPEND attendu "Consommation d’eau : ${eau} mL.\nConsommation de thé ${profil} : ${the} g.\n")
        string(APPEND attendu "Infusion : ${duree} secondes simulées.\nService : 250 mL.\nVotre thé est prêt.\n")
    endforeach()
    string(APPEND attendu "> Eau : ${eauRestante} mL\nThé vert : ${theRestant} g\nThé noir : ${theRestant} g\nThé oolong : 20 g\n> Arrêt de PolyInfusion.\n")
    verifier("profilsDirects-${modele}" "${modele}" [=[selection vert
infuser
selection noir
infuser
reserves
q
]=] "${attendu}")
endforeach()

message(STATUS "Tests d'integration des infusions et reserves reussis.")
