-- 04) MIGRATION : tout dans EMPLOYE (plus de tables UTILISATEUR / SECURITY_QUESTIONS)
--
-- A exécuter UNE FOIS sur la base existante, avec le MEME compte que l'application (schéma wf, cf. connection.cpp) :
--   set NLS_LANG=.AL32UTF8
--   sqlplus wf/azerty@localhost:1521/XE @04_migration_employe_securite.sql
--
-- Ce script :
--   1. SUPPRIME les tables UTILISATEUR et SECURITY_QUESTIONS
--   2. SUPPRIME TOUS LES EMPLOYES (et les lignes qui les référencent : REGROUPE, LIVRAISON, MANT)
--   3. AJOUTE à EMPLOYE : mot de passe, question de sécurité, réponse (+ e-mail obligatoire et unique)
-- Ensuite : connexion avec  admin / admin123  puis création des employés dans le module Personnel
-- (le DEPARTEMENT choisi fixe le menu accessible ; l'e-mail reçoit le code de vérification).

-- 1) Supprimer d'abord les deux tables (elles peuvent référencer EMPLOYE par clé étrangère)
BEGIN
  FOR t IN (SELECT table_name FROM user_tables
             WHERE table_name IN ('UTILISATEUR', 'UTILISATEURS',
                                  'SECURITY_QUESTION', 'SECURITY_QUESTIONS',
                                  'SECURITYQUESTION', 'QUESTION_SECURITE')) LOOP
    EXECUTE IMMEDIATE 'DROP TABLE ' || t.table_name || ' CASCADE CONSTRAINTS PURGE';
  END LOOP;
END;
/

-- 2) Vider les données qui dépendent des employés (clés étrangères sans CASCADE vers EMPLOYE)
DELETE FROM REGROUPE;
DELETE FROM LIVRAISON;
DELETE FROM MANT;
DELETE FROM EMPLOYE;
COMMIT;

-- 3) Nouvelles colonnes de EMPLOYE (la table est vide : NOT NULL accepté tout de suite)
DECLARE
  PROCEDURE ajouter_colonne(p_nom VARCHAR2, p_type VARCHAR2) IS
    n NUMBER;
  BEGIN
    SELECT COUNT(*) INTO n FROM user_tab_columns WHERE table_name = 'EMPLOYE' AND column_name = p_nom;
    IF n = 0 THEN
      EXECUTE IMMEDIATE 'ALTER TABLE EMPLOYE ADD (' || p_nom || ' ' || p_type || ' NOT NULL)';
    END IF;
  END;
BEGIN
  ajouter_colonne('MOT_DE_PASSE',      'VARCHAR2(64)');    -- SHA-256 du mot de passe
  ajouter_colonne('QUESTION_SECURITE', 'VARCHAR2(200)');
  ajouter_colonne('REPONSE_SECURITE',  'VARCHAR2(64)');    -- SHA-256 de la réponse

  -- l'e-mail devient obligatoire (identifiant + adresse du code de vérification) et unique
  BEGIN
    EXECUTE IMMEDIATE 'ALTER TABLE EMPLOYE MODIFY (MAIL NOT NULL)';
  EXCEPTION
    WHEN OTHERS THEN
      IF SQLCODE NOT IN (-1442) THEN RAISE; END IF;      -- ORA-01442 : déjà NOT NULL
  END;
END;
/

DECLARE n NUMBER;
BEGIN
  SELECT COUNT(*) INTO n FROM user_constraints WHERE table_name = 'EMPLOYE' AND constraint_name = 'UQ_EMPLOYE_MAIL';
  IF n = 0 THEN EXECUTE IMMEDIATE 'ALTER TABLE EMPLOYE ADD CONSTRAINT uq_employe_mail UNIQUE (MAIL)'; END IF;
END;
/

COMMIT;
exit
