# Interface C++Builder (VCL)

Ce dossier doit contenir le projet de l'interface, à copier depuis
`C:\Users\bouba\OneDrive\Documents\Embarcadero\Studio\Projects\` :

- `SentinelIHM.cbproj`
- `SentinelIHM.cpp`
- `Unit1.cpp`, `Unit1.h`, `Unit1.dfm`
- `SentinelIHMPCH1.h`

Le moteur C est celui de `src/c/log_engine.c` et `include/log_engine.h`.

## Composants de la fiche (Form1)

| Composant | Rôle |
|---|---|
| Button1 « Analyser auth.log » | choisit un fichier, appelle le moteur C, affiche le résultat |
| Button2 « Tester MariaDB » | se connecte à la base et compte les équipements |
| Button3 « Ajouter SRV-01 » | insère un équipement de test (requête paramétrée) |
| Memo1 | affichage des résultats |
| OpenDialog1 | choix du fichier journal |
| FDConnection1, FDQuery1, FDGUIxWaitCursor1 | accès FireDAC à MariaDB |
| FDPhysMySQLDriverLink1 | indique la DLL `libmysql.dll` (32 bits) via `VendorLib` |

## Prérequis FireDAC / MariaDB

L'application est compilée en Win32 : FireDAC a besoin d'une `libmysql.dll` **32 bits**
(MySQL Connector/C 6.1, version win32). Elle n'est pas incluse dans ce dépôt.
Le chemin utilisé pendant le développement est `C:\DataCenterLibs\libmysql.dll`
(propriété `VendorLib` de `FDPhysMySQLDriverLink1`).

## Extrait : insertion paramétrée (Button3)

```cpp
FDQuery1->SQL->Text =
    "INSERT INTO Equipement (nom, type, seuil_thermique) "
    "VALUES (:nom, :type, :seuil)";
FDQuery1->ParamByName("nom")->AsString = "SRV-01";
FDQuery1->ParamByName("type")->AsString = "SERVEUR";
FDQuery1->ParamByName("seuil")->AsFloat = 75.0;
FDQuery1->ExecSQL();
```
