#define _CRT_SECURE_NO_WARNINGS

#include "detection.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static const char* const NOMS_MOIS[12] = {
    "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

/* Jours ecoules avant le 1er de chaque mois (annee non bissextile). */
static const int JOURS_AVANT_MOIS[12] = {
    0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
};

/* Vrai si le texte est une adresse IPv4 : 4 nombres de 1 a 3 chiffres separes par des points. */
static int est_ipv4(const char* texte)
{
    int points = 0;
    int chiffres = 0;

    for (const char* c = texte; *c != '\0'; c++)
    {
        if (isdigit((unsigned char)*c))
        {
            chiffres++;
            if (chiffres > 3)
                return 0;
        }
        else if (*c == '.' && chiffres > 0)
        {
            points++;
            chiffres = 0;
        }
        else
        {
            return 0;
        }
    }

    return points == 3 && chiffres > 0;
}

/* Retourne le numero du mois (0 a 11) ou -1 si le nom est inconnu. */
static int numero_mois(const char* nom)
{
    for (int i = 0; i < 3; i++)
    {
        if (!isalpha((unsigned char)nom[i]))
            return -1;
    }

    for (int i = 0; i < 12; i++)
    {
        if (strcmp(nom, NOMS_MOIS[i]) == 0)
            return i;
    }

    return -1;
}

int analyser_ligne_auth(const char* ligne, EchecSSH* echec)
{
    char mois[4];
    char ip[TAILLE_IP];
    int jour, heure, minute, seconde, m;
    const char* position = NULL;
    const char* p;

    if (ligne == NULL || echec == NULL)
        return 0;

    if (strstr(ligne, "Failed password") == NULL)
        return 0;

    if (sscanf(ligne, "%3s %d %d:%d:%d", mois, &jour, &heure, &minute, &seconde) != 5)
        return 0;

    m = numero_mois(mois);

    if (m < 0 || jour < 1 || jour > 31 || heure < 0 || heure > 23
        || minute < 0 || minute > 59 || seconde < 0 || seconde > 60)
        return 0;

    /* L'IP suit le DERNIER " from " de la ligne (le nom d'utilisateur peut contenir " from "). */
    p = ligne;
    while ((p = strstr(p, " from ")) != NULL)
    {
        position = p;
        p++;
    }

    if (position == NULL)
        return 0;

    if (sscanf(position, " from %15s", ip) != 1 || !est_ipv4(ip))
        return 0;

    echec->instant = (uint64_t)(JOURS_AVANT_MOIS[m] + jour) * 86400u
        + (uint64_t)heure * 3600u + (uint64_t)minute * 60u + (uint64_t)seconde;

    strcpy(echec->ip, ip);

    return 1;
}
