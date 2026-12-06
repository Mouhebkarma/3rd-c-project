#include <stdio.h>
#include <string.h>

#include "facturation.h"
#include "salles.h"
#include "reservations.h"
#include "utils.h"

int generer_facture(const Reservation *res, const Salle *salle, int afficher_console) {
    creer_dossier_si_absent(DOSSIER_FACTURES);

    char chemin[128];
    snprintf(chemin, sizeof(chemin), "%s/facture_%d.txt", DOSSIER_FACTURES, res->id);

    FILE *f = fopen(chemin, "w");
    if (!f) {
        printf("Erreur : impossible de creer le fichier facture %s\n", chemin);
        return 0;
    }

    double duree = calculer_duree_heures(res->heure_debut, res->heure_fin);
    double tarif_h = salle ? salle->tarif_horaire : (duree > 0 ? res->tarif / duree : 0.0);
    double brut = tarif_h * duree;
    int a_remise = (duree >= SEUIL_REMISE_HEURES && salle != NULL);

    fprintf(f, "==============================================\n");
    fprintf(f, "            FACTURE DE RESERVATION            \n");
    fprintf(f, "==============================================\n");
    fprintf(f, "Numero facture : FAC-%04d\n", res->id);
    fprintf(f, "ID Reservation : #%d\n", res->id);
    fprintf(f, "Statut         : %s\n", res->statut);
    fprintf(f, "----------------------------------------------\n");
    fprintf(f, "Client         : %s\n", res->nom_client);
    fprintf(f, "Salle          : %s\n", res->salle);
    fprintf(f, "Date           : %s\n", res->date);
    fprintf(f, "Creneau        : %s - %s\n", res->heure_debut, res->heure_fin);
    fprintf(f, "Duree          : %.2f heure(s)\n", duree);
    fprintf(f, "Participants   : %d personne(s)\n", res->nombre_personnes);
    fprintf(f, "----------------------------------------------\n");
    fprintf(f, "Tarif horaire  : %.2f DT/h\n", tarif_h);
    if (a_remise) {
        fprintf(f, "Sous-total     : %.2f DT\n", brut);
        fprintf(f, "Remise (>=4h)  : -%.0f%% (-%.2f DT)\n",
                TAUX_REMISE * 100, brut * TAUX_REMISE);
    }
    fprintf(f, "MONTANT TOTAL  : %.2f DT\n", res->tarif);
    fprintf(f, "==============================================\n");
    fprintf(f, "Merci pour votre confiance !\n");

    fclose(f);

    if (afficher_console) {
        printf("\n--- FACTURE GENEREE (%s) ---\n", chemin);
        printf("Client  : %s\n", res->nom_client);
        printf("Salle   : %s | Date : %s (%s - %s)\n",
               res->salle, res->date, res->heure_debut, res->heure_fin);
        printf("Duree   : %.2f h%s\n", duree, a_remise ? " (remise 10% appliquee)" : "");
        printf("Montant : %.2f DT\n", res->tarif);
        printf("----------------------------------------\n");
    }

    return 1;
}

void menu_facturation(const GestionReservations *gr, const GestionSalles *gs) {
    if (gr->nb == 0) {
        printf("\nAucune reservation enregistree.\n");
        return;
    }

    afficher_reservations(gr);
    int id = lire_entier("\nEntrez l'ID de la reservation a facturer (0 pour retour) : ", 0, 999999);
    if (id == 0) return;

    const Reservation *res = NULL;
    for (int i = 0; i < gr->nb; i++) {
        if (gr->liste[i].id == id) {
            res = &gr->liste[i];
            break;
        }
    }

    if (!res) {
        printf("Reservation #%d introuvable.\n", id);
        return;
    }

    if (strcmp(res->statut, "Annulee") == 0) {
        printf("Attention : cette reservation est annulee, aucune facture active generee.\n");
        return;
    }

    Salle *salle = trouver_salle_par_nom(gs, res->salle);
    generer_facture(res, salle, 1);
}
