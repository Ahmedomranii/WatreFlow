-- Module Production : tables du scénario Arduino (niveau de la cuve)
-- A exécuter une seule fois avec l'utilisateur wf. Ce script ne supprime rien.

CREATE TABLE CUVE_PARAM (
  ID     NUMBER CONSTRAINT pk_cuve_param PRIMARY KEY,
  SEUIL  NUMBER NOT NULL CONSTRAINT ck_cuve_seuil CHECK (SEUIL BETWEEN 0 AND 100)
);

CREATE TABLE MESURE_CUVE (
  ID_MESURE    NUMBER CONSTRAINT pk_mesure_cuve PRIMARY KEY,
  DATE_MESURE  TIMESTAMP NOT NULL,
  NIVEAU       NUMBER NOT NULL CONSTRAINT ck_mesure_niveau CHECK (NIVEAU BETWEEN 0 AND 100),
  ALERTE       NUMBER(1) NOT NULL
);

-- seuil d'alerte en % (modifiable : UPDATE CUVE_PARAM SET SEUIL = 40 WHERE ID = 1;)
INSERT INTO CUVE_PARAM (ID, SEUIL) VALUES (1, 30);
COMMIT;
