#define _CRT_SECURE_NO_WARNINGS

#include "log_engine.h"
#include <stdio.h>
#include <string.h>

#define MAX_IP 100
#define MAX_TENTATIVES 5
#define FENETRE_SECONDES 300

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
    char mois[4];
    char ip[16];

    char listeIP[MAX_IP][16];
    long long temps[MAX_IP][MAX_TENTATIVES];

    int nombre[MAX_IP] = { 0 };
    int alerte[MAX_IP] = { 0 };

    int total = 0;
    int nbIP = 0;

    FILE* f;

    if (sortie != NULL && taille > 0)
        sortie[0] = '\0';

    f = fopen(nom_fichier, "r");

    if (f == NULL)
        return -1;

    /* Lecture du fichier ligne par ligne */
    while (fgets(ligne, sizeof(ligne), f))
    {
        int jour, heure, minute, seconde;
        int numeroMois = -1;
        int index = -1;
        long long secondes;
        char* position = NULL;
        char* p = ligne;

        static const int joursMois[] = {
            0, 31, 59, 90, 120, 151,
            181, 212, 243, 273, 304, 334
        };

        static const char* nomsMois[] = {
            "Jan", "Feb", "Mar", "Apr", "May", "Jun",
            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
        };

        if (strstr(ligne, "Failed password") == NULL)
            continue;

        /* Lecture de la date et de l'heure */
        if (sscanf(ligne, "%3s %d %d:%d:%d",
            mois, &jour, &heure, &minute, &seconde) != 5)
            continue;

        for (int i = 0; i < 12; i++)
        {
            if (strcmp(mois, nomsMois[i]) == 0)
            {
                numeroMois = i;
                break;
            }
        }

        if (numeroMois == -1)
            continue;

        /* Conversion de la date en secondes */
        secondes =
            ((long long)(joursMois[numeroMois] + jour) * 86400)
            + heure * 3600 + minute * 60 + seconde;

        /* Extraction de l'IP : on prend le DERNIER " from " de la ligne */
        while ((p = strstr(p, " from ")) != NULL)
        {
            position = p;
            p++;
        }

        if (position == NULL)
            continue;

        if (sscanf(position, " from %15s", ip) != 1)
            continue;

        /* Recherche de l'adresse IP dans la liste */
        for (int i = 0; i < nbIP; i++)
        {
            if (strcmp(listeIP[i], ip) == 0)
            {
                index = i;
                break;
            }
        }

        /* Nouvelle adresse IP */
        if (index == -1)
        {
            if (nbIP >= MAX_IP)
                continue;

            index = nbIP;
            strcpy(listeIP[index], ip);
            nbIP++;
        }

        total++;

        /* Garder les 5 dernieres tentatives de cette IP */
        if (nombre[index] < MAX_TENTATIVES)
        {
            temps[index][nombre[index]] = secondes;
            nombre[index]++;
        }
        else
        {
            for (int j = 0; j < MAX_TENTATIVES - 1; j++)
                temps[index][j] = temps[index][j + 1];

            temps[index][MAX_TENTATIVES - 1] = secondes;
        }

        /* Verifier les 5 tentatives dans les 5 minutes */
        if (nombre[index] == MAX_TENTATIVES && alerte[index] == 0)
        {
            long long difference = secondes - temps[index][0];

            if (difference >= 0 && difference <= FENETRE_SECONDES)
            {
                char message[160];

                snprintf(message, sizeof(message),
                    "ALERTE : IP suspecte %s - 5 echecs SSH en moins de 5 minutes.\n",
                    ip);

                ajouter(sortie, taille, message);
                alerte[index] = 1;
            }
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
