/* Tests automatiques du moteur C (assert.h).
   Compilation : gcc -std=c11 -Wall -Wextra -Iinclude tests/test_detection.c src/c/detection.c src/c/auth_parser.c -o test_detection
   Execution   : ./test_detection */

#include "detection.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Envoie n echecs d'une IP, espaces de "pas" secondes, a partir de "debut".
   Retourne le nombre d'alertes declenchees. */
static int envoyer(Detecteur* d, const char* ip, uint64_t debut, int n, uint64_t pas)
{
    int alertes = 0;

    for (int i = 0; i < n; i++)
    {
        EchecSSH e;
        e.instant = debut + (uint64_t)i * pas;
        strcpy(e.ip, ip);

        if (detecteur_ajouter(d, &e, NULL) == DETECTION_ALERTE)
            alertes++;
    }

    return alertes;
}

static void test_cinq_echecs_en_moins_de_cinq_minutes(void)
{
    Detecteur d;
    detecteur_init(&d);
    assert(envoyer(&d, "192.168.1.10", 1000, 5, 60) == 1);
}

static void test_cinq_echecs_sur_exactement_300_secondes(void)
{
    Detecteur d;
    detecteur_init(&d);
    assert(envoyer(&d, "192.168.1.10", 1000, 5, 75) == 1); /* 4 x 75 = 300 */
}

static void test_cinq_echecs_etales_sur_plus_de_cinq_minutes(void)
{
    Detecteur d;
    detecteur_init(&d);
    assert(envoyer(&d, "192.168.1.10", 1000, 5, 76) == 0); /* 4 x 76 = 304 */
}

static void test_quatre_echecs_seulement(void)
{
    Detecteur d;
    detecteur_init(&d);
    assert(envoyer(&d, "192.168.1.10", 1000, 4, 10) == 0);
}

static void test_deux_ip_avec_cinq_echecs_chacune(void)
{
    Detecteur d;
    detecteur_init(&d);
    assert(envoyer(&d, "192.168.1.10", 1000, 5, 10) == 1);
    assert(envoyer(&d, "192.168.1.20", 2000, 5, 10) == 1);
}

static void test_une_seule_alerte_par_ip(void)
{
    Detecteur d;
    detecteur_init(&d);
    assert(envoyer(&d, "10.0.0.1", 1000, 12, 5) == 1);
}

static void test_table_pleine(void)
{
    Detecteur d;
    EchecSSH e;
    detecteur_init(&d);

    for (int i = 0; i < MAX_IP; i++)
    {
        sprintf(e.ip, "10.0.%d.%d", i / 100, i % 100);
        e.instant = 1000;
        assert(detecteur_ajouter(&d, &e, NULL) == DETECTION_AUCUNE);
    }

    strcpy(e.ip, "172.16.0.1");
    assert(detecteur_ajouter(&d, &e, NULL) == DETECTION_IGNOREE);
}

static void test_analyse_ligne_valide(void)
{
    EchecSSH e;
    const char* ligne =
        "Dec 16 19:30:01 srv sshd[1]: Failed password for root from 192.168.1.10 port 5001 ssh2\n";

    assert(analyser_ligne_auth(ligne, &e) == 1);
    assert(strcmp(e.ip, "192.168.1.10") == 0);
    assert(e.instant == (uint64_t)(334 + 16) * 86400u + 19 * 3600u + 30 * 60u + 1u);
}

static void test_analyse_lignes_invalides(void)
{
    EchecSSH e;

    /* pas un echec */
    assert(analyser_ligne_auth("Dec 16 19:30:01 srv sshd[1]: Accepted password for root from 192.168.1.10 port 22 ssh2\n", &e) == 0);
    /* mois inconnu */
    assert(analyser_ligne_auth("Xyz 16 19:30:01 srv sshd[1]: Failed password for root from 192.168.1.10 port 22 ssh2\n", &e) == 0);
    /* adresse non IPv4 */
    assert(analyser_ligne_auth("Dec 16 19:30:01 srv sshd[1]: Failed password for root from ::1 port 22 ssh2\n", &e) == 0);
    assert(analyser_ligne_auth("Dec 16 19:30:01 srv sshd[1]: Failed password for root from 1.2.3 port 22 ssh2\n", &e) == 0);
    /* heure impossible */
    assert(analyser_ligne_auth("Dec 16 25:30:01 srv sshd[1]: Failed password for root from 1.2.3.4 port 22 ssh2\n", &e) == 0);
    /* pas de " from " */
    assert(analyser_ligne_auth("Dec 16 19:30:01 srv sshd[1]: Failed password for root\n", &e) == 0);
    /* pointeurs nuls */
    assert(analyser_ligne_auth(NULL, &e) == 0);
}

int main(void)
{
    test_cinq_echecs_en_moins_de_cinq_minutes();
    test_cinq_echecs_sur_exactement_300_secondes();
    test_cinq_echecs_etales_sur_plus_de_cinq_minutes();
    test_quatre_echecs_seulement();
    test_deux_ip_avec_cinq_echecs_chacune();
    test_une_seule_alerte_par_ip();
    test_table_pleine();
    test_analyse_ligne_valide();
    test_analyse_lignes_invalides();

    printf("Tous les tests passent (9/9).\n");
    return 0;
}
