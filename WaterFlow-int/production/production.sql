-- ============================================================================
--  WaterFlow -- Module 3 : Gestion de la production et des stocks
--  Table PRODUIT : même définition que sql/02_schema.sql de l'équipe.
--  A exécuter avec l'utilisateur de connection.cpp (wf), seulement si la table
--  n'existe pas encore. Ce script ne supprime rien.
--  Exécuter tout le script : bouton "Run Script" (F5), pas "Run Statement".
-- ============================================================================

-- 1) Table PRODUIT
CREATE TABLE PRODUIT (
  ID_PRODUIT             NUMBER        CONSTRAINT pk_produit PRIMARY KEY,
  DATE_HEURE_PRODUCTION  DATE,
  LIGNE_PRODUCTION       VARCHAR2(100),
  PRODUIT                VARCHAR2(100) NOT NULL,
  QUANTITE_PRODUITE      NUMBER,
  QUANTITE_STOCK         NUMBER        DEFAULT 0,
  SEUIL_ALERTE_STOCK     NUMBER        DEFAULT 0,
  OPERATEUR_RESPONSABLE  VARCHAR2(100),
  STATUT                 VARCHAR2(30)
);
-- Le numéro d'un nouveau lot est calculé par l'application : MAX(ID_PRODUIT) + 1

-- 2) Données de test (dates relatives à aujourd'hui, pour alimenter le graphique)
INSERT INTO PRODUIT VALUES (575, TRUNC(SYSDATE) - 4 + (7*60+30)/1440, 'Ligne 1', 'Eau plate 0,5 L',   42000, 15000, 4000, 'Ben Salah Amine', 'Contrôlé');
INSERT INTO PRODUIT VALUES (576, TRUNC(SYSDATE) - 3 + (8*60)/1440,    'Ligne 2', 'Eau plate 1,5 L',   38000,  5000, 3000, 'Trabelsi Sami',    'Contrôlé');
INSERT INTO PRODUIT VALUES (577, TRUNC(SYSDATE) - 2 + (7*60+45)/1440, 'Ligne 1', 'Eau plate 0,5 L',   51000, 16000, 4000, 'Ben Salah Amine', 'Terminé');
INSERT INTO PRODUIT VALUES (578, TRUNC(SYSDATE) - 1 + (9*60+15)/1440, 'Ligne 3', 'Eau gazeuse 0,5 L', 47000,  5200, 1200, 'Gharbi Nour',     'Terminé');
INSERT INTO PRODUIT VALUES (587, TRUNC(SYSDATE) + (6*60+10)/1440,     'Ligne 1', 'Eau plate 0,5 L',   24000, 18400, 4000, 'Trabelsi Sami',    'Terminé');
INSERT INTO PRODUIT VALUES (588, TRUNC(SYSDATE) + (8*60+40)/1440,     'Ligne 2', 'Eau plate 1,5 L',   12500,  6200, 3000, 'Trabelsi Sami',    'Terminé');
INSERT INTO PRODUIT VALUES (589, TRUNC(SYSDATE) + (10*60+15)/1440,    'Ligne 3', 'Eau gazeuse 0,5 L',  6000,   900, 1200, 'Ben Salah Amine', 'En cours');
INSERT INTO PRODUIT VALUES (590, TRUNC(SYSDATE) + (11*60+30)/1440,    'Ligne 1', 'Eau plate 0,5 L',   18000, 18400, 4000, 'Gharbi Nour',     'Terminé');
INSERT INTO PRODUIT VALUES (591, TRUNC(SYSDATE) + (13*60)/1440,       'Ligne 4', 'Bonbonne 19 L',      1500,  2100,  500, 'Gharbi Nour',     'Terminé');
COMMIT;

-- 3) Vérification
SELECT COUNT(*) AS NB_LOTS FROM PRODUIT;

-- Toutes les requêtes de l'application sont dans lot.cpp (requêtes préparées).
