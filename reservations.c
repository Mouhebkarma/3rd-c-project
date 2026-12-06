#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reservations.h"
#include "salles.h"
#include "facturation.h"
#include "utils.h"

void init_reservations(GestionReservations *gr) {
    gr->nb = 0;
    gr->capacite_tab = 16;
    gr->prochain_id = 1;
    gr->liste = malloc(gr->capacite_tab * sizeof(Reservation));
    if (!gr->liste) {
        fprintf(stderr, "Erreur memoire (reservations)\n");
        exit(1);
    }
}

void liberer_reservations(GestionReservations *gr) {
    free(gr->liste);
    gr->liste = NULL;
    gr->nb = 0;
    gr->capacite_tab = 0;
}

static void ajouter_reservation_tab(GestionReservations *gr, Reservation r) {
    if (gr->nb >= gr->capacite_tab) {
        gr->capacite_tab *= 2;
        Reservation *tmp = realloc(gr->liste, gr->capacite_tab * sizeof(Reservation));
        if (!tmp) {
            fprintf(stderr, "Erreur realloc (reservations)\n");
            exit(1);
        }
        gr->liste = tmp;
    }
    gr->liste[gr->nb++] = r;
    if (r.id >= gr->prochain_id) {
        gr->prochain_id = r.id + 1;
    }
}

int charger_reservations(GestionReservations *gr, const char *chemin) {
    FILE *f = fopen(chemin, "r");
    if (!f) {
        // Pas encore de fichier au premier demarrage
        return 0;
    }

    char ligne[512];
    while (fgets(ligne, sizeof(ligne), f)) {
        if (ligne[0] == '\n' || ligne[0] == '#') continue;

        size_t len = strlen(ligne);
        while (len > 0 && (ligne[len - 1] == '\n' || ligne[len - 1] == '\r')) {
            ligne[--len] = '\0';
        }

        Reservation r;
        char *tok = strtok(ligne, "|");
        if (!tok) continue;
        r.id = atoi(tok);

        tok = strtok(NULL, "|");
        if (!tok) continue;
        strncpy(r.nom_client, tok, MAX_NOM - 1);
        r.nom_client[MAX_NOM - 1] = '\0';

        tok = strtok(NULL, "|");
        if (!tok) continue;
        strncpy(r.salle, tok, MAX_NOM - 1);
        r.salle[MAX_NOM - 1] = '\0';

        tok = strtok(NULL, "|");
        if (!tok) continue;
        strncpy(r.date, tok, MAX_DATE - 1);
        r.date[MAX_DATE - 1] = '\0';

        tok = strtok(NULL, "|");
        if (!tok) continue;
        strncpy(r.heure_debut, tok, MAX_HEURE - 1);
        r.heure_debut[MAX_HEURE - 1] = '\0';

        tok = strtok(NULL, "|");
        if (!tok) continue;
        strncpy(r.heure_fin, tok, MAX_HEURE - 1);
        r.heure_fin[MAX_HEURE - 1] = '\0';

        tok = strtok(NULL, "|");
        if (!tok) continue;
        r.nombre_personnes = atoi(tok);

        tok = strtok(NULL, "|");
        if (!tok) continue;
        r.tarif = atof(tok);

        tok = strtok(NULL, "|");
        if (!tok) continue;
        strncpy(r.statut, tok, MAX_STATUT - 1);
        r.statut[MAX_STATUT - 1] = '\0';

        ajouter_reservation_tab(gr, r);
    }

    fclose(f);
    return 1;
}

int sauvegarder_reservations(const GestionReservations *gr, const char *chemin) {
    FILE *f = fopen(chemin, "w");
    if (!f) {
        printf("Erreur : impossible de sauvegarder %s\n", chemin);
        return 0;
    }

    fprintf(f, "# Format: id|nom_client|salle|date|heure_debut|heure_fin|nb_personnes|tarif|statut\n");
    for (int i = 0; i < gr->nb; i++) {
        const Reservation *r = &gr->liste[i];
        fprintf(f, "%d|%s|%s|%s|%s|%s|%d|%.2f|%s\n",
                r->id, r->nom_client, r->salle, r->date,
                r->heure_debut, r->heure_fin, r->nombre_personnes,
                r->tarif, r->statut);
    }

    fclose(f);
    return 1;
}

