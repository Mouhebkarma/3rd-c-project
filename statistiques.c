#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "statistiques.h"
#include "utils.h"

typedef struct {
    char nom_salle[MAX_NOM];
    int nb_reservations;
    double heures_totales;
    double chiffre_affaires;
} StatSalle;

typedef struct {
    char mois[8]; // Format MM/AAAA
    int nb_reservations;
    double chiffre_affaires;
} StatMois;

static int comparer_salles_pop(const void *a, const void *b) {
    const StatSalle *sa = (const StatSalle *)a;
    const StatSalle *sb = (const StatSalle *)b;
    if (sb->nb_reservations != sa->nb_reservations) {
        return sb->nb_reservations - sa->nb_reservations;
    }
    if (sb->chiffre_affaires > sa->chiffre_affaires) return 1;
    if (sb->chiffre_affaires < sa->chiffre_affaires) return -1;
    return 0;
}

static int comparer_mois(const void *a, const void *b) {
    const StatMois *ma = (const StatMois *)a;
    const StatMois *mb = (const StatMois *)b;
    // Trie par annee puis par mois (MM/AAAA -> compare AAAA puis MM)
    int cmp_annee = strcmp(ma->mois + 3, mb->mois + 3);
    if (cmp_annee != 0) return cmp_annee;
    return strncmp(ma->mois, mb->mois, 2);
}

void afficher_statistiques(const GestionReservations *gr, const GestionSalles *gs) {
    printf("\n================ STATISTIQUES D'UTILISATION ================\n");

    if (gs->nb == 0) {
        printf("Aucune salle configuree.\n");
        return;
    }

    StatSalle *stats_salles = calloc(gs->nb, sizeof(StatSalle));
    if (!stats_salles) {
        fprintf(stderr, "Erreur memoire (statistiques)\n");
        return;
    }

    for (int i = 0; i < gs->nb; i++) {
        strcpy(stats_salles[i].nom_salle, gs->liste[i].nom);
    }

    // Tableau dynamique simple pour compter les mois distincts
    int cap_mois = 16;
    int nb_mois = 0;
    StatMois *stats_mois = calloc(cap_mois, sizeof(StatMois));
    if (!stats_mois) {
        free(stats_salles);
        fprintf(stderr, "Erreur memoire (statistiques mois)\n");
        return;
    }

    int total_actives = 0;
    int total_annulees = 0;
    double ca_global = 0.0;

    for (int i = 0; i < gr->nb; i++) {
        const Reservation *r = &gr->liste[i];
        if (strcmp(r->statut, "Annulee") == 0) {
            total_annulees++;
            continue;
        }

        total_actives++;
        ca_global += r->tarif;
        double duree = calculer_duree_heures(r->heure_debut, r->heure_fin);

        // Mise a jour stats par salle
        for (int j = 0; j < gs->nb; j++) {
            if (egal_sans_casse(stats_salles[j].nom_salle, r->salle)) {
                stats_salles[j].nb_reservations++;
                stats_salles[j].heures_totales += duree;
                stats_salles[j].chiffre_affaires += r->tarif;
                break;
            }
        }

        // Mise a jour stats par mois (extrait MM/AAAA depuis JJ/MM/AAAA)
        if (strlen(r->date) == 10) {
            const char *m_str = r->date + 3;
            int idx_m = -1;
            for (int k = 0; k < nb_mois; k++) {
                if (strcmp(stats_mois[k].mois, m_str) == 0) {
                    idx_m = k;
                    break;
                }
            }
            if (idx_m == -1) {
                if (nb_mois >= cap_mois) {
                    cap_mois *= 2;
                    StatMois *tmp = realloc(stats_mois, cap_mois * sizeof(StatMois));
                    if (!tmp) break;
                    stats_mois = tmp;
                }
                idx_m = nb_mois++;
                strcpy(stats_mois[idx_m].mois, m_str);
                stats_mois[idx_m].nb_reservations = 0;
                stats_mois[idx_m].chiffre_affaires = 0.0;
            }
            stats_mois[idx_m].nb_reservations++;
            stats_mois[idx_m].chiffre_affaires += r->tarif;
        }
    }

    printf("Reservations actives : %d | Annulees : %d | CA total : %.2f DT\n",
           total_actives, total_annulees, ca_global);

    // 1. Chiffre d'affaires par salle + classement popularite
    qsort(stats_salles, gs->nb, sizeof(StatSalle), comparer_salles_pop);

    printf("\n--- Chiffre d'affaires & Popularite des salles ---\n");
    printf("%-4s | %-20s | %-12s | %-10s | %s\n",
           "Rang", "Salle", "Reservations", "Heures", "Chiffre d'affaires");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < gs->nb; i++) {
        printf("#%-3d | %-20s | %-12d | %-10.1f | %.2f DT\n",
               i + 1, stats_salles[i].nom_salle,
               stats_salles[i].nb_reservations,
               stats_salles[i].heures_totales,
               stats_salles[i].chiffre_affaires);
    }

    if (stats_salles[0].nb_reservations > 0) {
        printf("\nSalle la plus populaire : %s (%d reservation(s))\n",
               stats_salles[0].nom_salle, stats_salles[0].nb_reservations);
    }

    // 2. Reservations par mois
    printf("\n--- Nombre de reservations par mois ---\n");
    if (nb_mois == 0) {
        printf("Aucune reservation active pour le moment.\n");
    } else {
        qsort(stats_mois, nb_mois, sizeof(StatMois), comparer_mois);
        printf("%-10s | %-15s | %s\n", "Mois", "Reservations", "Chiffre d'affaires");
        printf("-------------------------------------------------\n");
        for (int i = 0; i < nb_mois; i++) {
            printf("%-10s | %-15d | %.2f DT\n",
                   stats_mois[i].mois,
                   stats_mois[i].nb_reservations,
                   stats_mois[i].chiffre_affaires);
        }
    }

    free(stats_salles);
    free(stats_mois);
}
