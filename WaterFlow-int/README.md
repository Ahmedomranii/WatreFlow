# WaterFlow — Commandes + Personnel + Livraisons (+ connexion par département)

Application Qt 6 / C++17 (qmake) connectée à Oracle XE par ODBC (pilote « Oracle in XE »).

## Modules et liens
- **Personnel** (`EMPLOYE`) : un employé au poste **Livreur** et au statut **Actif** peut faire des livraisons.
- **Commandes** (`COMMANDE`) : une commande non livrée / non annulée peut être livrée.
- **Livraisons** (`LIVRAISON`) : liée au livreur par `ID_EMPLOYE` et à la commande par la table `REGROUPE`.
  Ajouter ou modifier une livraison met à jour la commande (statut + transporteur assigné).

## Base de données
Scripts dans `sql/`, à lancer en UTF-8 (sinon les accents des statuts sont mal enregistrés) :

```bash
cd sql
NLS_LANG=.AL32UTF8 sqlplus wf/azerty@localhost:1521/XE @02_schema.sql        # crée les 8 tables (efface les existantes)
NLS_LANG=.AL32UTF8 sqlplus wf/azerty@localhost:1521/XE @03_donnees_test.sql  # données de test
```

`01_creer_utilisateur.sql` crée un schéma séparé `waterflow` (nécessite le compte SYSTEM) ;
la connexion utilisée par l'application est dans `connection.cpp`.

## Compilation
Ouvrir `Waterflow_clean.pro` dans Qt Creator (Kit Desktop Qt 6 MinGW 64-bit), ou :

```bash
qmake Waterflow_clean.pro && mingw32-make
```

## Comptes, accès par menu et code de vérification
Tout est dans la table **EMPLOYE** (plus de tables `UTILISATEUR` ni `SECURITY_QUESTIONS`) :
`MAIL` (identifiant), `MOT_DE_PASSE` (SHA-256), `QUESTION_SECURITE`, `REPONSE_SECURITE` (SHA-256), `DEPARTEMENT`.

- **Menu selon le département** : Personnel → menu Personnel ; Équipements → Équipements ; Production & stocks → Production & stocks ;
  Commandes → Commandes ; Livraisons → Livraisons. Un employé ne voit que son menu. Le compte `admin` / `admin123`
  (intégré, hors base) voit tout : il sert à créer les premiers employés.
- **Connexion en 2 étapes** : e-mail + mot de passe, puis **code à 6 chiffres envoyé par e-mail** à l'adresse saisie à la
  création de l'employé (valable 10 min, 3 essais, bouton « Renvoyer le code »). L'admin intégré n'a pas de code.
- **Mot de passe oublié** : l'employé répond à sa question de sécurité. Bonne réponse : nouveau mot de passe.
  Mauvaise réponse : « Accès refusé » + e-mail d'alerte envoyé à son adresse.
- **Envoi d'e-mails** : renseigner le compte SMTP dans `smtp_config.h` (Gmail + mot de passe d'application).
  Sans cela, aucun employé ne peut se connecter (le code ne peut pas partir).
- **Base existante** : exécuter une fois `sql/04_migration_employe_securite.sql` (supprime les employés et les 2 anciennes tables).

## Test d'intégration
`tests/test_integration.pro` teste le parcours Personnel → Commande → Livraison sur la base
(crée puis supprime ses propres données).
