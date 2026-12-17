#define _CRT_SECURE_NO_WARNINGS

#include "detection.h"

#include <assert.h>
#include <string.h>

void detecteur_init(Detecteur* d)
{
    assert(d != NULL);
    memset(d, 0, sizeof(*d));
}

/* Retourne l'indice de l'IP dans le detecteur, ou -1 si elle est inconnue. */
static int chercher_ip(const Detecteur* d, const char* ip)
{
    for (int i = 0; i < d->nb_ip; i++)
    {
        if (strcmp(d->ip[i], ip) == 0)
            return i;
    }

    return -1;
}

int detecteur_ajouter(Detecteur* d, const EchecSSH* echec, uint64_t* duree)
{
    int index;

    assert(d != NULL);
    assert(echec != NULL);
    assert(d->nb_ip >= 0 && d->nb_ip <= MAX_IP);

    index = chercher_ip(d, echec->ip);

    if (index == -1)
    {
        if (d->nb_ip >= MAX_IP)
            return DETECTION_IGNOREE;

        index = d->nb_ip++;
        strcpy(d->ip[index], echec->ip);
    }

    assert(index >= 0 && index < MAX_IP);
    assert(d->nombre[index] >= 0 && d->nombre[index] <= MAX_TENTATIVES);

    /* On garde les 5 derniers echecs de cette IP. */
    if (d->nombre[index] < MAX_TENTATIVES)
    {
        d->temps[index][d->nombre[index]++] = echec->instant;
    }
    else
    {
        for (int j = 0; j < MAX_TENTATIVES - 1; j++)
            d->temps[index][j] = d->temps[index][j + 1];

        d->temps[index][MAX_TENTATIVES - 1] = echec->instant;
    }

    /* 5 echecs dans la fenetre : alerte, une seule par IP. */
    if (d->nombre[index] == MAX_TENTATIVES && d->alerte[index] == 0
        && echec->instant >= d->temps[index][0])
    {
        uint64_t ecart = echec->instant - d->temps[index][0];

        if (ecart <= FENETRE_SECONDES)
        {
            d->alerte[index] = 1;

            if (duree != NULL)
                *duree = ecart;

            return DETECTION_ALERTE;
        }
    }

    return DETECTION_AUCUNE;
}
