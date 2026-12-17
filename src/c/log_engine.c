#define _CRT_SECURE_NO_WARNINGS

#include "log_engine.h"
#include "detection.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

/* Ajoute du texte a la fin de "sortie" sans jamais depasser "taille". */
static void ajouter(char* sortie, size_t taille, const char* texte)
{
    size_t longueur;

    if (sortie == NULL || taille == 0)
        return;

    longueur = strlen(sortie);

    if (longueur + 1 >= taille)
        return;

    strncat(sortie, texte, taille - longueur - 1);
}

int analyser_fichier_logs_texte(const char* nom_fichier, char* sortie, size_t taille)
{
    char ligne[1024];
    int total = 0;
    FILE* f;
    Detecteur detecteur;
    EchecSSH echec;

    if (sortie != NULL && taille > 0)
        sortie[0] = '\0';

    f = fopen(nom_fichier, "r");

    if (f == NULL)
        return -1;

    detecteur_init(&detecteur);

    while (fgets(ligne, sizeof(ligne), f))
    {
        uint64_t duree = 0;
        int resultat;

        if (!analyser_ligne_auth(ligne, &echec))
            continue;

        resultat = detecteur_ajouter(&detecteur, &echec, &duree);

        if (resultat == DETECTION_IGNOREE)
            continue;

        total++;

        if (resultat == DETECTION_ALERTE)
        {
            char message[200];

            snprintf(message, sizeof(message),
                "ALERTE : IP suspecte %s - 5 echecs SSH en moins de 5 minutes (duree : %" PRIu64 " s).\n",
                echec.ip, duree);

            ajouter(sortie, taille, message);
        }
    }

    fclose(f);

    return total;
}

int analyser_fichier_logs(const char* nom_fichier)
{
    char sortie[16384];
    int total = analyser_fichier_logs_texte(nom_fichier, sortie, sizeof(sortie));

    if (total < 0)
    {
        perror("Impossible d'ouvrir le fichier");
        return -1;
    }

    printf("%s", sortie);

    return total;
}