// Retourne 1 si aucun chevauchement avec une reservation active
int est_salle_disponible(const GestionReservations *gr, const char *salle,
                         const char *date, const char *debut, const char *fin,
                         int id_ignore) {
    int d_new = heure_en_minutes(debut);
    int f_new = heure_en_minutes(fin);

    for (int i = 0; i < gr->nb; i++) {
        const Reservation *r = &gr->liste[i];
        if (r->id == id_ignore) continue;
        if (strcmp(r->statut, "Annulee") == 0) continue;
        if (!egal_sans_casse(r->salle, salle)) continue;
        if (strcmp(r->date, date) != 0) continue;

        int d_old = heure_en_minutes(r->heure_debut);
        int f_old = heure_en_minutes(r->heure_fin);

        // Chevauchement si les intervalles [d_new, f_new[ et [d_old, f_old[ se croisent
        if (d_new < f_old && f_new > d_old) {
            return 0;
        }
    }
    return 1;
}

double calculer_tarif_reservation(const Salle *salle, const char *debut, const char *fin) {
    double duree = calculer_duree_heures(debut, fin);
    double total = salle->tarif_horaire * duree;
    if (duree >= SEUIL_REMISE_HEURES) {
        total *= (1.0 - TAUX_REMISE);
    }
    return total;
}

static void saisir_date_et_creneau(char *date, char *debut, char *fin) {
    while (1) {
        lire_ligne("Date (JJ/MM/AAAA) : ", date, MAX_DATE);
        if (valider_date(date)) break;
        printf("  Format invalide. Exemple : 15/12/2026\n");
    }

    while (1) {
        lire_ligne("Heure de debut (HH:MM) : ", debut, MAX_HEURE);
        if (!valider_heure(debut)) {
            printf("  Heure invalide. Exemple : 09:00\n");
            continue;
        }
        lire_ligne("Heure de fin (HH:MM) : ", fin, MAX_HEURE);
        if (!valider_heure(fin)) {
            printf("  Heure invalide. Exemple : 11:30\n");
            continue;
        }
        if (heure_en_minutes(fin) <= heure_en_minutes(debut)) {
            printf("  L'heure de fin doit etre apres l'heure de debut.\n");
            continue;
        }
        break;
    }
}

void creer_reservation(GestionReservations *gr, const GestionSalles *gs) {
    if (gs->nb == 0) {
        printf("\nAucune salle disponible. Ajoutez d'abord une salle.\n");
        return;
    }

    printf("\n=== NOUVELLE RESERVATION ===\n");
    afficher_salles(gs);
    int choix_salle = lire_entier("\nChoisissez le numero de la salle (0 pour annuler) : ", 0, gs->nb);
    if (choix_salle == 0) return;

    const Salle *salle = &gs->liste[choix_salle - 1];
    Reservation r;
    r.id = gr->prochain_id;
    strcpy(r.salle, salle->nom);

    lire_ligne("Nom du client : ", r.nom_client, MAX_NOM);
    if (r.nom_client[0] == '\0') {
        printf("Annule : le nom du client est obligatoire.\n");
        return;
    }

    r.nombre_personnes = lire_entier("Nombre de personnes : ", 1, 500);
    if (r.nombre_personnes > salle->capacite) {
        printf("Refus : '%s' a une capacite maximale de %d personnes.\n",
               salle->nom, salle->capacite);
        return;
    }

    saisir_date_et_creneau(r.date, r.heure_debut, r.heure_fin);

    // Verification des conflits horaires
    if (!est_salle_disponible(gr, r.salle, r.date, r.heure_debut, r.heure_fin, -1)) {
        printf("\nConflit : '%s' est deja reservee sur ce creneau le %s !\n",
               r.salle, r.date);
        return;
    }

    r.tarif = calculer_tarif_reservation(salle, r.heure_debut, r.heure_fin);

    int type_statut = lire_entier("Statut (1 = Confirmee, 2 = En attente) : ", 1, 2);
    strcpy(r.statut, (type_statut == 1) ? "Confirmee" : "En attente");

    ajouter_reservation_tab(gr, r);
    sauvegarder_reservations(gr, FICHIER_RESERVATIONS);

    printf("\nReservation #%d enregistree avec succes !\n", r.id);
    generer_facture(&r, salle, 1);
}

