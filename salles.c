#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "salles.h"
#include "utils.h"

void init_salles(GestionSalles *gs) {
    gs->nb = 0;
    gs->capacite_tab = 8;
    gs->liste = malloc(gs->capacite_tab * sizeof(Salle));
    if (!gs->liste) {
        fprintf(stderr, "Erreur memoire (salles)\n");
        exit(1);
    }
}

void liberer_salles(GestionSalles *gs) {
    free(gs->liste);
    gs->liste = NULL;
    gs->nb = 0;
    gs->capacite_tab = 0;
}

static void ajouter_salle_tab(GestionSalles *gs, Salle s) {
    if (gs->nb >= gs->capacite_tab) {
        gs->capacite_tab *= 2;
        Salle *tmp = realloc(gs->liste, gs->capacite_tab * sizeof(Salle));
        if (!tmp) {
            fprintf(stderr, "Erreur realloc (salles)\n");
            exit(1);
        }
        gs->liste = tmp;
    }
    gs->liste[gs->nb++] = s;
}

// Salles creees automatiquement au premier lancement si le fichier n'existe pas
static void creer_salles_par_defaut(GestionSalles *gs) {
    Salle defauts[] = {
        {"Salle Atlas", 8, 45.0, "Videoprojecteur, Tableau blanc, Wi-Fi"},
        {"Salle Carthage", 16, 80.0, "Ecran 4K, Visioconference, Climatisation"},
        {"Salle Innovation", 6, 35.0, "TV HDMI, Tableau magnetique, Cafe"},
        {"Open Space Pro", 25, 110.0, "Sono, 2 Ecrans, Micros, Wi-Fi Fibre"}
    };
    int count = (int)(sizeof(defauts) / sizeof(defauts[0]));
    for (int i = 0; i < count; i++) {
        ajouter_salle_tab(gs, defauts[i]);
    }
}

int charger_tarifs(GestionSalles *gs, const char *chemin) {
    FILE *f = fopen(chemin, "r");
    if (!f) {
        creer_salles_par_defaut(gs);
        sauvegarder_tarifs(gs, chemin);
        return 0;
    }

    char ligne[320];
    while (fgets(ligne, sizeof(ligne), f)) {
        // Ignore les lignes vides ou les commentaires
        if (ligne[0] == '\n' || ligne[0] == '#') continue;

        size_t len = strlen(ligne);
        while (len > 0 && (ligne[len - 1] == '\n' || ligne[len - 1] == '\r')) {
            ligne[--len] = '\0';
        }

        Salle s;
        char *tok = strtok(ligne, "|");
        if (!tok) continue;
        strncpy(s.nom, tok, MAX_NOM - 1);
        s.nom[MAX_NOM - 1] = '\0';

        tok = strtok(NULL, "|");
        if (!tok) continue;
        s.capacite = atoi(tok);

        tok = strtok(NULL, "|");
        if (!tok) continue;
        s.tarif_horaire = atof(tok);

        tok = strtok(NULL, "|");
        if (tok) {
            strncpy(s.equipements, tok, MAX_EQUIP - 1);
            s.equipements[MAX_EQUIP - 1] = '\0';
        } else {
            strcpy(s.equipements, "Standard");
        }

        ajouter_salle_tab(gs, s);
    }

    fclose(f);
    return 1;
}

int sauvegarder_tarifs(const GestionSalles *gs, const char *chemin) {
    FILE *f = fopen(chemin, "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder %s\n", chemin);
        return 0;
    }

    fprintf(f, "# Format: nom|capacite|tarif_horaire|equipements\n");
    for (int i = 0; i < gs->nb; i++) {
        const Salle *s = &gs->liste[i];
        fprintf(f, "%s|%d|%.2f|%s\n", s->nom, s->capacite, s->tarif_horaire, s->equipements);
    }

    fclose(f);
    return 1;
}

void afficher_salles(const GestionSalles *gs) {
    if (gs->nb == 0) {
        printf("\nAucune salle configuree.\n");
        return;
    }

    printf("\n=== LISTE DES SALLES & TARIFS ===\n");
    printf("%-3s | %-20s | %-8s | %-12s | %s\n",
           "No", "Nom", "Capacite", "Tarif/h (DT)", "Equipements");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < gs->nb; i++) {
        const Salle *s = &gs->liste[i];
        printf("%-3d | %-20s | %-8d | %-12.2f | %s\n",
               i + 1, s->nom, s->capacite, s->tarif_horaire, s->equipements);
    }
}

Salle *trouver_salle_par_nom(const GestionSalles *gs, const char *nom) {
    for (int i = 0; i < gs->nb; i++) {
        if (egal_sans_casse(gs->liste[i].nom, nom)) {
            return &gs->liste[i];
        }
    }
    return NULL;
}

void ajouter_salle_interactive(GestionSalles *gs) {
    Salle s;
    printf("\n--- Ajouter une nouvelle salle ---\n");
    lire_ligne("Nom de la salle : ", s.nom, MAX_NOM);
    if (s.nom[0] == '\0') {
        printf("Annule : le nom ne peut pas etre vide.\n");
        return;
    }
    if (trouver_salle_par_nom(gs, s.nom) != NULL) {
        printf("Erreur : une salle avec ce nom existe deja.\n");
        return;
    }

    s.capacite = lire_entier("Capacite max (personnes) : ", 1, 500);
    s.tarif_horaire = lire_reel("Tarif horaire (DT) : ", 1.0);
    lire_ligne("Equipements : ", s.equipements, MAX_EQUIP);
    if (s.equipements[0] == '\0') {
        strcpy(s.equipements, "Aucun equipement specifique");
    }

    ajouter_salle_tab(gs, s);
    sauvegarder_tarifs(gs, FICHIER_TARIFS);
    printf("Salle '%s' ajoutee et sauvegardee.\n", s.nom);
}

void modifier_tarif_salle(GestionSalles *gs) {
    if (gs->nb == 0) {
        printf("Aucune salle a modifier.\n");
        return;
    }

    afficher_salles(gs);
    int choix = lire_entier("\nNumero de la salle a modifier (0 pour annuler) : ", 0, gs->nb);
    if (choix == 0) return;

    Salle *s = &gs->liste[choix - 1];
    printf("Tarif actuel de '%s' : %.2f DT/h\n", s->nom, s->tarif_horaire);
    s->tarif_horaire = lire_reel("Nouveau tarif horaire (DT) : ", 1.0);

    sauvegarder_tarifs(gs, FICHIER_TARIFS);
    printf("Tarif mis a jour et sauvegarde dans %s.\n", FICHIER_TARIFS);
}
