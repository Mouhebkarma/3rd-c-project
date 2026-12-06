#ifndef UTILS_H
#define UTILS_H

void lire_ligne(const char *invite, char *dest, int taille);
int lire_entier(const char *invite, int min, int max);
double lire_reel(const char *invite, double min);

// Validation et conversion date/heure
int valider_date(const char *date);
int valider_heure(const char *heure);
int heure_en_minutes(const char *heure);
double calculer_duree_heures(const char *debut, const char *fin);

// Utilitaires divers
void nettoyer_separateur(char *str);
int egal_sans_casse(const char *a, const char *b);
void creer_dossier_si_absent(const char *chemin);
void pause_console(void);

#endif