static void afficher_ligne_reservation(const Reservation *r) {
    printf("%-4d | %-18s | %-16s | %-10s | %s-%s | %-4d | %-9.2f | %s\n",
           r->id, r->nom_client, r->salle, r->date,
           r->heure_debut, r->heure_fin, r->nombre_personnes,
           r->tarif, r->statut);
}

void afficher_reservations(const GestionReservations *gr) {
    if (gr->nb == 0) {
        printf("\nAucune reservation enregistree.\n");
        return;
    }

    printf("\n=== LISTE DES RESERVATIONS ===\n");
    printf("%-4s | %-18s | %-16s | %-10s | %-11s | %-4s | %-9s | %s\n",
           "ID", "Client", "Salle", "Date", "Creneau", "Pers", "Tarif(DT)", "Statut");
    printf("-------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < gr->nb; i++) {
        afficher_ligne_reservation(&gr->liste[i]);
    }
}

void verifier_disponibilite_interactive(const GestionReservations *gr, const GestionSalles *gs) {
    if (gs->nb == 0) {
        printf("\nAucune salle configuree.\n");
        return;
    }

    afficher_salles(gs);
    int choix = lire_entier("\nNumero de la salle a verifier (0 pour retour) : ", 0, gs->nb);
    if (choix == 0) return;

    const Salle *salle = &gs->liste[choix - 1];
    char date[MAX_DATE], debut[MAX_HEURE], fin[MAX_HEURE];
    saisir_date_et_creneau(date, debut, fin);

    if (est_salle_disponible(gr, salle->nom, date, debut, fin, -1)) {
        double estim = calculer_tarif_reservation(salle, debut, fin);
        printf("\nBonne nouvelle : '%s' est DISPONIBLE le %s de %s a %s.\n",
               salle->nom, date, debut, fin);
        printf("Tarif estime : %.2f DT\n", estim);
    } else {
        printf("\nIndisponible : '%s' a deja une reservation qui chevauche ce creneau.\n",
               salle->nom);
    }
}

static int trouver_index_par_id(const GestionReservations *gr, int id) {
    for (int i = 0; i < gr->nb; i++) {
        if (gr->liste[i].id == id) return i;
    }
    return -1;
}

