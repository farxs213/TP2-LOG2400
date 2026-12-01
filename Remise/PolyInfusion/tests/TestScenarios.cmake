include("${CMAKE_CURRENT_LIST_DIR}/VerifierScenario.cmake")

verifier(scenario1 compact [=[reserves
infuser
selection vert
infuser
selection noir
infuser
selection oolong
infuser
reserves
selection vert
infuser
reserves
remplir vert 1
reserves
q
]=] [=[Machine PolyInfusion démarrée : modèle Compact.
> Eau : 2000 mL
Thé vert : 20 g
Thé noir : 20 g
Thé oolong : 20 g
> Erreur : aucun thé sélectionné.
> Thé sélectionné : vert.
> Préparation d’un thé vert.
Chauffage à 80 °C : 12 secondes simulées.
Consommation d’eau : 300 mL.
Consommation de thé vert : 5,5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Thé sélectionné : noir.
> Préparation d’un thé noir.
Chauffage à 95 °C : 15 secondes simulées.
Consommation d’eau : 300 mL.
Consommation de thé noir : 5,5 g.
Infusion : 180 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Thé sélectionné : oolong.
> Préparation d’un thé oolong.
Chauffage de l’eau de rinçage à 90 °C : 14 secondes simulées.
Consommation d’eau : 60 mL.
Consommation de thé oolong : 5,5 g.
Rinçage des feuilles.
Évacuation de l’eau de rinçage.
Chauffage de l’eau de préparation à 90 °C : 14 secondes simulées.
Consommation d’eau : 300 mL.
Infusion : 90 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Eau : 1040 mL
Thé vert : 14,5 g
Thé noir : 14,5 g
Thé oolong : 14,5 g
> Thé sélectionné : vert.
> Préparation d’un thé vert.
Chauffage à 80 °C : 12 secondes simulées.
Consommation d’eau : 300 mL.
Consommation de thé vert : 5,5 g.
[Écran] Réserve de thé vert faible : 9 g.
[Notification distante] Réserve de thé vert faible : 9 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Eau : 740 mL
Thé vert : 9 g
Thé noir : 14,5 g
Thé oolong : 14,5 g
> Ajout de thé vert : 1 g.
[Écran] Réserve de thé vert de nouveau suffisante : 10 g.
[Notification distante] Réserve de thé vert de nouveau suffisante : 10 g.
> Eau : 740 mL
Thé vert : 10 g
Thé noir : 14,5 g
Thé oolong : 14,5 g
> Arrêt de PolyInfusion.
]=])

verifier(scenario2 pro [=[selection vert
infuser
infuser
reserves
infuser
infuser
infuser
reserves
selection noir
infuser
infuser
reserves
notifications désactiver
selection oolong
infuser
infuser
reserves
notifications activer
remplir eau 300
remplir vert 10
reserves
q
]=] [=[Machine PolyInfusion démarrée : modèle Pro.
> Thé sélectionné : vert.
> Préparation d’un thé vert.
Chauffage à 80 °C : 6 secondes simulées.
Consommation d’eau : 250 mL.
Consommation de thé vert : 5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Préparation d’un thé vert.
Chauffage à 80 °C : 6 secondes simulées.
Consommation d’eau : 250 mL.
Consommation de thé vert : 5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Eau : 1500 mL
Thé vert : 10 g
Thé noir : 20 g
Thé oolong : 20 g
> Préparation d’un thé vert.
Chauffage à 80 °C : 6 secondes simulées.
Consommation d’eau : 250 mL.
Consommation de thé vert : 5 g.
[Écran] Réserve de thé vert faible : 5 g.
[Notification distante] Réserve de thé vert faible : 5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Préparation d’un thé vert.
Chauffage à 80 °C : 6 secondes simulées.
Consommation d’eau : 250 mL.
Consommation de thé vert : 5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Erreur : réserve de thé vert insuffisante.
Quantité requise : 5 g. Quantité disponible : 0 g.
Aucune consommation effectuée.
> Eau : 1000 mL
Thé vert : 0 g
Thé noir : 20 g
Thé oolong : 20 g
> Thé sélectionné : noir.
> Préparation d’un thé noir.
Chauffage à 95 °C : 7,5 secondes simulées.
Consommation d’eau : 250 mL.
Consommation de thé noir : 5 g.
Infusion : 180 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Préparation d’un thé noir.
Chauffage à 95 °C : 7,5 secondes simulées.
Consommation d’eau : 250 mL.
Consommation de thé noir : 5 g.
Infusion : 180 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Eau : 500 mL
Thé vert : 0 g
Thé noir : 10 g
Thé oolong : 20 g
> Notifications à distance désactivées.
> Thé sélectionné : oolong.
> Préparation d’un thé oolong.
Chauffage de l’eau de rinçage à 90 °C : 7 secondes simulées.
Consommation d’eau : 50 mL.
[Écran] Réserve d’eau faible : 450 mL.
Consommation de thé oolong : 5 g.
Rinçage des feuilles.
Évacuation de l’eau de rinçage.
Chauffage de l’eau de préparation à 90 °C : 7 secondes simulées.
Consommation d’eau : 250 mL.
Infusion : 90 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Erreur : réserve d’eau insuffisante.
Quantité requise : 300 mL. Quantité disponible : 200 mL.
Aucune consommation effectuée.
> Eau : 200 mL
Thé vert : 0 g
Thé noir : 10 g
Thé oolong : 15 g
> Notifications à distance activées.
> Ajout d’eau : 300 mL.
[Écran] Réserve d’eau de nouveau suffisante : 500 mL.
[Notification distante] Réserve d’eau de nouveau suffisante : 500 mL.
> Ajout de thé vert : 10 g.
[Écran] Réserve de thé vert de nouveau suffisante : 10 g.
[Notification distante] Réserve de thé vert de nouveau suffisante : 10 g.
> Eau : 500 mL
Thé vert : 10 g
Thé noir : 10 g
Thé oolong : 15 g
> Arrêt de PolyInfusion.
]=])

