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

Le moteur C est indépendant et découpé en trois fichiers compilés séparément :

| Fichier | Rôle |
|---|---|
| `src/c/auth_parser.c` | lit une ligne d'`auth.log` (date, adresse IPv4), validation avec `ctype.h` |
| `src/c/detection.c` | fenêtre glissante par IP, une alerte par IP, invariants vérifiés avec `assert.h` |
| `src/c/log_engine.c` | lecture du fichier et API publique (`analyser_fichier_logs`, `analyser_fichier_logs_texte`) |

Les instants sont des `uint64_t` et la durée de la fenêtre est affichée avec `PRIu64`.
Les en-têtes `log_engine.h` et `detection.h` sont protégés par `extern "C"` (`#ifdef __cplusplus`).

## Structure du dépôt

```
DataCenter-Sentinel/
├── src/
│   ├── c/                 moteur C : log_engine.c, detection.c, auth_parser.c
│   ├── cpp/               main.cpp (console de test), Equipement.cpp, Serveur.cpp, Baie.cpp
│   │   └── repositories/  accès aux données (prévu)
│   └── ihm-cppbuilder/    projet de l'interface C++Builder
├── include/               log_engine.h, detection.h, Equipement.h (Serveur et Baie y sont déclarées)
├── database/              schema.sql
├── tests/                 test_detection.c (assert.h), auth_alerte.log
├── docs/                  documentation, captures d'écran, diagrammes
├── README.md
├── .gitignore
└── LICENSE
```

## État d'avancement

Fait :
- base MariaDB : 5 tables (`Equipement`, `Journal`, `Evenement`, `MesureThermique`, `Incident`) ;
- moteur C de détection découpé en `log_engine.c`, `detection.c` et `auth_parser.c` ;
- notions imposées : `ctype.h` (analyse des lignes), `uint64_t` / `PRIu64` (instants et durée), `assert.h` (invariants et tests) ;
- tests automatiques du moteur (`tests/test_detection.c`, 9 tests), en plus des essais à la main ;
- classes C++ `Equipement` (abstraite), `Serveur`, `Baie`, séparées en `.cpp` et testées en console ;
- interface C++Builder reliée au moteur C ;
- interface reliée à MariaDB : insertion paramétrée et lecture testées.

À faire :
- enregistrement des alertes dans la base (`Journal`, `Evenement`, `Incident`) ;
- anti-doublons à l'import (SHA-256) ;
- saisie des températures et détection de surchauffe dans l'interface ;
- liste et statut des incidents, tableau de bord ;
- rapport (`docs/rapport.pdf`), cahier des charges en PDF, diagrammes ;
- version exécutable dans GitHub Releases, une fois compilée et testée.

## Installation (développement)

### 1. Base de données

1. Installer XAMPP (MariaDB 10.4) et démarrer le service MySQL.
2. Exécuter `database/schema.sql` (MySQL Workbench ou ligne de commande).
   La base `datacenter_sentinel` est créée avec ses 5 tables.

### 2. Moteur C + classes C++ (console)

Visual Studio : créer un projet console C++, ajouter `src/c/log_engine.c`, `src/c/detection.c`,
`src/c/auth_parser.c`, `src/cpp/main.cpp`, `src/cpp/Equipement.cpp`, `src/cpp/Serveur.cpp` et
`src/cpp/Baie.cpp`, puis ajouter le dossier `include/` aux répertoires d'inclusion supplémentaires du projet.

Ligne de commande (GCC) :

```
gcc -std=c11 -Iinclude -c src/c/log_engine.c src/c/detection.c src/c/auth_parser.c
g++ -std=c++14 -Iinclude src/cpp/main.cpp src/cpp/Equipement.cpp src/cpp/Serveur.cpp src/cpp/Baie.cpp log_engine.o detection.o auth_parser.o -o sentinel
```

Placer un fichier `auth.log` à côté de l'exécutable (par exemple `tests/auth_alerte.log` renommé) et lancer.
Le programme affiche l'alerte, puis l'état thermique de `SRV-01` et `BAIE-A`.

Tests automatiques du moteur :

```
gcc -std=c11 -Wall -Wextra -Iinclude tests/test_detection.c src/c/detection.c src/c/auth_parser.c -o test_detection
./test_detection
```

### 3. Interface C++Builder 13 (Community, cible Win32)

1. Ouvrir `src/ihm-cppbuilder/SentinelIHM.cbproj`.
2. Ajouter au projet `log_engine.c`, `detection.c` et `auth_parser.c` (dossier `src/c/`) et le dossier `include/`
   aux chemins d'inclusion.
3. Installer la `libmysql.dll` 32 bits (MySQL Connector/C 6.1 win32) et renseigner son chemin
   dans `FDPhysMySQLDriverLink1.VendorLib`.
4. La connexion utilise `127.0.0.1:3306`, utilisateur `root` sans mot de passe : réglage de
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
