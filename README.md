# DataCenter Sentinel

Application Windows de diagnostic de sécurité pour un data center : un moteur en **C** analyse
les journaux SSH (`auth.log`) et détecte les tentatives de connexion suspectes, des classes **C++**
représentent les équipements, une interface **C++Builder (VCL)** présente les résultats et une base
**MariaDB** conserve les données.

Projet EFM — module *Programmation C avancée et complexité* — ISMAGI, CI 1 — encadrant : Prof. Yassine Aitamar.

**Auteurs :** Boubacar Doucoure · binôme : Abdel Rafik

> Projet en cours de réalisation. Voir « État d'avancement ».

## Règle de détection

Une alerte est levée lorsqu'une même adresse IP cause **au moins 5 échecs « Failed password »
en 300 secondes ou moins** (borne incluse). Une seule alerte par IP.

Implémentation actuelle : on garde les 5 derniers instants d'échec de chaque IP.
Limites connues : IPv4 uniquement, 100 IP au maximum, changement d'année non géré.
Complexité actuelle : O(n × m), avec n lignes et m ≤ 100 IP. Une version triée à deux pointeurs
(O(n + m log m)) est prévue.

## Architecture (3 tiers)

| Couche | Contenu |
|---|---|
| Présentation | Interface C++Builder (VCL) |
| Métier | Moteur C (`log_engine`) et classes C++ (`Equipement`, `Serveur`, `Baie`) |
| Données | MariaDB 10.4 (compatible MySQL), accès FireDAC, requêtes paramétrées |

Le moteur C est indépendant : l'en-tête `log_engine.h` est protégé par `extern "C"` (`#ifdef __cplusplus`)
et `log_engine.c` est compilé séparément.

## Structure du dépôt

```
DataCenter-Sentinel/
├── src/
│   ├── c/                 moteur C : log_engine.c  (detection.c et auth_parser.c prévus)
│   ├── cpp/               main.cpp (programme console de test)
│   │   └── repositories/  accès aux données (prévu)
│   └── ihm-cppbuilder/    projet de l'interface C++Builder
├── include/               log_engine.h, Equipement.h (Serveur et Baie y sont déclarées)
├── database/              schema.sql
├── tests/                 fichiers journaux de test
├── docs/                  documentation, captures d'écran, diagrammes
├── README.md
├── .gitignore
└── LICENSE
```

## État d'avancement

Fait :
- base MariaDB : 5 tables (`Equipement`, `Journal`, `Evenement`, `MesureThermique`, `Incident`) ;
- moteur C de détection, testé à la main sur plusieurs fichiers `auth.log` ;
- classes C++ `Equipement` (abstraite), `Serveur`, `Baie`, testées en console ;
- interface C++Builder reliée au moteur C ;
- interface reliée à MariaDB : insertion paramétrée et lecture testées.

À faire :
- découper le moteur en `log_engine.c`, `detection.c` et `auth_parser.c` ;
- séparer les classes en `Equipement.cpp`, `Serveur.cpp` et `Baie.cpp` ;
- enregistrement des alertes dans la base (`Journal`, `Evenement`, `Incident`) ;
- anti-doublons à l'import (SHA-256) ;
- saisie des températures et détection de surchauffe dans l'interface ;
- liste et statut des incidents, tableau de bord ;
- notions imposées par le sujet : `ctype.h`, `uint64_t` / `PRIu64`, `assert.h` ;
- tests automatisés, rapport (`docs/rapport.pdf`), cahier des charges en PDF ;
- version exécutable dans GitHub Releases, une fois compilée et testée.

## Installation (développement)

### 1. Base de données

1. Installer XAMPP (MariaDB 10.4) et démarrer le service MySQL.
2. Exécuter `database/schema.sql` (MySQL Workbench ou ligne de commande).
   La base `datacenter_sentinel` est créée avec ses 5 tables.

### 2. Moteur C + classes C++ (console)

Visual Studio : créer un projet console C++, ajouter `src/c/log_engine.c` et `src/cpp/main.cpp`,
puis ajouter le dossier `include/` aux répertoires d'inclusion supplémentaires du projet.

Ligne de commande (GCC) :

```
gcc -std=c11 -Iinclude -c src/c/log_engine.c -o log_engine.o
g++ -std=c++14 -Iinclude src/cpp/main.cpp log_engine.o -o sentinel
```

Placer un fichier `auth.log` à côté de l'exécutable (par exemple `tests/auth_alerte.log` renommé) et lancer.
Le programme affiche l'alerte, puis l'état thermique de `SRV-01` et `BAIE-A`.

### 3. Interface C++Builder 13 (Community, cible Win32)

1. Ouvrir `src/ihm-cppbuilder/SentinelIHM.cbproj`.
2. Installer la `libmysql.dll` 32 bits (MySQL Connector/C 6.1 win32) et renseigner son chemin
   dans `FDPhysMySQLDriverLink1.VendorLib`.
3. La connexion utilise `127.0.0.1:3306`, utilisateur `root` sans mot de passe : réglage de
   développement local uniquement.

## Livraison

- Code source : ce dépôt.
- Documentation : dossier `docs/`.
- Script SQL : `database/schema.sql`.
- Exécutable Windows : publication GitHub Releases, une fois compilé et testé.

## Captures d'écran

Interface : analyse de `auth.log` par le moteur C

![Interface : alerte](docs/captures/ihm-alerte.png)

Interface : connexion MariaDB

![Interface : MariaDB](docs/captures/ihm-mariadb.png)

Console : deux adresses IP avec 5 échecs chacune

![Console : deux alertes](docs/captures/console-2ip.png)
