#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Version console : affiche les alertes avec printf.
   Retourne le nombre d'echecs analyses, ou -1 si le fichier est illisible. */
int analyser_fichier_logs(const char* nom_fichier);

/* Version interface : ecrit les alertes dans le tableau "sortie"
   (texte termine par \0, de taille "taille" au maximum).
   Retourne le nombre d'echecs analyses, ou -1 si le fichier est illisible. */
int analyser_fichier_logs_texte(const char* nom_fichier, char* sortie, size_t taille);

#ifdef __cplusplus
}
#endif
