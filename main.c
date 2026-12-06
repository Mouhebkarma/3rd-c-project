#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "models.h"
#include "salles.h"
#include "reservations.h"
#include "facturation.h"
#include "statistiques.h"
#include "utils.h"

static void afficher_menu(void) {
    printf("\n====================================================\n");
    printf("   SYSTEME DE GESTION DE RESERVATIONS - COWORKING   \n");
    printf("====================================================\n");
    printf(" 1. Afficher les salles et les tarifs\n");
    printf(" 2. Verifier la disponibilite d'une salle\n");
    printf(" 3. Creer une nouvelle reservation\n");
    printf(" 4. Afficher toutes les reservations\n");
    printf(" 5. Modifier une reservation\n");
    printf(" 6. Confirmer / Annuler une reservation\n");
    printf(" 7. Rechercher des reservations\n");
    printf(" 8. Generer une facture\n");
    printf(" 9. Statistiques d'utilisation & Chiffre d'affaires\n");
    printf("10. Gerer les salles et tarifs\n");
    printf(" 0. Quitter\n");
    printf("----------------------------------------------------\n");
}

static void menu_gestion_salles(GestionSalles *gs) {
    printf("\n--- Gestion des salles & tarifs ---\n");
    printf("1. Ajouter une salle\n");
    printf("2. Modifier le tarif horaire d'une salle\n");
    printf("0. Retour\n");
    int choix = lire_entier("Votre choix : ", 0, 2);
    if (choix == 1) ajouter_salle_interactive(gs);
    else if (choix == 2) modifier_tarif_salle(gs);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    GestionSalles gs;
    GestionReservations gr;

    init_salles(&gs);
    init_reservations(&gr);

    // Chargement automatique des donnees au demarrage
    charger_tarifs(&gs, FICHIER_TARIFS);
    charger_reservations(&gr, FICHIER_RESERVATIONS);

    printf("Donnees chargees : %d salle(s), %d reservation(s).\n", gs.nb, gr.nb);

    int choix;
    do {
        afficher_menu();
        choix = lire_entier("Votre choix : ", 0, 10);

        switch (choix) {
            case 1:
                afficher_salles(&gs);
                break;
            case 2:
                verifier_disponibilite_interactive(&gr, &gs);
                break;
            case 3:
                creer_reservation(&gr, &gs);
                break;
            case 4:
                afficher_reservations(&gr);
                break;
            case 5:
                modifier_reservation(&gr, &gs);
                break;
            case 6:
                annuler_ou_confirmer_reservation(&gr);
                break;
            case 7:
                rechercher_reservations(&gr);
                break;
            case 8:
                menu_facturation(&gr, &gs);
                break;
            case 9:
                afficher_statistiques(&gr, &gs);
                break;
            case 10:
                menu_gestion_salles(&gs);
                break;
            case 0:
                // Sauvegarde finale par securite avant de quitter
                sauvegarder_tarifs(&gs, FICHIER_TARIFS);
                sauvegarder_reservations(&gr, FICHIER_RESERVATIONS);
                printf("\nDonnees sauvegardees. Au revoir !\n");
                break;
        }

        if (choix != 0) {
            pause_console();
        }
    } while (choix != 0);

    liberer_reservations(&gr);
    liberer_salles(&gs);
    return 0;
}