verifier(scenario3 compact [=[selection vert
infuser
infuser
infuser
reserves
remplir vert 1.5
reserves
infuser
reserves
q
]=] [=[Machine PolyInfusion démarrée : modèle Compact.
> Thé sélectionné : vert.
> Préparation d’un thé vert.
Chauffage à 80 °C : 12 secondes simulées.
Consommation d’eau : 300 mL.
Consommation de thé vert : 5,5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Préparation d’un thé vert.
Chauffage à 80 °C : 12 secondes simulées.
Consommation d’eau : 300 mL.
Consommation de thé vert : 5,5 g.
[Écran] Réserve de thé vert faible : 9 g.
[Notification distante] Réserve de thé vert faible : 9 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Préparation d’un thé vert.
Chauffage à 80 °C : 12 secondes simulées.
Consommation d’eau : 300 mL.
Consommation de thé vert : 5,5 g.
Infusion : 120 secondes simulées.
Service : 250 mL.
Votre thé est prêt.
> Eau : 1100 mL
Thé vert : 3,5 g
Thé noir : 20 g
Thé oolong : 20 g
> Ajout de thé vert : 1,5 g.
> Eau : 1100 mL
Thé vert : 5 g
Thé noir : 20 g
Thé oolong : 20 g
> Erreur : réserve de thé vert insuffisante.
Quantité requise : 5,5 g. Quantité disponible : 5 g.
Aucune consommation effectuée.
> Eau : 1100 mL
Thé vert : 5 g
Thé noir : 20 g
Thé oolong : 20 g
> Arrêt de PolyInfusion.
]=])

verifier(scenario4 pro [=[configuration
undo
redo
selection vert
portions 2
undo
configuration
undo
configuration
infuser
redo
configuration
redo
configuration
undo
portions 0
redo
configuration
undo
selection noir
redo
configuration
q
]=] [=[Machine PolyInfusion démarrée : modèle Pro.
> Thé sélectionné : aucun.
Nombre de portions : 1.
> Erreur : aucune opération à annuler.
> Erreur : aucune opération à rétablir.
> Thé sélectionné : vert.
> Nombre de portions : 2.
> Opération annulée.
> Thé sélectionné : vert.
Nombre de portions : 1.
> Opération annulée.
> Thé sélectionné : aucun.
Nombre de portions : 1.
> Erreur : aucun thé sélectionné.
> Opération rétablie.
> Thé sélectionné : vert.
Nombre de portions : 1.
> Opération rétablie.
> Thé sélectionné : vert.
Nombre de portions : 2.
> Opération annulée.
> Erreur : le nombre de portions doit être un entier strictement positif.
> Opération rétablie.
> Thé sélectionné : vert.
Nombre de portions : 2.
> Opération annulée.
> Thé sélectionné : noir.
> Erreur : aucune opération à rétablir.
> Thé sélectionné : noir.
Nombre de portions : 1.
> Arrêt de PolyInfusion.
]=])

verifier(scenario5 pro [=[selection vert
portions 3
apercu matin
configuration
routine matin
configuration
undo
configuration
redo
configuration
routine matin
undo
configuration
undo
configuration
redo
configuration
redo
configuration
reserves
q
]=] [=[Machine PolyInfusion démarrée : modèle Pro.
> Thé sélectionné : vert.
> Nombre de portions : 3.
> 1. Sélectionner le thé noir.
2. Régler le nombre de portions à 2.
3. Sélectionner le thé oolong.
> Thé sélectionné : vert.
Nombre de portions : 3.
> Thé sélectionné : noir.
Nombre de portions : 2.
Thé sélectionné : oolong.
Routine appliquée : matin.
> Thé sélectionné : oolong.
Nombre de portions : 2.
> Opération annulée.
> Thé sélectionné : vert.
Nombre de portions : 3.
> Opération rétablie.
> Thé sélectionné : oolong.
Nombre de portions : 2.
> Thé sélectionné : noir.
Nombre de portions : 2.
Thé sélectionné : oolong.
Routine appliquée : matin.
> Opération annulée.
> Thé sélectionné : oolong.
Nombre de portions : 2.
> Opération annulée.
> Thé sélectionné : vert.
Nombre de portions : 3.
> Opération rétablie.
> Thé sélectionné : oolong.
Nombre de portions : 2.
> Opération rétablie.
> Thé sélectionné : oolong.
Nombre de portions : 2.
> Eau : 2000 mL
Thé vert : 20 g
Thé noir : 20 g
Thé oolong : 20 g
> Arrêt de PolyInfusion.
]=])
