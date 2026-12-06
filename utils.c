#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include "utils.h"

void lire_ligne(const char *invite, char *dest, int taille) {
    if (invite) {
        printf("%s", invite);
    }
    if (fgets(dest, taille, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }

    size_t len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[--len] = '\0';
        if (len > 0 && dest[len - 1] == '\r') {
            dest[--len] = '\0';
        }
    } else {
        // Vide le reste de la ligne si l'entree depasse la taille
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    nettoyer_separateur(dest);
}

int lire_entier(const char *invite, int min, int max) {
    char buf[64];
    char *fin;
    long val;

    while (1) {
        lire_ligne(invite, buf, sizeof(buf));
        if (buf[0] == '\0') {
            printf("  Erreur : veuillez saisir un nombre.\n");
            continue;
        }
        val = strtol(buf, &fin, 10);
        if (*fin != '\0') {
            printf("  Erreur : saisie invalide, entrez un entier.\n");
            continue;
        }
        if (val < min || val > max) {
            printf("  Erreur : la valeur doit etre entre %d et %d.\n", min, max);
            continue;
        }
        return (int)val;
    }
}

double lire_reel(const char *invite, double min) {
    char buf[64];
    char *fin;
    double val;

    while (1) {
        lire_ligne(invite, buf, sizeof(buf));
        if (buf[0] == '\0') {
            printf("  Erreur : veuillez saisir un montant.\n");
            continue;
        }
        val = strtod(buf, &fin);
        if (*fin != '\0') {
            printf("  Erreur : saisie invalide, entrez un nombre.\n");
            continue;
        }
        if (val < min) {
            printf("  Erreur : la valeur doit etre >= %.2f.\n", min);
            continue;
        }
        return val;
    }
}

static int est_bissextile(int annee) {
    return (annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0);
}

int valider_date(const char *date) {
    if (strlen(date) != 10 || date[2] != '/' || date[5] != '/') {
        return 0;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)date[i])) return 0;
    }

    int jour = atoi(date);
    int mois = atoi(date + 3);
    int annee = atoi(date + 6);

    if (annee < 2024 || annee > 2100 || mois < 1 || mois > 12 || jour < 1) {
        return 0;
    }

    int jours_mois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (est_bissextile(annee)) {
        jours_mois[1] = 29;
    }
    return jour <= jours_mois[mois - 1];
}

int valider_heure(const char *heure) {
    if (strlen(heure) != 5 || heure[2] != ':') {
        return 0;
    }
    if (!isdigit((unsigned char)heure[0]) || !isdigit((unsigned char)heure[1]) ||
        !isdigit((unsigned char)heure[3]) || !isdigit((unsigned char)heure[4])) {
        return 0;
    }

    int hh = atoi(heure);
    int mm = atoi(heure + 3);
    return (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59);
}

int heure_en_minutes(const char *heure) {
    int hh = atoi(heure);
    int mm = atoi(heure + 3);
    return hh * 60 + mm;
}

double calculer_duree_heures(const char *debut, const char *fin) {
    int d = heure_en_minutes(debut);
    int f = heure_en_minutes(fin);
    return (f - d) / 60.0;
}

// Remplace '|' pour ne pas casser le format des fichiers texte
void nettoyer_separateur(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|') {
            str[i] = '-';
        }
    }
}

int egal_sans_casse(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

void creer_dossier_si_absent(const char *chemin) {
#ifdef _WIN32
    _mkdir(chemin);
#else
    mkdir(chemin, 0755);
#endif
}

void pause_console(void) {
    char tmp[8];
    printf("\nAppuyez sur Entree pour continuer...");
    fgets(tmp, sizeof(tmp), stdin);
}
