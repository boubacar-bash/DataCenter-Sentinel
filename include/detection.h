#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_IP 100
#define MAX_TENTATIVES 5
#define FENETRE_SECONDES 300
#define TAILLE_IP 16 /* IPv4 : "255.255.255.255" + '\0' */

/* Un echec de connexion SSH lu dans auth.log. */
typedef struct
{
    uint64_t instant;       /* secondes depuis le 1er janvier (annee non geree) */
    char ip[TAILLE_IP];
} EchecSSH;

/* ---- auth_parser.c ---- */

/* Analyse une ligne d'auth.log.
   Retourne 1 si c'est un "Failed password" valide (date + IPv4), sinon 0. */
int analyser_ligne_auth(const char* ligne, EchecSSH* echec);

/* ---- detection.c ---- */

typedef struct
{
    char ip[MAX_IP][TAILLE_IP];
    uint64_t temps[MAX_IP][MAX_TENTATIVES]; /* les 5 derniers echecs de chaque IP */
    int nombre[MAX_IP];
    int alerte[MAX_IP];                     /* 1 si l'IP a deja declenche une alerte */
    int nb_ip;
} Detecteur;

#define DETECTION_IGNOREE (-1) /* table pleine : echec non compte */
#define DETECTION_AUCUNE   0
#define DETECTION_ALERTE   1

void detecteur_init(Detecteur* d);

/* Enregistre un echec. Retourne DETECTION_ALERTE la premiere fois que l'IP atteint
   5 echecs en FENETRE_SECONDES secondes ou moins (borne incluse).
   "duree" (peut etre NULL) recoit alors la duree reelle de la fenetre. */
int detecteur_ajouter(Detecteur* d, const EchecSSH* echec, uint64_t* duree);

#ifdef __cplusplus
}
#endif
