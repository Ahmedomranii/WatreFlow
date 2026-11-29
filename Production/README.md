# WaterFlow — Gestion de la production et des stocks (Qt / C++)

Application Qt Widgets qui reproduit l'interface « Production & stocks ».

## Base de données Oracle (ODBC)
1. Exécuter `production.sql` dans SQL Developer (table `PRODUIT`, données de test), avec l'utilisateur `wf`, si la table n'existe pas encore.
2. Dans `connection.cpp`, vérifier le DSN et l'utilisateur (`kDsn`, `kUser`). Le mot de passe se met dans la variable d'environnement `WF_DB_PASSWORD`, jamais dans le code.
3. Lancer l'application : si la connexion Oracle réussit, la barre d'état affiche « Connecté à Oracle ».
   Sinon l'application démarre en **mode hors ligne** (titre « HORS LIGNE », données locales JSON).

Tout le SQL est dans `lot.cpp` (`ajouter`, `modifier`, `supprimer`, `afficher`, `totauxPar`) avec des requêtes préparées.

## Compiler

**Qt Creator (le plus simple)** : ouvrir `CMakeLists.txt` (ou `WaterFlow.pro`), choisir un kit Qt 6 (Qt 5.15 fonctionne aussi), puis Ctrl+R.

**Ligne de commande (CMake)** :
```
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./WaterFlow          # (WaterFlow.exe sous Windows)
```

**qmake** :
```
qmake WaterFlow.pro && make
```

## Fonctionnalités
- Tableau des lots (tri par clic sur l'en-tête, pastilles de statut colorées, stock rouge si < seuil)
- Recherche texte + filtres produit / ligne / statut / période + tri par date, ligne, produit, statut ou stock
- Formulaire « Lot — Modifier » : **Ajouter / Enregistrer / Supprimer** (contrôle de saisie QRegularExpression / QValidator)
- Stock automatique à l'ajout (stock actuel + quantité produite) et alerte de réapprovisionnement sous le seuil
- Statistiques : quantité produite par produit et par ligne (requêtes `GROUP BY` Oracle)
- Bandeau d'alerte automatique si un stock passe sous 10 % du maximum
- Niveaux de stock (barres vert / orange / rouge), graphique de production par jour (dessiné à la main, sans Qt Charts)
- Prévision : moyenne mobile 7 jours + recommandation de production
- Export PDF de la liste affichée (filtrée/triée)
- Persistance : Oracle (mode normal) ou fichier JSON local `lots.json` en mode hors ligne (données de démo au premier lancement)
- Statuts : En cours / Terminé / Contrôlé (cahier des charges)
- Menu latéral : seule la page « Production & stocks » est implémentée, les autres sont des pages vides à compléter

## Où modifier quoi
| Besoin | Fichier |
|---|---|
| Produits, lignes, statuts, stock max, seuils d'alerte | `lot.h`, `lot.cpp` |
| Données de démo | `LotModel::seedDemo()` dans `lotmodel.cpp` |
| Demande des 7 derniers jours / règle de recommandation | `kDemand7d` et `refreshDashboard()` dans `mainwindow.cpp` |
| Couleurs et style | `kStyle` (feuille de style QSS) dans `mainwindow.cpp` |
| Requêtes SQL, table Oracle | `lot.cpp`, `production.sql` |
| DSN / utilisateur Oracle (mot de passe : variable `WF_DB_PASSWORD`) | `connection.cpp` |

## Structure
```
main.cpp            point d'entrée (ouvre la connexion Oracle)
connection.*        Singleton de connexion QODBC (identique à l'atelier)
mainwindow.*        interface complète + logique (CRUD, filtres, PDF, stats, tableau de bord)
lot.*               entité Lot : CRUD Oracle + paramètres métier
lotmodel.*          modèle de table + proxy de filtrage (Oracle ou JSON hors ligne)
production.sql      script Oracle (table PRODUIT, données de test)
barchartwidget.*    histogramme personnalisé
```