void modifier_reservation(GestionReservations *gr, const GestionSalles *gs) {
    if (gr->nb == 0) {
        printf("\nAucune reservation a modifier.\n");
        return;
    }

    afficher_reservations(gr);
    int id = lire_entier("\nID de la reservation a modifier (0 pour retour) : ", 0, 999999);
    if (id == 0) return;

    int idx = trouver_index_par_id(gr, id);
    if (idx == -1) {
        printf("Reservation #%d introuvable.\n", id);
        return;
    }

    Reservation *r = &gr->liste[idx];
    if (strcmp(r->statut, "Annulee") == 0) {
        printf("Impossible de modifier une reservation annulee.\n");
        return;
    }

    Salle *salle = trouver_salle_par_nom(gs, r->salle);
    if (!salle) {
        printf("Erreur : salle '%s' introuvable dans la configuration.\n", r->salle);
        return;
    }

    int nb_pers = lire_entier("Nouveau nombre de personnes : ", 1, 500);
    if (nb_pers > salle->capacite) {
        printf("Refus : capacite max de '%s' est %d personnes.\n", salle->nom, salle->capacite);
        return;
    }

    char nouv_date[MAX_DATE], nouv_debut[MAX_HEURE], nouv_fin[MAX_HEURE];
    saisir_date_et_creneau(nouv_date, nouv_debut, nouv_fin);

    // On ignore l'ID actuel pour ne pas entrer en conflit avec soi-meme
    if (!est_salle_disponible(gr, r->salle, nouv_date, nouv_debut, nouv_fin, r->id)) {
        printf("Conflit : creneau deja occupe pour '%s'. Modification annulee.\n", r->salle);
        return;
    }

    r->nombre_personnes = nb_pers;
    strcpy(r->date, nouv_date);
    strcpy(r->heure_debut, nouv_debut);
    strcpy(r->heure_fin, nouv_fin);
    r->tarif = calculer_tarif_reservation(salle, r->heure_debut, r->heure_fin);

    sauvegarder_reservations(gr, FICHIER_RESERVATIONS);
    printf("Reservation #%d mise a jour (nouveau tarif : %.2f DT).\n", r->id, r->tarif);
    generer_facture(r, salle, 0);
}

void annuler_ou_confirmer_reservation(GestionReservations *gr) {
    if (gr->nb == 0) {
        printf("\nAucune reservation enregistree.\n");
        return;
    }

    afficher_reservations(gr);
    int id = lire_entier("\nID de la reservation (0 pour retour) : ", 0, 999999);
    if (id == 0) return;

    int idx = trouver_index_par_id(gr, id);
    if (idx == -1) {
        printf("Reservation #%d introuvable.\n", id);
        return;
    }

    Reservation *r = &gr->liste[idx];
    printf("Statut actuel : %s\n", r->statut);
    printf("1. Confirmer\n2. Mettre en attente\n3. Annuler la reservation\n");
    int choix = lire_entier("Votre choix : ", 1, 3);

    if (choix == 1) strcpy(r->statut, "Confirmee");
    else if (choix == 2) strcpy(r->statut, "En attente");
    else strcpy(r->statut, "Annulee");

    sauvegarder_reservations(gr, FICHIER_RESERVATIONS);
    printf("Statut de la reservation #%d mis a jour : %s.\n", r->id, r->statut);
}

void rechercher_reservations(const GestionReservations *gr) {
    if (gr->nb == 0) {
        printf("\nAucune reservation enregistree.\n");
        return;
    }

    printf("\n--- Rechercher des reservations ---\n");
    printf("1. Par nom de client\n");
    printf("2. Par salle\n");
    printf("3. Par date (JJ/MM/AAAA)\n");
    int choix = lire_entier("Critere : ", 1, 3);

    char terme[MAX_NOM];
    lire_ligne("Texte a rechercher : ", terme, MAX_NOM);
    if (terme[0] == '\0') return;

    int trouve = 0;
    printf("\nResultats :\n");
    for (int i = 0; i < gr->nb; i++) {
        const Reservation *r = &gr->liste[i];
        int match = 0;
        if (choix == 1 && egal_sans_casse(r->nom_client, terme)) match = 1;
        else if (choix == 2 && egal_sans_casse(r->salle, terme)) match = 1;
        else if (choix == 3 && strcmp(r->date, terme) == 0) match = 1;

        if (match) {
            if (!trouve) {
                printf("%-4s | %-18s | %-16s | %-10s | %-11s | %-4s | %-9s | %s\n",
                       "ID", "Client", "Salle", "Date", "Creneau", "Pers", "Tarif(DT)", "Statut");
                printf("-------------------------------------------------------------------------------------------------\n");
            }
            afficher_ligne_reservation(r);
            trouve++;
        }
    }

    if (!trouve) {
        printf("Aucune reservation correspondante.\n");
    }
}
