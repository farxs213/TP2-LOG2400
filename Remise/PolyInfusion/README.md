# PolyInfusion — TP2 LOG2400

Application console C++17 simulant les machines compact et pro et les profils de thé vert, noir et oolong.

## Conception

- Fabrique abstraite : `FabriqueMachine` crée les trois composants compatibles du modèle choisi.
- Stratégie : `ProfilInfusion` définit les opérations de préparation; `MachinePolyInfusion` sélectionne un profil concret.
- Commande : les changements de sélection et de portions sont des objets réversibles. `HistoriqueCommandes` possède deux piles de commandes et ne dépend d'aucune commande concrète.
- Composite : `CommandeComposite` possède une collection ordonnée de commandes, éventuellement composites. L'exécution et le rétablissement suivent l'ordre des enfants; l'annulation suit l'ordre inverse. L'historique enregistre le composite comme une seule commande.
- Routines : `CatalogueRoutines` construit les trois arbres au lancement, sans exécution. `cloner()` recrée chaque arbre et ses commandes, sans copier les états d'annulation. `matin` réutilise le composite `duo` comme enfant.
- Itérateur : `IterateurRoutine` parcourt les feuilles d'une routine en profondeur, dans l'ordre d'exécution, avec sa propre pile. La console ne connaît pas les enfants et ne peut pas les modifier. L'aperçu lit les descriptions sans exécuter les commandes.
- Observateur : `Reserves` informe les destinataires inscrits lors du franchissement d'un seuil. Les notifications à distance sont désactivables sans affecter l'écran.

La préparation est refusée avant toute consommation si les ressources requises (rinçage et pertes compris) sont insuffisantes. Les durées sont simulées, sans attente réelle. Les réserves initiales sont de 2000 mL et 20 g par thé; les seuils sont de 500 mL et 10 g.

## Compiler et exécuter

Prérequis : CMake 3.15+, compilateur C++17 et terminal UTF-8. Depuis le dossier `PolyInfusion` :

Windows (Visual Studio) :

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\PolyInfusion.exe compact
```

Linux/macOS (ou générateur à configuration unique) :

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/PolyInfusion compact
```

Remplacer `compact` par `pro` pour le second modèle. Avec Ninja ou MinGW sous Windows, l'exécutable se trouve généralement dans `build`.

## Utilisation

- `selection vert|noir|oolong` : choisir le thé.
- `portions <nombre>` : régler le nombre de portions (entier strictement positif, 1 au démarrage).
- `configuration` : afficher le thé sélectionné et le nombre de portions.
- `routine solo|duo|matin` : appliquer une routine prédéfinie en une seule opération réversible.
- `apercu solo|duo|matin` : afficher les changements élémentaires dans l'ordre, sans modifier la configuration ni l'historique.
- `undo` : annuler la dernière modification réversible.
- `redo` : rétablir la dernière modification annulée. Une nouvelle modification réussie efface la pile redo.
- `infuser` : préparer successivement les portions configurées, après vérification des réserves nécessaires à l’ensemble.
- `reserves` : afficher les quantités disponibles.
- `remplir eau 500` ou `remplir vert 1.5` : remplir une réserve (quantités strictement positives, finies et représentables; point décimal en entrée, virgule en sortie).
- `notifications activer|désactiver` : gérer les alertes distantes (`desactiver` est aussi accepté).
- `h` : aide; `q` : quitter.

## Organisation

`include/` et `src/` contiennent la machine, les profils (`Profils/`), les composants et réserves (`materiel/`) et la console (`console/`). `include/util/Quantites.h` regroupe les fonctions numériques et de présentation communes.

Les observateurs sont non possédés par `Reserves`; ils doivent rester vivants tant qu'ils sont inscrits. La machine possède ses composants et ses deux observateurs. La copie et le déplacement de la machine et des réserves sont interdits pour éviter les références invalides.
