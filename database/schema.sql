-- DataCenter Sentinel - MariaDB 10.4 (XAMPP) ou MySQL 8.0.16+ (contraintes CHECK)
CREATE DATABASE IF NOT EXISTS datacenter_sentinel CHARACTER SET utf8mb4;
USE datacenter_sentinel;

CREATE TABLE Equipement (
  id INT AUTO_INCREMENT PRIMARY KEY,
  nom VARCHAR(100) NOT NULL,
  type VARCHAR(10) NOT NULL CHECK (type IN ('SERVEUR','BAIE')),
  seuil_thermique DECIMAL(5,2) NULL
) ENGINE=InnoDB;

CREATE TABLE Journal (
  id INT AUTO_INCREMENT PRIMARY KEY,
  nom_fichier VARCHAR(255) NOT NULL,
  sha256 CHAR(64) NOT NULL UNIQUE,
  fuseau VARCHAR(50) NOT NULL,
  date_import DATETIME NOT NULL DEFAULT (UTC_TIMESTAMP()),
  equipement_id INT NULL,
  FOREIGN KEY (equipement_id) REFERENCES Equipement(id)
) ENGINE=InnoDB;

CREATE TABLE Evenement (
  id BIGINT AUTO_INCREMENT PRIMARY KEY,
  journal_id INT NOT NULL,
  date_utc DATETIME NOT NULL,
  adresse_ip VARCHAR(45) NOT NULL,
  type_evenement VARCHAR(50) NOT NULL,
  resultat VARCHAR(10) NOT NULL CHECK (resultat IN ('SUCCES','ECHEC')),
  FOREIGN KEY (journal_id) REFERENCES Journal(id),
  INDEX idx_ip_date (adresse_ip, date_utc)
) ENGINE=InnoDB;

CREATE TABLE MesureThermique (
  id BIGINT AUTO_INCREMENT PRIMARY KEY,
  equipement_id INT NOT NULL,
  temperature DECIMAL(5,2) NOT NULL,
  date_utc DATETIME NOT NULL,
  FOREIGN KEY (equipement_id) REFERENCES Equipement(id),
  INDEX idx_date (date_utc)
) ENGINE=InnoDB;

CREATE TABLE Incident (
  id BIGINT AUTO_INCREMENT PRIMARY KEY,
  evenement_id BIGINT NULL,
  mesure_id BIGINT NULL,
  gravite VARCHAR(10) NOT NULL CHECK (gravite IN ('FAIBLE','MOYENNE','ELEVEE','CRITIQUE')),
  statut VARCHAR(10) NOT NULL DEFAULT 'NOUVEAU' CHECK (statut IN ('NOUVEAU','EN_COURS','RESOLU')),
  date_creation DATETIME NOT NULL DEFAULT (UTC_TIMESTAMP()),
  FOREIGN KEY (evenement_id) REFERENCES Evenement(id),
  FOREIGN KEY (mesure_id) REFERENCES MesureThermique(id),
  CONSTRAINT source_unique CHECK ((evenement_id IS NULL) <> (mesure_id IS NULL))
) ENGINE=InnoDB;

SHOW TABLES;
